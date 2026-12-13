`timescale 1ns/1ps
//ROM image -> FIFO -> UART TX to the PC, with RTS/CTS flow control
//The PC sends write/read commands (registers) and starts the image transfer with IMG_CTRL.start
module chip_top
    import pkg_rgf::*;
    import pkg_sys::*;
    import pkg_msg::*;
 #(
    parameter CLKS_PER_BIT = pkg_sys::CLKS_PER_BIT    //from package
)(
    input logic clk,
    input logic cpu_resetn,
    input logic uart_rxd,                   //serial line from the PC
    input logic uart_cts,                   //flow control from the PC, 0 = PC can recevie

    output logic uart_txd,                  //serial line to the PC
    output logic uart_rts                   //flow control to the PC, 1 = FPGA is busy
);

//clock domains:
//  clk     (system clock)   : rom, img_reader, async_fifo write side          - reset rst_n
//  mux_clk (clk_mux output) : everything else                                - reset mux_rst_n (sys_rgf: hw_rst_n)
//crossings mux_clk -> clk: img_start (pulse_sync), enable (sync_ndff), sw_rst (pulse_sync)
//crossings clk -> mux_clk: FIFO overflow (pulse_sync), FIFO pointers (inside async_fifo)

//resets and conditioned inputs
    logic hw_rst_n;                         //mux_clk: cpu_resetn only, to sys_rgf
    logic clk_hw_rst_n;                     //clk: cpu_resetn only, to the sw_rst synchronizer
    logic rst_n;                            //clk: cpu_resetn or sw reset
    logic sw_rst;                           //mux_clk: SYS_CTRL.sw_rst pulse
    logic sw_rst_clk;                       //sw_rst synchronized to clk
    logic enable;                           //mux_clk: SYS_CTRL.enable
    logic enable_clk;                       //enable synchronized to clk, to img_reader
    logic rxd_s;                            //synchronized uart rx line
    logic cts_s;                            //synchronized uart cts line

// PLL
    logic pll_clk, mux_clk;
    logic pll_locked;
    logic pll_rst_n, mux_rst_n;

    //rx path
    logic [BYTE-1:0] rx_byte;               //byte from RX_fsm (PHY)
    logic rx_ready;                         //1-cycle pulse: new byte
    logic byte_err;                         //1-cycle pulse from RX_fsm: wrong parity bit, frame dropped

    logic [BYTE-1:0] row_index, col_index, pixel_value; //colour message values (no consumer)
    logic RGB_wr_en;                        //colour message strobe (no consumer)
    logic rx_pkt, color_msg, cfg_msg;       //classifier to cnt_rgf
    logic parse_err_evt;                    //classifier to cnt_rgf, 1-cycle pulse: invalid message

//requests from the PC: parser to classifier
    parse_ctx_t nxt;                        //state and fields after this byte
    opcode_t opcode;                        //the message that this byte completes
    logic msg_valid;                        //this byte completes a legal message
    logic parse_err;                        //this byte breaks a message
    parse_ctx_t cur;                        //sampled state and fields, to the parser
//requests from the PC: classifier to sequencer
    opcode_t req_opcode;                    //last valid message type (held)
    logic [ADDR_W-1:0] req_addr;            //register address{A2,A1,A0} (held)
    logic [DATA_W-1:0] req_wdata;           //write data {DH1,DH0,DL1,DL0} (held)
    logic req_wen;                          //write comand
    logic req_ren;                          //read command

    logic seq_busy;                         //sequencer is processing a request: to RX_fsm and uart_rts                //read command
  
//register bus: sequencer (addr_xbar inside) to the RGFs
    rgf_bus_if img_bus ();
    rgf_bus_if fifo_rgf_bus ();
    rgf_bus_if cnt_bus ();
    rgf_bus_if sys_bus ();
    logic invalid_addr_evt, ro_wr_evt;      //addr_xbar to sys_rgf
//image path
    fifo_if fifo_bus ();                    //sequencer / FIFO / fifo_rgf
    logic fifo_overflow_s;                  //fifo_bus.overflow (clk) synchronized to mux_clk, to the sequencer
    logic [ROM_ADDR_W-1:0] rom_addr;
    logic [PUSH_WIDTH-1:0] rom_red_data, rom_green_data, rom_blue_data;
    logic start_img;                        //IMG_CTRL.start pulse
    logic img_start;                        //mux_clk: sequencer -> pulse_sync
    logic img_start_clk;                    //img_start synchronized to clk, to img_reader
    logic img_idle;                         //to IMG_STATUS.ready
    logic img_complete, img_error;          //to IMG_TX_MON
    logic [IMG_DIM_W-1:0] img_row, img_col; //to IMG_TX_MON   
//tx path
    logic tx_start;
    logic tx_done;
    logic [7:0] tx_data;
    logic tx_pkt;                           //tx_fsm -> cnt_rgf
    logic [127:0] tx_msg;                   //sequencer (msg_composer) -> tx_fsm, 16-byte message
    logic tx_valid;                         //sequencer -> tx_fsm, 1-cycle pulse: tx_msg is ready
    logic msg_done;                         //tx_fsm -> sequencer, 1-cycle pulse: the 16 bytes were sent

//hardware reset (cpu_resetn only) on clk: for the sw_rst synchronizer, which must not be reset by sw_rst
    rst_sync u_clk_hw_rst_sync (
        .clk(clk), .arst_n(cpu_resetn), .soft_rst(1'b0),
        .rst_n(clk_hw_rst_n)
    );

//hardware reset (cpu_resetn only) on mux_clk: used by sys_rgf
    rst_sync u_hw_rst_sync (
        .clk(mux_clk), .arst_n(cpu_resetn), .soft_rst(1'b0),
        .rst_n(hw_rst_n)
    );

//sw_rst is made by sys_rgf on mux_clk: pulse synchronizer to clk.
//both sides use the hardware resets - with rst_n the destination would be cleared by the reset
//it creates and send a new pulse after the release (endless software reset)
    pulse_sync u_sw_rst_sync (
        .clk_src(mux_clk), .clk_dest(clk),
        .rst_src_n(hw_rst_n), .rst_dest_n(clk_hw_rst_n),
        .d(sw_rst), .q(sw_rst_clk)
    );

//system reset: the hardware reset, plus a synchronous restart on sw_rst, for modules that use the system clock
    rst_sync u_sys_rst_sync (
        .clk(clk), .arst_n(cpu_resetn), .soft_rst(sw_rst_clk),
        .rst_n(rst_n)
    );
//PLL reset: hardware reset for all PLL FFs inside the clock mux
    rst_sync u_pll_rst_sync (
        .clk(pll_clk), .arst_n(rst_n), .soft_rst(1'b0),
        .rst_n(pll_rst_n)
    );
// mux reset, for all modules clocked by mux_clk, gets rst_n so a software reset will work on it
    rst_sync u_mux_rst_sync (
        .clk(mux_clk), .arst_n(rst_n), .soft_rst(1'b0),
        .rst_n(mux_rst_n)
    );
//input synchronizers
    sync u_sync (
        .clk(mux_clk), .rst_n(mux_rst_n),
        .uart_rxd(uart_rxd), .uart_cts(uart_cts),
        .rxd_s(rxd_s), .cts_s(cts_s)
    );

    clk_wiz_0 u_pll (
        .clk_in1 (clk),
        .resetn  (cpu_resetn),     // active-LOW in your configuration, so no inversion
        .clk_out1(pll_clk),
        .locked  (pll_locked)
);

// chooses between system clock and the PLL
    clk_mux u_clk_mux (
        .clk1(clk),     .rst_n1(rst_n),       // sys domain reset
        .clk2(pll_clk), .rst_n2(pll_rst_n),   // PLL domain reset
        .select(pll_locked),
        .clk_out(mux_clk)
);

//uart rx: PHY and MAC
    RX_fsm #(.CLKS_PER_BIT(CLKS_PER_BIT)) u_rx_fsm (
        .clk(mux_clk), .rst_n(mux_rst_n), .rx(rxd_s), .seq_busy(seq_busy),
        .rx_byte(rx_byte), .rx_ready(rx_ready), .byte_err(byte_err)
    );

// parser: RX -> parser -> classifier
    parser u_parser (
        .rx_byte(rx_byte), .cur(cur),
        .nxt(nxt), .opcode(opcode), .msg_valid(msg_valid), .parse_err(parse_err)
    );
//classifier: parser -> classifier -> sequencer
    classifier u_classifier (
        .clk(mux_clk), .rst_n(mux_rst_n),
        .rx_ready(rx_ready),
        .nxt(nxt), .opcode(opcode), .msg_valid(msg_valid), .parse_err(parse_err),.phy_err(byte_err), .cur(cur),
        .req_opcode(req_opcode), .req_addr(req_addr), .req_wdata(req_wdata), .req_wen(req_wen), .req_ren(req_ren),
        .row_index(row_index), .col_index(col_index), .pixel_value(pixel_value), .RGB_wr_en(RGB_wr_en),
        .rx_pkt(rx_pkt), .color_msg(color_msg), .cfg_msg(cfg_msg),
        .parse_err_evt(parse_err_evt)

    );

//sequencer: PC requests, ROM -> FIFO, FIFO -> TX
    sequencer u_sequencer (
        .clk(mux_clk), .rst_n(mux_rst_n),
        .img_rgf_bus(img_bus), .fifo_rgf_bus(fifo_rgf_bus), .cnt_rgf_bus(cnt_bus), .sys_rgf_bus(sys_bus),
        .invalid_addr_evt(invalid_addr_evt), .ro_wr_evt(ro_wr_evt),
        .fifo_bus(fifo_bus), .fifo_overflow(fifo_overflow_s),
        .req_addr(req_addr), .req_wdata(req_wdata), .req_wen(req_wen), .req_ren(req_ren),
        .msg_done(msg_done), .tx_valid(tx_valid), .tx_msg(tx_msg),
        .start_img(start_img), .img_col(img_col), .img_row(img_row),
        .img_idle(img_idle), .img_complete(img_complete), .img_error(img_error),
        .enable(enable),
        .seq_busy(seq_busy),
        .img_start(img_start)
    );

//control from the mux_clk domain to img_reader (clk)
    pulse_sync u_img_start_sync (                       //1-cycle pulse
        .clk_src(mux_clk), .clk_dest(clk),
        .rst_src_n(mux_rst_n), .rst_dest_n(rst_n),
        .d(img_start), .q(img_start_clk)
    );

    sync_ndff u_enable_sync (                           //level
        .clk(clk), .rst_n(rst_n),
        .d(enable), .q(enable_clk)
    );

//FIFO overflow: 1-cycle pulse on the write side (clk) -> sequencer (mux_clk), for img_error
    pulse_sync u_overflow_sync (
        .clk_src(clk), .clk_dest(mux_clk),
        .rst_src_n(rst_n), .rst_dest_n(mux_rst_n),
        .d(fifo_bus.overflow), .q(fifo_overflow_s)
    );

//ROM read module, a slave to the sequencer, on the system clock (same clock as the ROM and the FIFO write side)
    img_reader u_img_reader (
        .wclk(clk), .wrst_n(rst_n),
        .img_start(img_start_clk), .enable(enable_clk),
        .rom_red_data(rom_red_data), .rom_green_data(rom_green_data), .rom_blue_data(rom_blue_data),    
        .rom_addr(rom_addr), .fifo_bus(fifo_bus));

//flow control to the PC: 1 = FPGA is busy, the PC stops sending (pin D3 -> FT2232 CTS)
    assign uart_rts = seq_busy;

//image storage
    rom u_rom (
        .clk(clk), .addr(rom_addr),
        .red_data(rom_red_data), .green_data(rom_green_data), .blue_data(rom_blue_data)
    );

//the same interface is connected twice: pixel side (seq_bus) and thresholds / status side (fifo_rgf)
    async_fifo u_fifo (
        .wclk(clk),     .wrst_n(rst_n),         // write side: ROM / img_reader (system clock)
        .rclk(mux_clk), .rrst_n(mux_rst_n),     // read side: sequencer (mux clock)
        .wr_bus(fifo_bus),
        .rd_bus(fifo_bus)
);


//register files
    img_rgf u_img_rgf (
        .clk(mux_clk), .rst_n(mux_rst_n),
        .img_idle(img_idle), .img_row(img_row), .img_col(img_col),
        .img_complete(img_complete), .img_error(img_error),
        .start_img(start_img), .bus(img_bus)
    );

//fifo_bus.level is FIFO_THR_W bits, FIFO_STATUS.level is 1 bit wider
    fifo_rgf u_fifo_rgf (
        .clk(mux_clk), .clk_ROM(clk), .rst_n(mux_rst_n), .rst_ROM_n(rst_n),
        .fifo_bus(fifo_bus), .bus(fifo_rgf_bus)
    );

    cnt_rgf u_cnt_rgf (
        .clk(mux_clk), .rst_n(mux_rst_n),
        .rx_pkt(rx_pkt), .color_msg(color_msg), .cfg_msg(cfg_msg), .tx_pkt(tx_pkt),
        .parse_err(parse_err_evt), .parity_err(byte_err), .bus(cnt_bus)
    );

//reset by hw_rst_n only: sw_rst must not reset the register that creates it
    sys_rgf u_sys_rgf (
        .clk(mux_clk), .rst_n(hw_rst_n),
        .invalid_addr_evt(invalid_addr_evt), .ro_wr_evt(ro_wr_evt),
        .sw_rst(sw_rst), .enable(enable),
        .bus(sys_bus)
    );

//uart tx: MAC and PHY
    tx_fsm u_tx_fsm (
        .clk(mux_clk), .rst_n(mux_rst_n),
        .tx_valid(tx_valid), .tx_msg(tx_msg), .cts_s(cts_s), .tx_done(tx_done),
        .tx_start(tx_start), .tx_data(tx_data), .msg_done(msg_done), .tx_pkt(tx_pkt)
    );

    uart_tx #(.CLKS_PER_BIT(CLKS_PER_BIT)) u_uart_tx (
        .clk(mux_clk), .rst_n(mux_rst_n), .tx_start(tx_start), .tx_data(tx_data),
        .tx(uart_txd), .tx_busy(), .tx_done(tx_done)    //tx_busy not used: tx_fsm works with tx_done
    );

endmodule

