`timescale 1ns / 1ps

// this is a testbench for both the sequencer and the message composer
//
// Lab 10: in chip_top the sequencer (mux_clk) and img_reader (clk) are in different clock domains.
// This TB still runs on one clock, but it has the same synchronizers as chip_top
// (img_start: pulse_sync, enable: sync_ndff, FIFO overflow: pulse_sync), so the sequencer is tested
// with the real latency between it and img_reader.

module tb_sequencer;
    import pkg_sys::*;
    import pkg_rgf::*;

    // clock and reset
    localparam int CLK_PERIOD = 10;             // ns, 100 MHz (timescale is 1ns)
    logic clk = 0;
    logic rst_n = 0;

    // --- RGF buses (one interface per RGF, as in chip_top) ---
    rgf_bus_if img_rgf_bus  ();                 // to img_rgf
    rgf_bus_if fifo_rgf_bus ();                 // to fifo_rgf
    rgf_bus_if cnt_rgf_bus  ();                 // to cnt_rgf
    rgf_bus_if sys_rgf_bus  ();                 // to sys_rgf
    logic invalid_addr_evt;                     // to sys_rgf: request to an unmapped address
    logic ro_wr_evt;                            // to sys_rgf: write to a read-only register

    // --- FIFO ---
    fifo_if fifo_bus ();                     // push words / pop pixels, flags

    // --- parser ---
    logic parse_err = '0;

    // --- classifier (requests from the PC) ---
    logic [ADDR_W-1:0] req_addr  = '0;          // register address {A2, A1, A0}
    logic [DATA_W-1:0] req_wdata = '0;          // write data {DH1, DH0, DL1, DL0}
    logic              req_wen   = 0;           // 1-cycle pulse: write request
    logic              req_ren   = 0;           // 1-cycle pulse: read request

    // --- img_reader ---
    logic                  img_start;           // one pulse per image (from the sequencer)
    logic                  img_start_s;         // img_start after the pulse_sync, to img_reader
    logic                  enable_s;            // enable after the sync_ndff, to img_reader
    logic                  fifo_overflow_s;     // FIFO overflow after the pulse_sync, to the sequencer

    // --- ROM ---
    logic [PUSH_WIDTH-1:0] rom_red_data   = '0; // {R0,R1,R2,R3} from the ROM
    logic [PUSH_WIDTH-1:0] rom_green_data = '0; // {G0,G1,G2,G3}
    logic [PUSH_WIDTH-1:0] rom_blue_data  = '0; // {B0,B1,B2,B3}
    logic [ROM_ADDR_W-1:0] rom_addr;            // to the RGB ROMs

    // --- tx_fsm ---
    logic         msg_done = 0;                 // 1-cycle pulse: tx_fsm finished sending a message
    logic         tx_valid;                     // 1-cycle pulse: tx_msg is ready
    logic [127:0] tx_msg;                       // 16-byte message, byte 0 = [127:120]

    // --- img_rgf ---
    logic                 rgf_start_img;            // 1-cycle pulse: the PC wrote IMG_CTRL.start = 1 (driven by img_rgf)
    logic [IMG_DIM_W-1:0] img_col;              // current column
    logic [IMG_DIM_W-1:0] img_row;              // current row
    logic                 img_idle;             // 1 = idle, a new image read can start
    logic                 img_complete;         // 1-cycle pulse: the last pixel message was sent
    logic                 img_error;            // 1-cycle pulse: FIFO overflow / underflow

    // --- sys_rgf ---
    logic enable;                               // SYS_CTRL.enable: 1 = ROM reads and image transmit allowed (driven by sys_rgf)

    // --- cnt_rgf inputs (parser / tx_fsm are not in this testbench) ---
    logic rx_pkt    = 0;                        // parser: valid RX packet
    logic color_msg = 0;                        // parser: it was a colour message
    logic cfg_msg   = 0;                        // parser: it was a config message
    logic tx_pkt;                               // tx_fsm: a message was transmitted
    assign tx_pkt = tx_valid;

    // --- sys_rgf output ---
    logic sw_rst;                               // SW reset request, not used in this testbench

    // --- RTS / RX_fsm ---
    logic seq_busy;                             // 1 = processing a request (RTS high)

// ---------------------------- master dut wiring ----------------------------------------
// ---------------------------------------------------------------------------------------

    sequencer dut (
        .clk(clk),
        .rst_n(rst_n),
        // RGFs
        .img_rgf_bus(img_rgf_bus), .fifo_rgf_bus(fifo_rgf_bus), .cnt_rgf_bus(cnt_rgf_bus), .sys_rgf_bus(sys_rgf_bus),
        .invalid_addr_evt(invalid_addr_evt), .ro_wr_evt(ro_wr_evt),
        // FIFO
        .fifo_bus(fifo_bus), .fifo_overflow(fifo_overflow_s),      // synchronized, as in chip_top
        // img_reader 
        .img_start(img_start),
        // classifier
        .req_addr(req_addr), .req_wdata(req_wdata), .req_wen(req_wen), .req_ren(req_ren),
        // tx_fsm
        .msg_done(msg_done), .tx_valid(tx_valid), .tx_msg(tx_msg),
        // img_rgf
        .start_img(rgf_start_img), .img_col(img_col), .img_row(img_row),
        .img_idle(img_idle), .img_complete(img_complete), .img_error(img_error),
        // sys_rgf
        .enable(enable),
        // RTS / RX_fsm
        .seq_busy(seq_busy)
    );

// ------------------------------ slave dut wiring ---------------------------------------
// ---------------------------------------------------------------------------------------
    async_fifo u_fifo (
        .rclk(clk), .wclk(clk),
        .rrst_n(rst_n), .wrst_n(rst_n),
        .wr_bus(fifo_bus), .rd_bus(fifo_bus)
    );

    img_reader u_img_reader (
        .wclk(clk),
        .wrst_n(rst_n),
        .img_start(img_start_s), .enable(enable_s),        // synchronized, as in chip_top
        // FIFO
        .fifo_bus(fifo_bus),
        // ROM
        .rom_red_data(rom_red_data), .rom_green_data(rom_green_data), .rom_blue_data(rom_blue_data), .rom_addr(rom_addr)
    );

    // ---------- synchronizers, as in chip_top (one clock here: clk_src = clk_dest = clk) ----------
    pulse_sync u_img_start_sync (                       // sequencer -> img_reader, 1-cycle pulse
        .clk_src(clk), .clk_dest(clk),
        .rst_src_n(rst_n), .rst_dest_n(rst_n),
        .d(img_start), .q(img_start_s)
    );

    sync_ndff u_enable_sync (                           // sys_rgf -> img_reader, level
        .clk(clk), .rst_n(rst_n),
        .d(enable), .q(enable_s)
    );

    pulse_sync u_overflow_sync (                        // FIFO write side -> sequencer, 1-cycle pulse
        .clk_src(clk), .clk_dest(clk),
        .rst_src_n(rst_n), .rst_dest_n(rst_n),
        .d(fifo_bus.overflow), .q(fifo_overflow_s)
    );

    // ---------- RGFs ----------
    img_rgf u_img_rgf (
        .clk(clk),
        .rst_n(rst_n),
        .img_idle(img_idle),.img_row(img_row), .img_col(img_col),
        .img_complete(img_complete), .img_error(img_error), .start_img(rgf_start_img),
        .bus(img_rgf_bus)
    );

    fifo_rgf u_fifo_rgf (
        .clk(clk), .clk_ROM(clk),
        .rst_n(rst_n), .rst_ROM_n(rst_n),
        .fifo_bus(fifo_bus), .bus(fifo_rgf_bus)
    );

    cnt_rgf u_cnt_rgf (
        .clk(clk),
        .rst_n(rst_n),
        .rx_pkt(rx_pkt), .color_msg(color_msg), .cfg_msg(cfg_msg), .tx_pkt(tx_pkt),
        .bus(cnt_rgf_bus), .parse_err(parse_err), .parity_err(1'b0)
    );

    sys_rgf u_sys_rgf (
        .clk(clk),
        .rst_n(rst_n),                         // chip_top uses hw_rst_n here
        .sw_rst(sw_rst),
        .invalid_addr_evt(invalid_addr_evt), .ro_wr_evt(ro_wr_evt), .enable(enable),
        .bus(sys_rgf_bus)
    );

// ----------------------------------- clock ---------------------------------------------
// ---------------------------------------------------------------------------------------

    always #(CLK_PERIOD/2) clk = ~clk;

// ----------------------------------- ROM -----------------------------------------------
// ---------------------------------------------------------------------------------------
    typedef struct packed {
    logic [PUSH_WIDTH-1:0] r, g, b;
    } rom_word_t;

    // the ROM generator encodes the RGB as the number of pixel that was picked
    function automatic rom_word_t gen_rom_word(logic [ROM_ADDR_W-1:0] rom_addr);
        rom_word_t word;
        logic [3*BYTE-1:0] pixel_num;
        for (int i = 0; i < PUSH_BYTES_NUM; i++) begin
            pixel_num = (3*BYTE)'(rom_addr) * PUSH_BYTES_NUM + (3*BYTE)'(i);   // pixel number = 4*addr + i
            word.r[PUSH_WIDTH-1 - i*BYTE -: BYTE] = pixel_num[3*BYTE-1 -: BYTE];  // pixel_num[23:16]
            word.g[PUSH_WIDTH-1 - i*BYTE -: BYTE] = pixel_num[2*BYTE-1 -: BYTE];  // pixel_num[15:8]
            word.b[PUSH_WIDTH-1 - i*BYTE -: BYTE] = pixel_num[BYTE-1   -: BYTE];  // pixel_num[7:0]
        end
        return word;
    endfunction

    always @(posedge clk) begin
        rom_red_data   <= gen_rom_word(rom_addr).r;
        rom_green_data <= gen_rom_word(rom_addr).g;
        rom_blue_data  <= gen_rom_word(rom_addr).b;
    end

// ----------------------------------- TX uart -------------------------------------------
// ---------------------------------------------------------------------------------------
    localparam int MSG_CYCLES = 1;   // in a real module should be 16000 cycles
    int tx_delay = MSG_CYCLES;       // cycles from tx_valid to msg_done, a test can change it

    always @(posedge clk) begin : msg_done_generator
        msg_done <= 1'b0;                      // default: no pulse
        if (tx_valid) begin                    
            repeat (tx_delay) @(posedge clk);  // the uart transmission time wait
            msg_done <= 1'b1;                  // 1-cycle pulse
        end
    end

    // --------- output msg -------------

    typedef struct packed {
        logic [BYTE-1:0] b0;      // [127:120]
        logic [BYTE-1:0] b1;      // [119:112]
        logic [BYTE-1:0] b2;      // [111:104]
        logic [BYTE-1:0] b3;      // [103:96]
        logic [BYTE-1:0] b4;      // [95:88]
        logic [BYTE-1:0] b5;      // [87:80]
        logic [BYTE-1:0] b6;      // [79:72]
        logic [BYTE-1:0] b7;      // [71:64]
        logic [BYTE-1:0] b8;      // [63:56]
        logic [BYTE-1:0] b9;      // [55:48]
        logic [BYTE-1:0] b10;     // [47:40]
        logic [BYTE-1:0] b11;     // [39:32]
        logic [BYTE-1:0] b12;     // [31:24]
        logic [BYTE-1:0] b13;     // [23:16]
        logic [BYTE-1:0] b14;     // [15:8]
        logic [BYTE-1:0] b15;     // [7:0]
    } msg_bytes_t;

    
// ----------------------------------- PC messages ---------------------------------------
// ---------------------------------------------------------------------------------------

    localparam int LIST_MAX = 32;
    logic [ADDR_W-1:0] pc_input_list [LIST_MAX];    // addresses the PC reads, in order
    int list_size  = 0;                             // how many addresses were added
    int list_count;                                 // the line waiting for its response
    logic [$clog2(ROM_WIDTH*ROM_DEPTH*3)-1:0] pixel_count, response_count;

    task automatic write_message (input logic [ADDR_W-1:0] addr, input logic [DATA_W-1:0] data);      
        @(negedge clk);          
        req_addr = addr;
        req_wdata = data;
        req_wen  = 'b1;
        @(negedge clk);              
        req_wen  = 'b0;      
    endtask

    task automatic read_message (input logic [ADDR_W-1:0] addr);
        @(negedge clk);          
        req_addr = addr;
        req_ren  = 'b1;
        @(negedge clk);              
        req_ren  = 'b0;
    endtask

    task automatic run_pc_list(input int first, input int count);  
        for (int i = first; i < first + count; i++) begin
            wait (!seq_busy);                 // one request at a time
            if (response_count != i)          // check if busy flag was off before the last response was received 
                $error("[%0t] seq_busy is low but only %0d of %0d responses were received", $time, response_count, i);
            @(negedge clk);
            req_addr = pc_input_list[i];
            req_ren  = 1'b1;
            $display("[%0t] PC read %0d sent (addr 0x%03h), pixel_count = %0d",
                     $time, i, pc_input_list[i][11:0], pixel_count);
            @(negedge clk);
            req_ren  = 1'b0;
            repeat (2) @(posedge clk);        // let seq_busy rise before the next wait
        end
    endtask

    task automatic add_read_to_list(input logic [ADDR_W-1:0] addr);
        pc_input_list[list_size] = addr;
        list_size++;
    endtask
    
// ----------------------- character translation functions -------------------------------
// ---------------------------------------------------------------------------------------

    // one hex digit (0..15) -> its ASCII character "0".."9", "A".."F" (same as in msg_composer)
    function automatic logic [BYTE-1:0] hex_char(input logic [3:0] v);
        return (v <= 4'd9) ? 8'("0") + 8'(v) : 8'("A") + 8'(v) - 8'd10;
    endfunction
    
// ----------------------------------- monitors ------------------------------------------
// ---------------------------------------------------------------------------------------

    localparam int BUSY_MAX = 100;          // longest legal time (in clock cycles) for seq_busy to stay high
    int busy_cycles;

    // img_start is a 1-cycle pulse
    assert property (@(posedge clk) img_start |=> !img_start)
        else $error("[%0t] img_start is high for more than one cycle", $time);
    

    // img_start only when enabled and idle
    assert property (@(posedge clk) img_start |-> enable && img_idle)
        else $error("[%0t] img_start while enable = %0b, img_idle = %0b", $time, enable, img_idle);
    

    always @(posedge clk or negedge rst_n) begin : check_busy_not_stuck
        if (!rst_n)
            busy_cycles <= 0;
        else if (seq_busy) begin
            busy_cycles <= busy_cycles + 1;
            if (busy_cycles == BUSY_MAX)    
                $error("[%0t] seq_busy has been high for %0d cycles", $time, busy_cycles);
        end
        else
            busy_cycles <= 0;               // busy dropped, start counting again next time it is up
    end

    always @(posedge clk) begin : check_errors
        if (img_error & fifo_overflow_s) begin          // img_error comes from the synchronized overflow
            $error("[%0t] received overflow", $time);
        end
        else if (img_error & fifo_bus.underflow) begin
            $error("[%0t] received underflow", $time);
        end
        else if (img_error) begin
            $error("[%0t] received unexpected error in rgf", $time);
        end
        else if (fifo_overflow_s) begin
            $error("[%0t] received unexpected overflow", $time);
        end
        else if (fifo_bus.underflow) begin
            $error("[%0t] received unexpected underflow", $time);
        end
    end

    logic image_done_flag;   // 1 = an image finished and no new one started yet
    msg_bytes_t chk_msg;
    assign chk_msg = tx_msg;

    always @(posedge clk or negedge rst_n) begin : check_message_validity
        if (!rst_n) begin
            pixel_count <= '0;
            response_count <= '0;
            list_count <= 0;                    
        end
        else if(tx_valid) begin

            if({chk_msg.b0, chk_msg.b1}   == "{R" && 
               {chk_msg.b5, chk_msg.b6}   == ",C" && 
               {chk_msg.b10, chk_msg.b11} == ",P" &&
                chk_msg.b15               == "}") begin

                if (image_done_flag)
                    $error("[%0t] pixel message after img_complete (pixel_count = %0d)", $time, pixel_count);

                // check if the row is correct 
                if ({chk_msg.b2, chk_msg.b3, chk_msg.b4} !== 24'(pixel_count / IMG_WIDTH))
                    $error("[%0t] pixel %0d: row = %0d, expected %0d", $time, pixel_count,
                            {chk_msg.b2, chk_msg.b3, chk_msg.b4}, pixel_count / IMG_WIDTH);
                // check if the column is correct
                if ({chk_msg.b7, chk_msg.b8, chk_msg.b9} !== 24'(pixel_count % IMG_WIDTH))
                    $error("[%0t] pixel %0d: col = %0d, expected %0d", $time, pixel_count,
                            {chk_msg.b7, chk_msg.b8, chk_msg.b9}, pixel_count % IMG_WIDTH);
                // pixel message number pixel_count: ROM word = 
                if ({chk_msg.b12, chk_msg.b13, chk_msg.b14} !== FIFO_WIDTH'(pixel_count))
                    $error("[%0t] pixel %0d: got {R,G,B} = %h%h%h, expected %h", $time, pixel_count,
                            chk_msg.b12, chk_msg.b13, chk_msg.b14, FIFO_WIDTH'(pixel_count));

                pixel_count <= pixel_count + 1'b1;    // next pixel message
            end
            // if the message is a response to a PC command, check if it fits the commands record
            else if ({chk_msg.b0, chk_msg.b1}   == "{R" &&
                     {chk_msg.b5, chk_msg.b6}   == ",V" &&
                     {chk_msg.b10, chk_msg.b11} == ",V" &&
                      chk_msg.b15               == "}") begin

            if (list_count >= list_size)
                $error("[%0t] response with no matching read: %h", $time, chk_msg);
            else begin
                if ({chk_msg.b2, chk_msg.b3, chk_msg.b4} !==
                    {hex_char(pc_input_list[list_count][11:8]),
                     hex_char(pc_input_list[list_count][7:4]),
                     hex_char(pc_input_list[list_count][3:0])})
                    $error("[%0t] list line %0d: response address is %s, expected 0x%03h", $time, list_count,
                        {chk_msg.b2, chk_msg.b3, chk_msg.b4}, pc_input_list[list_count][11:0]);

                list_count <= list_count + 1;
                end
                response_count <= response_count + 1'b1;
            end
            else $error("[%0t] invalid message: %h", $time, chk_msg);
        end
    end

    always @(posedge clk or negedge rst_n) begin : check_pixel_total
    if (rst_n && img_complete && pixel_count != (IMG_WIDTH*IMG_HEIGHT))
        $error("[%0t] img_complete after %0d pixels, expected %0d",
               $time, pixel_count, IMG_WIDTH*IMG_HEIGHT);
end

    int full_count, empty_count;                      // how many time the FIFO weas full or empty
    int full_period, empty_period;
    int longest_full_period, longest_empty_period;    // for how many cycles the FIFO was full or empty in a row
    logic while_reading;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) while_reading <= '0;
        else if (img_start_s) while_reading <= '1;     // img_reader starts when the synchronized start arrives
        else if (img_complete) while_reading <= '0;
    end
    
    always @(posedge clk or negedge rst_n) begin : check_full_periods
        if (!rst_n) begin
            full_count  <= 0;
            full_period <= 0;
            longest_full_period  <= 0;
        end
        else if (while_reading) begin
            if (!fifo_bus.full) full_period  <= 0;
            else begin
                if (full_period == 0) full_count <= full_count + 1;
                full_period <= full_period + 1; 
                if (full_period == longest_full_period) longest_full_period <= longest_full_period + 1;    
            end
        end
    end

    always @(posedge clk or negedge rst_n) begin : check_empty_periods
        if (!rst_n) begin
            empty_count <= 0; 
            empty_period <= 0;   
            longest_empty_period <= 0;
        end
        else if (while_reading) begin
            if (!fifo_bus.empty) empty_period <= 0;    
            else begin
                if (empty_period == 0) empty_count <= empty_count + 1;
                empty_period <= empty_period + 1; 
                if (empty_period == longest_empty_period) longest_empty_period <= longest_empty_period + 1;    
            end
        end
    end

    // The sequencer pauses the ROM -> FIFO writes at almost_full and resumes them at almost_empty.
    // The pops are limited only by empty (rd_en = enable && !tx_busy && !empty && !rsp_pending).
    localparam int RESUME_MAX = 8;      // writes must start again within this many cycles after a resume
    logic pause_flag;                   // reference of the pause flag, built from the FIFO flags only
    int   pause_events, resume_events;  // how many times the flow control stopped / restarted the writes
    int   no_wr_cycles;                 // cycles without a write while writes are allowed
    logic last_rom_word;
    int wr_while_paused;
    assign last_rom_word = (rom_addr == ROM_ADDR_W'(ROM_DEPTH-1));

    always @(posedge clk or negedge rst_n) begin : flow_control_monitor
        if (!rst_n) begin
            pause_flag    <= 1'b0;
            pause_events  <= 0;
            resume_events <= 0;
            no_wr_cycles  <= 0;
        end
        else begin
            // the pause flag set at almost_full and cleared at almost_empty
            if (fifo_bus.almost_full) begin
                if (!pause_flag) pause_events <= pause_events + 1;
                pause_flag <= 1'b1;
            end
            else if (fifo_bus.almost_empty) begin
                if (pause_flag) resume_events <= resume_events + 1;
                pause_flag <= 1'b0;
            end
           // checks if data is written to the fifo when it's suppose to stop
           if (!pause_flag) wr_while_paused <= 0;
            else if (fifo_bus.wr_en) begin
                wr_while_paused <= wr_while_paused + 1;
                if (wr_while_paused == 2*PUSH_BYTES_NUM)
                    $error("[%0t] too many writes after almost_full", $time);
            end
            // checks that when writes are allowed they must happen
            if (!while_reading || pause_flag || fifo_bus.wr_en || fifo_bus.full || last_rom_word || !enable_s)
                no_wr_cycles <= 0;
            else begin
                no_wr_cycles <= no_wr_cycles + 1;
                if (no_wr_cycles == RESUME_MAX)
                    $error("[%0t] no write for %0d cycles although the FIFO is not paused (level = %0d)",
                            $time, RESUME_MAX, fifo_bus.wr_level);
            end

            // checks that pops are limited by empty only
            if (fifo_bus.rd_en && fifo_bus.empty)
                $error("[%0t] pop from an empty FIFO", $time);
        end
    end

    always @(posedge clk or negedge rst_n) begin : image_is_done_flag
        if (!rst_n)              image_done_flag <= 1'b0;
        else if (img_start)      image_done_flag <= 1'b0;
        else if (img_complete)   image_done_flag <= 1'b1;
    end
    logic img_complete_d;

    always @(posedge clk or negedge rst_n) begin : end_of_image_check
        if (!rst_n) img_complete_d <= 1'b0;
        else begin
            img_complete_d <= img_complete;
            if (img_complete_d && !img_start) begin     // one cycle after img_complete
                if (!fifo_bus.empty) $error("[%0t] FIFO not empty after the image ended", $time);
                if (!img_idle)       $error("[%0t] img_idle is 0 after the image ended", $time);
            end
        end
    end


    localparam int TIMEOUT_CYCLES = 5_000_000; 
    int sim_cycles;

    always @(posedge clk or negedge rst_n) begin : clock_timeout
        if (!rst_n) 
            sim_cycles <= 0;
        else begin
            sim_cycles <= sim_cycles + 1;
            if (sim_cycles == TIMEOUT_CYCLES)
                $fatal(1, "[%0t] TIMEOUT: the test did not finish in %0d cycles", $time, TIMEOUT_CYCLES);
        end
    end

// --------------------------- initial functions and tasks--------------------------------
// ---------------------------------------------------------------------------------------

    localparam int EVENTS = 3;
    int flow_ctrl_cycles;                              // cycles waited in the flow control test

    logic [63:0] clk_cycles;
    logic [63:0] cycle_count;
    
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) cycle_count <= '0;
        else cycle_count <= cycle_count + 1;
    end

    task automatic reset ();
        rst_n = '0;
        repeat (2) @(negedge clk); 
        rst_n = '1;
    endtask
    
    function automatic void data_display ();
        $display("Finished photo output after %0d cycles", cycle_count - clk_cycles);
        $display("amount of empty FIFO instances: [%0d]", empty_count);
        $display("longest empty FIFO instance: [%0d]", longest_empty_period);
        $display("amount of full FIFO instances: [%0d]", full_count);
        $display("longest full FIFO instance: [%0d]", longest_full_period);
    endfunction

    // every mapped register address (same order as regs_addr_t in pkg_rgf)
    regs_addr_t all_regs [14] = '{IMG_STATUS, IMG_TX_MON, IMG_CTRL, FIFO_CFG, FIFO_STATUS,
                                  PARSE_ERR_CNT, RX_PKT_CNT, TX_PKT_CNT, COLOR_MSG_CNT, CFG_MSG_CNT,
                                  PARITY_ERR_CNT, SYS_CTRL, SYS_STATUS, SYS_VERSION};

    // start while enable = 0: nothing may happen, and nothing may start by itself when enable returns
    task automatic test_start_with_enable_off();
        logic [ROM_ADDR_W-1:0] addr0;
        write_message(SYS_CTRL, DATA_W'('b00));          // bit1 = enable, bit0 = sw_rst
        repeat (5) @(posedge clk);
        addr0 = rom_addr;
        write_message(IMG_CTRL, DATA_W'('d1));           // start
        for (int i = 0; i < 100; i++) begin
            @(posedge clk);
            if (img_start || fifo_bus.wr_en || rom_addr != addr0 || !img_idle)
                $error("[%0t] activity while enable = 0", $time);
        end
        write_message(SYS_CTRL, DATA_W'('b10));          // enable = 1
        repeat (50) @(posedge clk);
        if (img_start || rom_addr != addr0 || !img_idle)
            $error("[%0t] an image started by itself when enable returned", $time);
    endtask

    // enable drops in the middle of an image: everything stops, and the image finishes correctly after it returns
    task automatic test_enable_toggle_mid_image();
        logic [ROM_ADDR_W-1:0] addr0;
        logic [$bits(pixel_count)-1:0] count0;
        write_message(IMG_CTRL, DATA_W'('d1));
        repeat (300) @(posedge clk);                     // the image is running
        write_message(SYS_CTRL, DATA_W'('b00));          // enable = 0
        repeat (20) @(posedge clk);                      // let the buffer (4 pixels) and the current message finish
        addr0  = rom_addr;
        count0 = pixel_count;
        for (int i = 0; i < 100; i++) begin
            @(posedge clk);
            if (rom_addr != addr0 || fifo_bus.wr_en || pixel_count != count0)
                $error("[%0t] activity while enable = 0 in the middle of an image", $time);
        end
        write_message(SYS_CTRL, DATA_W'('b10));          // enable = 1
        wait (img_complete);                             // the monitors check every pixel and the total count
    endtask

    // reset in the middle of an image, then a full new image from pixel 0
    task automatic test_reset_mid_image();
        write_message(IMG_CTRL, DATA_W'('d1));
        repeat (300) @(posedge clk);
        reset();
        @(posedge clk);
        if (!fifo_bus.empty || fifo_bus.full) $error("[%0t] FIFO flags wrong after reset", $time);
        if (!img_idle)                        $error("[%0t] img_idle is 0 after reset", $time);
        if (pixel_count != 0)                 $error("[%0t] pixel_count not cleared by reset", $time);
        if (rom_addr != 0)                    $error("[%0t] rom_addr not cleared by reset", $time);
        write_message(IMG_CTRL, DATA_W'('d1));           // the monitors check that this one starts at pixel 0
        wait (img_complete);
    endtask

// ------------------------------------- initial -----------------------------------------
// ---------------------------------------------------------------------------------------
    
    initial begin
        // begin with system reset
        reset();
        //checks the thresholds on the fifo_rgf
        @(posedge clk);
        if (fifo_bus.almost_full_threshold  !== FIFO_ADDR'(FIFO_AF_THR_RST) ||
            fifo_bus.almost_empty_threshold !== FIFO_ADDR'(FIFO_AE_THR_RST))
            $error("[%0t] wrong FIFO thresholds after reset", $time);

        // add a read of every register to the list
        foreach (all_regs[i]) add_read_to_list(all_regs[i]);
        @(posedge clk);
        run_pc_list(0, list_size);                
    

        // write a "start read" message, monitor checks the output ROM data
        @(posedge clk);
        write_message(IMG_CTRL, DATA_W'('d1)); 
        clk_cycles = cycle_count;
        $display("Reading message sent at [%0t]", $time);
        wait(img_complete);
        data_display();

        
        reset();

        // start another ROM read and this time add a few messages during the read process
        @(posedge clk);
        write_message(IMG_CTRL, DATA_W'('d1)); 
        clk_cycles = cycle_count;
        $display("Message mid ROM read test starts at [%0t]", $time);
        // PC reads while the ROM is being read: a new list (the first one was sent before the reset)
        list_size = 0;
        add_read_to_list(IMG_TX_MON);           
        add_read_to_list(FIFO_STATUS);
        add_read_to_list(IMG_STATUS);
        add_read_to_list(FIFO_CFG);             
        repeat (50) @(posedge clk);   
        fork          
            begin : pc_messages                 // the PC reads: send them and wait until their responses are out
                run_pc_list(0, 3);              // lines 0->2, each one waits for the previous one to finish
                for (int i = 1; i <= 3; i++) begin
                    wait (response_count >= i);
                    $display("[%0t] response to PC read %0d is out, pixel_count = %0d, %0d cycles after the first request",
                             $time, i-1, pixel_count, ($time - clk_cycles) / 64'(CLK_PERIOD));
                end
                repeat (200) @(posedge clk);    // gap
                run_pc_list(3, 1);              // line 3
                wait (response_count >= 4);
                $display("[%0t] response to PC read 3 is out, pixel_count = %0d, %0d cycles after the first request",
                         $time, pixel_count, ($time - clk_cycles) / 64'(CLK_PERIOD));
            end
            begin : image_done                  
                wait (img_complete);
            end
        join                                    // continues when both are done
        data_display();

        reset();

        //  make the FIFO fill up by slowing the TX, so the sequencer must pause the writes and resume them
        tx_delay = 50;                          
        @(posedge clk);
        write_message(IMG_CTRL, DATA_W'('d1));
        clk_cycles = cycle_count;
        $display("[%0t] flow control test: started, tx_delay = %0d", $time, tx_delay);
        // wait for a few full pause / resume rounds, but not more than 20000 cycles
        flow_ctrl_cycles = 0;
        while (!(pause_events >= EVENTS && resume_events >= EVENTS) && flow_ctrl_cycles < 20000) begin
            @(posedge clk);
            flow_ctrl_cycles++;
        end
        if (!(pause_events >= EVENTS && resume_events >= EVENTS))
            $error("[%0t] flow control timeout: only %0d pauses and %0d resumes in %0d cycles",
                   $time, pause_events, resume_events, flow_ctrl_cycles);
        $display("[%0t] flow control test: pauses = %0d, resumes = %0d", $time, pause_events, resume_events);
        tx_delay = MSG_CYCLES;        
        wait (img_complete);
        data_display();

        reset();  
        test_start_with_enable_off();
        $display("[%0t] test_start_with_enable_off: done", $time);
        
        reset();  
        test_enable_toggle_mid_image();
        $display("[%0t] test_enable_toggle_mid_image: done", $time);

        reset();  
        test_reset_mid_image();
        $display("[%0t] test_reset_mid_image: done", $time);

        $finish;
    end

endmodule
    
