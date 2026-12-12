`timescale 1ns/1ps

module sequencer 
    import pkg_sys::*; 
    import pkg_rgf::*; (

    input logic clk, rst_n,

    // --- RGFs (through the addr_xbar inside the sequencer) ---
    rgf_bus_if.rw_r0c_master img_rgf_bus,       // to img_rgf
    rgf_bus_if.rw_r0c_master fifo_rgf_bus,      // to fifo_rgf
    rgf_bus_if.ro_master     cnt_rgf_bus,       // to cnt_rgf
    rgf_bus_if.rw_r0c_master sys_rgf_bus,       // to sys_rgf
    output logic invalid_addr_evt,              // to sys_rgf: request to an unmapped address
    output logic ro_wr_evt,                     // to sys_rgf: write to a read-only register

    // --- FIFO ---
    fifo_if.sequencer             fifo_bus,          // pop pixels
    input  logic                  fifo_overflow,     // 1-cycle pulse: FIFO overflow, already synchronized to clk
                                                     // (overflow is made on the FIFO write side, another clock)

    // --- img_reader ---
    output logic                  img_start,      // 1-cycle pulse: a new image transfer starts (part B ),

    // --- parser (requests from the PC) ---
    input  logic [ADDR_W-1:0]     req_addr,          // register address {A2, A1, A0}
    input  logic [DATA_W-1:0]     req_wdata,         // write data {DH1, DH0, DL1, DL0}
    input  logic                  req_wen,           // 1-cycle pulse: write request
    input  logic                  req_ren,           // 1-cycle pulse: read request

    // --- tx_fsm ---
    input  logic                  msg_done,          // 1-cycle pulse: tx_fsm finished sending a message
    output logic                  tx_valid,          // 1-cycle pulse: tx_msg is ready, tx_fsm samples it
    output logic [127:0]          tx_msg,            // 16-byte message, byte 0 = [127:120]

    // --- img_rgf ---
    input  logic                  start_img,         // 1-cycle pulse: the PC wrote IMG_CTRL.start = 1
    output logic [IMG_DIM_W-1:0]  img_col,           // current column (0..255) -> IMG_TX_MON.col_cnt
    output logic [IMG_DIM_W-1:0]  img_row,           // current row (0..255)    -> IMG_TX_MON.row_cnt
    output logic                  img_idle,          // 1 = idle, a new image read can start -> IMG_STATUS.ready
    output logic                  img_complete,      // 1-cycle pulse: the last pixel message was sent -> IMG_TX_MON.complete
    output logic                  img_error,         // 1-cycle pulse: FIFO overflow / underflow -> IMG_TX_MON.error

    // --- sys_rgf ---
    input  logic                  enable,            // SYS_CTRL.enable: 0 = no image transmit (RGF requests still served)

    // --- RTS / RX_fsm ---
    output logic                  seq_busy           // 1 = processing a request: RX_fsm holds the next byte, uart_rts = 1 (PC stops)
    );


    // =====================================================================
    // internal signals
    // =====================================================================

    // --- shared (used by more than one part) ---
    
    logic   img_msg_sel;    // 1 = pixel message, 0 = RGF response (which part uses the TX)

    // --- part A: requests from the PC ---
    seq_xbar_if         xbar_bus();     // internal bus: part A <-> addr_xbar (instance below)
    logic [11:0]        rsp_addr_q;     // RGF response address (latched in part A)
    logic [DATA_W-1:0]  rsp_data_q;     // RGF response data    (latched in part A)
    logic               rsp_pending;    // 1 = a response message must be sent (part A -> part B)
    logic               rsp_send;       // 1-cycle pulse: start sending the RGF response (part A -> part B)

    // --- part C: FIFO -> TX ---
    logic                   tx_busy;        // 1 = a message is being sent, waiting for msg_done
    logic [FIFO_WIDTH-1:0]  pixel_q;        // the pixel that is being sent (stored at the pop)
    logic                   col_last;       // img_col is the last column of the image (255)
    logic                   row_last;       // img_row is the last row of the image (255)

    // =====================================================================
    // shared logic
    // =====================================================================

    // start only if enabled and not in the middle of a transfer
    assign img_start   = start_img && enable && img_idle;

    // busy while processing a request from the PC (lab spec, item 7) - not during the image
    always_comb begin : seq_busy_assign
        seq_busy = req_wen | req_ren | rsp_pending;
    end

    // idle flag: 1 = no image transfer in progress, 0 = a transfer is in progress
    // set at reset, cleared at img_start, set again at img_complete or img_error
    always_ff @(posedge clk or negedge rst_n) begin : img_idle_flag
        if (!rst_n)
            img_idle <= 1'b1;
        else if (img_start)
            img_idle <= 1'b0;           // new image: not idle
        else if (img_complete || img_error)
            img_idle <= 1'b1;           // the last pixel was sent or an error occurred: back to idle
    end

    // the last pixel message was sent: the last column of the last row was sent and tx_fsm reported msg_done
    // !img_idle: only once per image (the counters hold on 255/255 after the last pixel)
    assign img_complete = msg_done && row_last && col_last && !img_idle && img_msg_sel;

    // transfer error: a push while the FIFO is full or a pop while it is empty
    assign img_error = fifo_overflow || fifo_bus.underflow;

    // which message is in the TX: changes only when a new message starts (pixel pop or RGF response),
    // and holds during the whole message, so msg_done can be told apart (pixel / response)
    always_ff @(posedge clk or negedge rst_n) begin : img_msg_sel_flag
        if (!rst_n)
            img_msg_sel <= 1'b1;               // default: pixel message (part B)
        else if (rsp_send)
            img_msg_sel <= 1'b0;               // a response is being sent (part A)
        else if (fifo_bus.rd_en)
            img_msg_sel <= 1'b1;               // a pixel was popped: pixel message (part B)
    end

    // =====================================================================
    // part A: requests from the PC
    // =====================================================================

    // address crossbar: decodes the address and connects the request to the right RGF
    addr_xbar u_addr_xbar (
        .seq_bus          (xbar_bus),           // part A <-> xbar
        .invalid_addr_evt (invalid_addr_evt),   // -> sys_rgf
        .ro_wr_evt        (ro_wr_evt),          // -> sys_rgf
        .img_bus          (img_rgf_bus),        // -> img_rgf
        .fifo_bus         (fifo_rgf_bus),       // -> fifo_rgf
        .cnt_bus          (cnt_rgf_bus),        // -> cnt_rgf
        .sys_bus          (sys_rgf_bus)         // -> sys_rgf
    );

    // the request from the parser goes straight to the xbar (1-cycle strobes)
    assign xbar_bus.wen   = req_wen;
    assign xbar_bus.ren   = req_ren;
    assign xbar_bus.addr  = req_addr;
    assign xbar_bus.wdata = req_wdata;

    // response registers: rdata is valid only in the rvalid cycle (an R0C register is cleared right after),
    // so the value and the address are stored and held until the response message is sent
    always_ff @(posedge clk or negedge rst_n) begin : rsp_regs
        if (!rst_n) begin
            rsp_addr_q <= '0;
            rsp_data_q <= '0;
        end
        else if (xbar_bus.rvalid) begin
            rsp_addr_q <= req_addr[11:0];       // the address that was read (3 hex characters)
            rsp_data_q <= xbar_bus.rdata;       // the value that was read
        end
    end

    // start sending the response: one is waiting and the TX is free
    // (while it is sent tx_busy = 1, and at its msg_done rsp_pending and tx_busy drop together - so it starts only once)
    assign rsp_send = rsp_pending && !tx_busy;

    always_ff @(posedge clk or negedge rst_n) begin : rsp_pending_flag
        if (!rst_n)
            rsp_pending <= 1'b0;
        else if (req_ren)
            rsp_pending <= 1'b1;               // a read request: a response must be sent
        else if (msg_done && !img_msg_sel)
            rsp_pending <= 1'b0;               // the response message was sent
    end

    // =====================================================================
    // part B: FIFO -> TX
    // =====================================================================

    // pop a pixel when the FIFO has one, the TX is free and no RGF response is waiting (RGF first)
    assign fifo_bus.rd_en = enable && !tx_busy && !fifo_bus.empty && !rsp_pending;

    assign col_last = (img_col == IMG_DIM_W'(IMG_WIDTH-1));
    assign row_last = (img_row == IMG_DIM_W'(IMG_HEIGHT-1));

    // TX busy flag: on from the pop of a pixel until tx_fsm reports msg_done
    always_ff @(posedge clk or negedge rst_n) begin : tx_busy_flag
        if (!rst_n)
            tx_busy <= '0;
        else if (fifo_bus.rd_en || rsp_send)
            tx_busy <= '1;                      // a message starts (pixel or RGF response)
        else if (msg_done)
            tx_busy <= '0;                      // tx_fsm finished sending the message
    end

    // pixel register: holds the popped pixel while the message is sent
    always_ff @(posedge clk or negedge rst_n) begin : pixel_reg
        if (!rst_n)
            pixel_q <= '0;
        else if (fifo_bus.rd_en)
            pixel_q <= fifo_bus.rd_data;         // a pixel was popped: store it
    end

    // message valid: the pop cycle delayed by one - pixel_q (and so tx_msg) is ready only in the next cycle
    always_ff @(posedge clk or negedge rst_n) begin : tx_valid_reg
        if (!rst_n)
            tx_valid <= '0;
        else
            tx_valid <= fifo_bus.rd_en || rsp_send;   // 1-cycle pulse, one cycle after the pop / rsp_send
    end

    // row / column of the pixel message being sent: they hold during the whole message
    // and move to the next pixel only after msg_done (the composer reads them in the tx_valid cycle)
    always_ff @(posedge clk or negedge rst_n) begin : img_col_cntr
        if (!rst_n)
            img_col <= '0;
        else if (img_start)
            img_col <= '0;                      // new image
        else if (img_complete || img_idle)
            img_col <= img_col;                 // last pixel sent / no image: hold (255 at the end)
        else if (msg_done && col_last && img_msg_sel)
            img_col <= '0;                      // end of the row: back to column 0
        else if (msg_done && img_msg_sel)
            img_col <= img_col + 1'b1;          // next column
    end

    always_ff @(posedge clk or negedge rst_n) begin : img_row_cntr
        if (!rst_n)
            img_row <= '0;
        else if (img_start)
            img_row <= '0;                      // new image
        else if (img_complete || img_idle)
            img_row <= img_row;                 // last pixel sent / no image: hold (255 at the end)
        else if (msg_done && col_last && img_msg_sel)
            img_row <= img_row + 1'b1;          // the last column was sent: next row
    end

    // message composer: builds the 16-byte message (pixel / RGF response) for tx_fsm
    msg_composer #(
        .IMG_DIM_W (IMG_DIM_W)
    ) u_msg_composer (
        .img_msg  (img_msg_sel),                // 0 = RGF response, 1 = pixel
        .rsp_addr (rsp_addr_q),                 // [11:0] address of the RGF response
        .rsp_data (rsp_data_q),                 // [31:0] value of the RGF response
        .row      (img_row),                    // [9:0]
        .col      (img_col),                    // [9:0]
        .pixel    (pixel_q),                    // [23:0]
        .tx_msg   (tx_msg)                      // [127:0] -> to tx_fsm
    );

endmodule
