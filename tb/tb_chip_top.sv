`timescale 1ns/1ps

//tb_chip_top - system-level testbench for Lab 10
//  The testbench plays the PC: it only touches the chip_top pins.
//    uart_rxd : sends write / read commands (8E1: 8 data bits LSB first, even parity), waits while uart_rts is high
//    uart_txd : receives the 16-byte messages and checks every one of them
//    uart_cts : back pressure from the PC
//  Messages:
//    write    {W A2 A1 A0 , V 00 DH1 DH0 , V 00 DL1 DL0}    address = 3 ASCII hex characters, data = binary
//    read     {R A2 A1 A0}
//    response {R A2 A1 A0 , V 00 DH1 DH0 , V 00 DL1 DL0}
//    pixel    {R R2 R1 R0 , C C2 C1 C0 , P R  G  B}         row / col = 24-bit binary
//  The expected pixels come from a second instance of the ROM (u_ref_rom).
//  Lab 9 additions: reset synchronizer (reset de-assertion), parse error counter, sustained throughput.
//  Lab 10 additions:
//    - the UART has a parity bit and runs on mux_clk (the PLL clock), not on clk: the PC side of the
//      testbench is timed by its own clock (uclk), with the same frequency as the PLL
//    - PLL and clock mux: lock, frequency of pll_clk / mux_clk, glitch-free switch, break before make
//    - the reset of every clock domain (clk, mux_clk, pll_clk): asynchronous assert, synchronous release
//    - how fast the image goes out: pixel messages per second and the time of a whole image

module tb_chip_top;
    import pkg_sys::*;
    import pkg_rgf::*;

    localparam int CLK_PERIOD = 10;                     // ns, 100 MHz (timescale is 1ns)
    localparam int PLL_MHZ = CLK_FREQ_HZ/1_000_000;     // 420: frequency of pll_clk (CLK_FREQ_HZ is the UART clock)
    localparam int CPB = 16;                            // UART clocks (mux_clk) per bit in simulation (the chip default is 35 = 12 Mbps)
    localparam int FRAME_BITS = 11;                     // start + 8 data + parity + stop
    localparam int BYTE_CLKS = FRAME_BITS*CPB;          // one UART byte, in UART clocks
    localparam int MSG_CLKS = MSG_LEN*BYTE_CLKS;        // one 16-byte message, in UART clocks
    localparam int LOCK_TIMEOUT = 200_000;              // clk cycles (2 ms) to wait for the PLL lock and the clock switch
    localparam real MIN_PULSE = 3.0;                    // ns: shortest legal mux_clk pulse (half a pll_clk cycle is 1.19 ns)
    localparam bit QUICK = 1;                           // 1 = short run (about 4 minutes), 0 = long run that also checks colours
    localparam int N_SHORT = QUICK ? 600 : 16_000;      // pixels to receive in the first image. The image starts with 13,971
                                                        // white pixels: fewer than ~14,500 does not check any colour
    localparam bit FULL_IMAGE = 0;                      // 1 = receive the whole image at the end (long simulation)
    localparam int N_PIXELS = IMG_HEIGHT*IMG_WIDTH;     // 65536
    localparam int TIMEOUT_CYCLES = FULL_IMAGE ? 400_000_000 : 100_000_000;
    localparam int PIX_TIMEOUT = 40;                    // message times without a new pixel message before wait_pixels gives up
    localparam int N_MEASURE  = 200;                    // pixel messages in the throughput measurement
    localparam logic [11:0] UNMAPPED_ADDR = 12'h038;    // first aligned address after SYS_VERSION

    //expected register values, from the package (they follow FIFO_DEPTH)
    localparam logic [DATA_W-1:0] FIFO_CFG_RST = DATA_W'({FIFO_AE_THR_RST, FIFO_AF_THR_RST});
    localparam logic [DATA_W-1:0] FIFO_CFG_ONES = (32'd1 << (2*FIFO_THR_W)) - 32'd1;
    localparam int FULL_BIT = FIFO_LVL_W;               // FIFO_STATUS bits after the level field
    localparam int EMPTY_BIT = FIFO_LVL_W + 1;
    localparam int AL_EMPTY_BIT = FIFO_LVL_W + 3;
    localparam int OVERFLOW_BIT = FIFO_LVL_W + 4;
    localparam int UNDERFLOW_BIT = FIFO_LVL_W + 5;
    localparam logic [DATA_W-1:0] FIFO_STATUS_RST = (32'd1 << EMPTY_BIT) | (32'd1 << AL_EMPTY_BIT);

    logic clk = 0;
    logic uclk = 0;                             // clock of the PC side (UART bit timing), same frequency as pll_clk
    logic cpu_resetn = 0;
    logic uart_rxd = 1;                         // PC -> FPGA, idle = 1
    logic uart_cts = 0;                         // PC -> FPGA flow control, 0 = PC can receive
    logic uart_txd;                             // FPGA -> PC
    logic uart_rts;                             // FPGA -> PC flow control, 1 = FPGA is busy

//DUT
    chip_top #(.CLKS_PER_BIT(CPB)) dut (
        .clk (clk),
        .cpu_resetn (cpu_resetn),
        .uart_rxd (uart_rxd),
        .uart_cts (uart_cts),
        .uart_txd (uart_txd),
        .uart_rts (uart_rts)
    );

//clocks
    always #(CLK_PERIOD/2) clk = ~clk;
    always #3.906 uclk = ~uclk;                 // 7.812 ns: the PC is not locked to the FPGA clock (2.381 ns)

    int sim_cycles = 0;

    always @(posedge clk) begin : clock_timeout
        sim_cycles <= sim_cycles + 1;
        if (sim_cycles == TIMEOUT_CYCLES)
            $fatal(1, "[%0t] TIMEOUT: the test did not finish in %0d cycles", $time, TIMEOUT_CYCLES);
    end

//checkers
    int checks = 0, errors = 0, warnings = 0;
    int n_pix_errors = 0;                       // pixel messages with a wrong row / column / colour

    int pixel_count = 0;                        // pixel messages received
    int response_count = 0;                     // read responses received
    logic [11:0] rsp_addr;                      // last read response
    logic [DATA_W-1:0] rsp_data;
    logic [DATA_W-1:0] rd_val;                  // value of the last read

    task automatic check(input string name, input logic ok);
        checks++;
        if (ok) $display("  Pass  %s", name);
        else begin
            $display("  fail  %s", name);
            //what the testbench saw until now
            $display("        got: last response addr 0x%03h data 0x%08h, pixel messages %0d, read responses %0d",
                     rsp_addr, rsp_data, pixel_count, response_count);
            $display("             uart_rts %0b, rst_n %0b, hw_rst_n %0b, mux_rst_n %0b, pll_locked %0b, time %0t",
                     uart_rts, dut.rst_n, dut.hw_rst_n, dut.mux_rst_n, dut.pll_locked, $time);
            errors++;
        end
    endtask

    //an error that is found by one of the monitors (not by a check of the test sequence)
    task automatic report(input string what);
        $display("  Fail  [%0t] %s", $time, what);
        errors++;
    endtask

    //a known behaviour that is measured and printed, but not counted as an error (it is explained in the report)
    task automatic warn(input string what);
        $display("  WARNING  [%0t] %s", $time, what);
        warnings++;
    endtask

//clock monitor (looks at the internal clocks of chip_top): counts the edges and measures every mux_clk pulse
    int mux_edges = 0, pll_edges = 0;                           // rising edges of mux_clk / pll_clk since the start
    realtime clk_edge_t = 0, mux_edge_t = 0, pll_edge_t = 0;    // time of the last rising edge of each clock
    realtime mux_fall_t = 0;                                    // time of the last falling edge of mux_clk
    realtime min_high = 1000.0, min_low = 1000.0;               // shortest mux_clk pulses that were seen, ns
    int glitch_cnt = 0;                                         // mux_clk pulses shorter than MIN_PULSE
    int overlap_cnt = 0;                                        // times that both clocks were enabled together in the clock mux
    realtime sel_off_t = 0, sel_on_t = 0;                       // clock switch: time that clk was cut / pll_clk was enabled

    always @(posedge clk) clk_edge_t = $realtime;
    always @(posedge dut.pll_clk) begin
        pll_edge_t = $realtime;
        pll_edges++;
    end

    //the pulses are checked only while the system is out of reset: a reset stops mux_clk in the middle of a cycle
    always @(posedge dut.mux_clk) begin
        mux_edge_t = $realtime;
        mux_edges++;
        if (cpu_resetn && dut.rst_n && mux_fall_t != 0) begin
            if ($realtime - mux_fall_t < min_low) min_low = $realtime - mux_fall_t;
            if ($realtime - mux_fall_t < MIN_PULSE) begin
                glitch_cnt++;
                if (glitch_cnt <= 5) warn($sformatf("mux_clk short pulse: low for %0.3f ns", $realtime - mux_fall_t));
            end
        end
    end

    always @(negedge dut.mux_clk) begin
        mux_fall_t = $realtime;
        if (cpu_resetn && dut.rst_n) begin
            if ($realtime - mux_edge_t < min_high) min_high = $realtime - mux_edge_t;
            if ($realtime - mux_edge_t < MIN_PULSE) begin
                glitch_cnt++;
                if (glitch_cnt <= 5) warn($sformatf("mux_clk short pulse: high for %0.3f ns", $realtime - mux_edge_t));
            end
        end
    end

    //break before make: the two clock enables of the clock mux are never high together
    always @(dut.u_clk_mux.sync1_o or dut.u_clk_mux.sync2_o) begin
        if (dut.u_clk_mux.sync1_o === 1'b1 && dut.u_clk_mux.sync2_o === 1'b1) begin
            overlap_cnt++;
            report("clock mux: clk and pll_clk are enabled together");
        end
    end
    always @(negedge dut.u_clk_mux.sync1_o) sel_off_t = $realtime;
    always @(posedge dut.u_clk_mux.sync2_o) sel_on_t  = $realtime;

//reset synchronizer monitor (looks at the internal resets of chip_top)
//  clk domain     : clk_hw_rst_n (cpu_resetn only), rst_n (cpu_resetn + sw_rst)
//  mux_clk domain : hw_rst_n (cpu_resetn only), mux_rst_n (from rst_n)
//  pll_clk domain : pll_rst_n (from rst_n)
    realtime rst_rise_t = 0, chw_rise_t = 0;    // time that rst_n / clk_hw_rst_n were released
    int rst_low_cnt = 0, hw_low_cnt = 0, chw_low_cnt = 0;  // clocks that a reset was low while the button is released
    int muxr_falls = 0, pllr_falls = 0;        // times that mux_rst_n / pll_rst_n were asserted
    int mux_at_rel = 0;                        // mux_edges when the button was released
    int mux_at_rst = 0, pll_at_rst = 0;        // mux_edges / pll_edges when rst_n was released
    int hw_edges = 0, muxr_edges = 0, pllr_edges = 0;      // clock edges of its own clock that each reset waited
    logic hw_on_edge = 0, muxr_on_edge = 0, pllr_on_edge = 0;   // the reset was released on an edge of its own clock

    always @(posedge cpu_resetn) mux_at_rel = mux_edges;
    always @(posedge dut.clk_hw_rst_n) chw_rise_t = $realtime;
    always @(posedge dut.rst_n) begin
        rst_rise_t = $realtime;
        mux_at_rst = mux_edges;
        pll_at_rst = pll_edges;
    end
    always @(posedge dut.hw_rst_n) begin
        hw_edges   = mux_edges - mux_at_rel;
        hw_on_edge = ($realtime == mux_edge_t);
    end
    always @(posedge dut.mux_rst_n) begin
        muxr_edges   = mux_edges - mux_at_rst;
        muxr_on_edge = ($realtime == mux_edge_t);
    end
    always @(posedge dut.pll_rst_n) begin
        pllr_edges   = pll_edges - pll_at_rst;
        pllr_on_edge = ($realtime == pll_edge_t);
    end
    always @(negedge dut.mux_rst_n) muxr_falls++;
    always @(negedge dut.pll_rst_n) pllr_falls++;

    always @(posedge clk) begin
        if (cpu_resetn) begin
            if (!dut.rst_n) rst_low_cnt++;
            if (!dut.hw_rst_n) hw_low_cnt++;
            if (!dut.clk_hw_rst_n) chw_low_cnt++;
        end
    end

//reference rom - the same rom module as inside the chip, used only to know what the next pixel must be
    int exp_pix = 0;                            // index of the next pixel that must arrive (row*width + col)

    logic [ROM_ADDR_W-1:0] ref_addr;
    logic [ROM_WIDTH-1:0]  ref_red, ref_green, ref_blue;
    logic [BYTE-1:0]       exp_red, exp_green, exp_blue;

    rom u_ref_rom (
        .clk (clk),
        .addr (ref_addr),
        .red_data (ref_red),
        .green_data (ref_green),
        .blue_data (ref_blue)
    );

    //every ROM word holds 4 pixels, pixel 0 in the top byte
    assign ref_addr = ROM_ADDR_W'(exp_pix / PUSH_BYTES_NUM);
    assign exp_red = ref_red  [ROM_WIDTH-1 - BYTE*(exp_pix % PUSH_BYTES_NUM) -: BYTE];
    assign exp_green = ref_green[ROM_WIDTH-1 - BYTE*(exp_pix % PUSH_BYTES_NUM) -: BYTE];
    assign exp_blue = ref_blue [ROM_WIDTH-1 - BYTE*(exp_pix % PUSH_BYTES_NUM) -: BYTE];

//PC receiver - samples uart_txd, builds 16-byte messages and checks each one
    logic [BYTE-1:0] rx_b;                    // byte that is being received
    logic [BYTE-1:0] msg [MSG_LEN];           // message that is being received
    int msg_idx = 0;
    logic ignore_rx = 0;           // 1 = do not check (around a SW reset the stream is cut)

    //throughput measurement: UART clocks (mux_clk) between the start bits of two pixel messages that follow each other
    logic measure = 0;                          // 1 = the measurement is on
    int msg_start_edges = 0;                  // mux_edges at the start bit of the message that is being received
    int last_pix_edges = 0;                   // mux_edges at the start bit of the last pixel message
    int dt_min, dt_max, dt_sum, dt_cnt;       // in UART clocks

    // ASCII hex character -> value (16 = not a hex character)
    function automatic int hex_val(input logic [BYTE-1:0] c);
        if (c >= "0" && c <= "9")      return c - "0";
        else if (c >= "A" && c <= "F") return c - "A" + 10;
        else                           return 16;
    endfunction

    task automatic check_message();
        logic [3*BYTE-1:0] row, col, pixel;
        int dt;
        if (msg[0] != "{" || msg[1] != "R" || msg[5] != "," || msg[10] != "," || msg[15] != "}") begin
            report($sformatf("message with a bad frame: %p", msg));
        end
        else if (msg[6] == "C" && msg[11] == "P") begin                 // pixel message
            row   = {msg[2],  msg[3],  msg[4]};
            col   = {msg[7],  msg[8],  msg[9]};
            pixel = {msg[12], msg[13], msg[14]};
            if (row !== 24'(exp_pix / IMG_WIDTH) || col !== 24'(exp_pix % IMG_WIDTH) ||
                pixel !== {exp_red, exp_green, exp_blue}) begin
                n_pix_errors++;
                if (n_pix_errors <= 10)                                 // print only the first 10, count all of them
                    report($sformatf("pixel %0d: got row %0d col %0d rgb %06h, expected row %0d col %0d rgb %06h",
                           pixel_count, row, col, pixel,
                           exp_pix / IMG_WIDTH, exp_pix % IMG_WIDTH, {exp_red, exp_green, exp_blue}));
                else errors++;
            end
            if (measure) begin
                dt = msg_start_edges - last_pix_edges;
                if (dt_cnt == 0 || dt < dt_min) dt_min = dt;
                if (dt_cnt == 0 || dt > dt_max) dt_max = dt;
                dt_sum += dt;
                dt_cnt++;
            end
            last_pix_edges = msg_start_edges;
            exp_pix++;
            pixel_count++;
        end
        else if (msg[6] == "V" && msg[11] == "V" && msg[7] == 8'h00 && msg[12] == 8'h00 &&
                 hex_val(msg[2]) < 16 && hex_val(msg[3]) < 16 && hex_val(msg[4]) < 16) begin   // read response
            rsp_addr = {4'(hex_val(msg[2])), 4'(hex_val(msg[3])), 4'(hex_val(msg[4]))};
            rsp_data = {msg[8], msg[9], msg[13], msg[14]};
            response_count++;
        end
        else begin
            report($sformatf("unknown message: %p", msg));
        end
    endtask

    always begin : pc_receiver
        @(negedge uart_txd);                            // start bit
        if (msg_idx == 0) msg_start_edges = mux_edges;  // for the throughput measurement
        repeat (CPB/2) @(posedge uclk);                 // middle of the start bit
        if (uart_txd !== 0 && !ignore_rx) report("UART start bit error");
        for (int i = 0; i < BYTE; i++) begin
            repeat (CPB) @(posedge uclk);               // middle of data bit i
            rx_b[i] = uart_txd;                         // LSB first
        end
        repeat (CPB) @(posedge uclk);                   // middle of the parity bit
        if (uart_txd !== ^rx_b && !ignore_rx) report($sformatf("UART parity error on byte 0x%02h", rx_b));
        repeat (CPB) @(posedge uclk);                   // middle of the stop bit
        if (uart_txd !== 1 && !ignore_rx) report("UART stop bit error");
        if (!ignore_rx) begin
            msg[msg_idx] = rx_b;
            if (msg_idx == MSG_LEN-1) begin
                msg_idx = 0;
                check_message();
            end
            else begin
                msg_idx++;
            end
        end
    end

    //uart_rts / uart_txd must never be unknown after reset
    always @(posedge clk) begin : check_rts_known
        if (cpu_resetn && (uart_rts === 1'bx || uart_txd === 1'bx)) report("uart_rts / uart_txd is unknown");
    end

//stimulus helpers
    int n_cmd = 0;                              // valid messages sent since the last reset (= RX_PKT_CNT)
    int n_color = 0;                            // valid colour messages sent since the last reset (= COLOR_MSG_CNT)
    int n_bad = 0;                              // broken messages sent since the last reset (= PARSE_ERR_CNT)
    logic bad_parity = 0;                       // 1 = send_byte sends a wrong parity bit (parity error test)
    int tx_base = 0;                            // messages received before the last reset

    //wait until the PLL is locked, the clock mux moved to pll_clk and the mux_clk domain is out of reset
    task automatic wait_pll();
        int waited;
        waited = 0;
        while (!(dut.pll_locked === 1'b1 && dut.u_clk_mux.sync2_o === 1'b1 && dut.mux_rst_n === 1'b1) &&
               waited < LOCK_TIMEOUT) begin
            @(posedge clk);
            waited++;
        end
        if (waited == LOCK_TIMEOUT) report("the PLL did not lock / the clock mux did not move to pll_clk");
    endtask

    //the UART works at its baud rate only on the PLL clock: every reset waits for it
    task automatic reset();
        cpu_resetn = 0;
        repeat (5) @(negedge clk);
        cpu_resetn = 1;
        wait_pll();
        repeat (20) @(negedge uclk);
    endtask

    // value -> ASCII hex character
    function automatic logic [BYTE-1:0] hex_char(input logic [3:0] v);
        return (v <= 4'd9) ? 8'("0") + 8'(v) : 8'("A") + 8'(v) - 8'd10;
    endfunction

    //one UART byte to the chip. Like a PC with RTS/CTS flow control: waits while uart_rts is high
    task automatic send_byte(input logic [BYTE-1:0] b);
        int waited;
        waited = 0;
        while (uart_rts && waited < 100*MSG_CLKS) begin // the PC waits while the FPGA is busy, but not forever
            @(negedge uclk);
            waited++;
        end
        if (uart_rts) report("uart_rts is stuck high, the byte is sent anyway");
        uart_rxd = 0;                                   // start bit
        repeat (CPB) @(negedge uclk);
        for (int i = 0; i < BYTE; i++) begin
            uart_rxd = b[i];                            // LSB first
            repeat (CPB) @(negedge uclk);
        end
            uart_rxd = ^b ^ bad_parity;                 // even parity bit (bad_parity = 1: wrong bit)
        repeat (CPB) @(negedge uclk);
        uart_rxd = 1;                                   // stop bit
        repeat (CPB) @(negedge uclk);
    endtask

    //a text message, byte after byte (colour messages and broken messages)
    task automatic send_str(input string s);
        for (int i = 0; i < s.len(); i++) send_byte(s[i]);
        repeat (10) @(negedge uclk);
    endtask

    task automatic write_message(input logic [11:0] a, input logic [DATA_W-1:0] d);
        send_byte("{");  send_byte("W");
        send_byte(hex_char(a[11:8]));  send_byte(hex_char(a[7:4]));  send_byte(hex_char(a[3:0]));
        send_byte(",");  send_byte("V");  send_byte(8'h00);  send_byte(d[31:24]);  send_byte(d[23:16]);
        send_byte(",");  send_byte("V");  send_byte(8'h00);  send_byte(d[15:8]);   send_byte(d[7:0]);
        send_byte("}");
        n_cmd++;
        repeat (10) @(negedge uclk);
    endtask

    task automatic read_message(input logic [11:0] a);
        send_byte("{");  send_byte("R");
        send_byte(hex_char(a[11:8]));  send_byte(hex_char(a[7:4]));  send_byte(hex_char(a[3:0]));
        send_byte("}");
        n_cmd++;
    endtask

    //read a register and wait for its response (up to 60 message times)
    task automatic read_reg(input logic [11:0] a);
        int count0, waited;
        count0 = response_count;
        waited = 0;
        read_message(a);
        while (response_count == count0 && waited < 60*MSG_CLKS) begin
            @(posedge uclk);
            waited++;
        end
        if (response_count == count0) begin
            report($sformatf("no response to the read of address 0x%03h", a));
            rd_val = 'x;
        end
        else begin
            if (rsp_addr !== a) report($sformatf("response address 0x%03h, expected 0x%03h", rsp_addr, a));
            rd_val = rsp_data;
        end
    endtask

    task automatic read_check(input logic [11:0] a, input logic [DATA_W-1:0] expected, input string name);
        read_reg(a);
        check($sformatf("%s: read 0x%08h, expected 0x%08h", name, rd_val, expected), rd_val === expected);
    endtask

    //wait until n pixel messages were received.
    //gives up (and reports) if no new pixel message arrives for PIX_TIMEOUT message times
    task automatic wait_pixels(input int n);
        int last, quiet;
        last  = pixel_count;
        quiet = 0;
        while (pixel_count < n && quiet < PIX_TIMEOUT*MSG_CLKS) begin
            @(posedge uclk);
            if (pixel_count != last) begin
                last  = pixel_count;
                quiet = 0;
            end
            else quiet++;
        end
        if (pixel_count < n)
            report($sformatf("the pixel stream stopped: %0d pixel messages received, waiting for %0d", pixel_count, n));
    endtask

    //wait some time and check that no pixel message arrives
    task automatic check_stream_stopped(input string name);
        int count0;
        repeat (3*MSG_CLKS) @(posedge uclk);             // let the message in flight finish
        count0 = pixel_count;
        repeat (5*MSG_CLKS) @(posedge uclk);
        check(name, pixel_count == count0);
    endtask

    //release the reset button 'offset' ns after a rising clk edge and check the reset of every clock domain:
    //  clk     : clk_hw_rst_n and rst_n stay low until the 2nd clk edge after the release, and rise exactly on it
    //  mux_clk : hw_rst_n rises on the 2nd mux_clk edge after the release, mux_rst_n on the 2nd edge after rst_n
    //            (mux_clk starts only after rst_n: the clock mux itself is reset by rst_n)
    //  pll_clk : pll_rst_n rises on the 2nd pll_clk edge after rst_n (pll_clk starts when the PLL starts)
    task automatic check_reset_release(input int offset);
        logic low_before, low_after_1, high_after_2;
        int waited;
        cpu_resetn = 0;
        repeat (4) @(posedge clk);
        @(posedge clk);
        #(offset) cpu_resetn = 1;                       // asynchronous release, in the middle of a clock cycle
        #0.1 low_before = (dut.rst_n === 1'b0) && (dut.clk_hw_rst_n === 1'b0) && (dut.hw_rst_n === 1'b0) &&
                          (dut.mux_rst_n === 1'b0) && (dut.pll_rst_n === 1'b0);
        @(posedge clk);
        #1 low_after_1  = (dut.rst_n === 1'b0) && (dut.clk_hw_rst_n === 1'b0);
        @(posedge clk);
        #1 high_after_2 = (dut.rst_n === 1'b1) && (dut.clk_hw_rst_n === 1'b1);
        check($sformatf("release %0d ns after a clk edge: rst_n and clk_hw_rst_n rise on the 2nd clk edge", offset),
              low_before && low_after_1 && high_after_2 && rst_rise_t == clk_edge_t && chw_rise_t == clk_edge_t);

        waited = 0;
        while (!(dut.hw_rst_n === 1'b1 && dut.mux_rst_n === 1'b1) && waited < 20) begin
            @(posedge clk);
            waited++;
        end
        #1 check($sformatf("  mux_clk domain: hw_rst_n and mux_rst_n rise on a mux_clk edge, after %0d and %0d edges (2, 2)",
                 hw_edges, muxr_edges),
                 dut.hw_rst_n === 1'b1 && dut.mux_rst_n === 1'b1 && hw_on_edge && muxr_on_edge &&
                 hw_edges == 2 && muxr_edges == 2);

        waited = 0;
        while (dut.pll_rst_n !== 1'b1 && waited < LOCK_TIMEOUT) begin
            @(posedge clk);
            waited++;
        end
        #1 check($sformatf("  pll_clk domain: pll_rst_n rises on a pll_clk edge, after %0d edges (2)", pllr_edges),
                 dut.pll_rst_n === 1'b1 && pllr_on_edge && pllr_edges == 2);
    endtask

//the tests
    int count0;
    int err0;                                   // errors at the start of the current step
    int waited;
    int r0, h0;                                 // rst_low_cnt / hw_low_cnt before the SW reset
    int m0, p0, c0;                             // muxr_falls / pllr_falls / chw_low_cnt before the SW reset
    int overhead;                               // UART clocks between two pixel messages that are not UART time
    int period_hw;                              // UART clocks per pixel message at the real baud rate
    int pix_per_s, lab9_per_s;                  // pixel messages per second: this lab / Lab 9
    int n_mux, n_pll;                           // clock edges that were counted in a time window
    int lock_clks;                              // clk cycles from the reset release to pll_locked
    logic level_ok;

    initial begin
        $display("=== tb_chip_top: %0d clocks per UART bit, full image = %0d", CPB, FULL_IMAGE);

        $display("--- 1. PLL and clock mux");
        cpu_resetn = 0;
        repeat (5) @(negedge clk);
        n_mux = mux_edges;
        repeat (5) @(negedge clk);
        check("during reset: pll_locked = 0 and mux_clk is stopped", dut.pll_locked === 1'b0 && mux_edges == n_mux);
        cpu_resetn = 1;
        //before the lock the clock mux gives the system clock
        repeat (8) @(posedge clk);
        n_mux = mux_edges;
        repeat (20) @(posedge clk);
        n_mux = mux_edges - n_mux;
        if (dut.pll_locked === 1'b1)
            $display("        the PLL locked in less than 28 clk cycles: mux_clk before the lock was not measured");
        else
            check($sformatf("before the lock mux_clk = clk: %0d mux_clk edges in 20 clk cycles", n_mux),
                  n_mux >= 19 && n_mux <= 21);
        //lock
        lock_clks = 28;
        while (dut.pll_locked !== 1'b1 && lock_clks < LOCK_TIMEOUT) begin
            @(posedge clk);
            lock_clks++;
        end
        check($sformatf("pll_locked rises, %0d ns after the reset release", lock_clks*CLK_PERIOD),
              dut.pll_locked === 1'b1);
        //after the lock the clock mux moves to the PLL clock
        wait_pll();
        check("after the lock the clock mux moves to pll_clk (clk is cut, pll_clk is enabled)",
              dut.u_clk_mux.sync1_o === 1'b0 && dut.u_clk_mux.sync2_o === 1'b1);
        $display("        clock switch: mux_clk was stopped for %0.3f ns between the two clocks", sel_on_t - sel_off_t);
        n_mux = mux_edges;  n_pll = pll_edges;
        #1000;                                          // 1000 ns: the number of edges is the frequency in MHz
        n_mux = mux_edges - n_mux;  n_pll = pll_edges - n_pll;
        check($sformatf("pll_clk frequency: %0d edges in 1000 ns, expected %0d (%0d MHz)", n_pll, PLL_MHZ, PLL_MHZ),
              n_pll >= PLL_MHZ-1 && n_pll <= PLL_MHZ+1);
        check($sformatf("mux_clk = pll_clk: %0d edges in 1000 ns", n_mux), n_mux >= PLL_MHZ-1 && n_mux <= PLL_MHZ+1);
        check("break before make: clk and pll_clk were never enabled together", overlap_cnt == 0);
        if (glitch_cnt == 0)
            check($sformatf("glitch-free switch: shortest mux_clk pulse %0.3f ns high, %0.3f ns low (limit %0.1f ns)",
                  min_high, min_low, MIN_PULSE), 1'b1);
        else
            warn($sformatf("clock switch: shortest mux_clk pulse %0.3f ns high, %0.3f ns low (limit %0.1f ns)",
                 min_high, min_low, MIN_PULSE));

        $display("--- 2. reset synchronizers of all the clock domains: asynchronous assert, synchronous release");
        @(posedge clk);
        #3 cpu_resetn = 0;                              // press the button in the middle of a clock cycle
        #1 check("all 5 resets assert immediately, without a clock edge",
                 dut.rst_n === 1'b0 && dut.clk_hw_rst_n === 1'b0 && dut.hw_rst_n === 1'b0 &&
                 dut.mux_rst_n === 1'b0 && dut.pll_rst_n === 1'b0);
        check("outputs are idle during reset: uart_txd = 1, uart_rts = 0", uart_txd === 1'b1 && uart_rts === 1'b0);
        check_reset_release(1);
        check_reset_release(3);
        check_reset_release(5);
        check_reset_release(7);
        check_reset_release(9);
        reset();

        $display("--- 3. registers after reset, through the whole UART path");
        read_check(SYS_VERSION[11:0], SYS_VERSION_VAL,  "SYS_VERSION");
        read_check(IMG_STATUS[11:0],  32'h0014_0100,    "IMG_STATUS ready, 256x256");
        read_check(IMG_TX_MON[11:0],  32'h0000_0000,    "IMG_TX_MON");
        read_check(IMG_CTRL[11:0],    32'h0000_0000,    "IMG_CTRL");
        read_check(FIFO_CFG[11:0],    FIFO_CFG_RST,     "FIFO_CFG reset thresholds");
        read_check(FIFO_STATUS[11:0], FIFO_STATUS_RST,  "FIFO_STATUS empty, almost_empty");
        read_check(SYS_CTRL[11:0],    32'h0000_0002,    "SYS_CTRL enable");
        read_check(SYS_STATUS[11:0],  32'h0000_0000,    "SYS_STATUS");
        read_check(RX_PKT_CNT[11:0],    n_cmd,          "RX_PKT_CNT");
        read_check(TX_PKT_CNT[11:0],    response_count, "TX_PKT_CNT");
        read_check(CFG_MSG_CNT[11:0],   n_cmd,          "CFG_MSG_CNT");
        read_check(COLOR_MSG_CNT[11:0], 32'h0000_0000,  "COLOR_MSG_CNT");
        read_check(PARSE_ERR_CNT[11:0], 32'h0000_0000,  "PARSE_ERR_CNT");

        $display("--- 4. write and read back");
        write_message(FIFO_CFG[11:0], 32'hFFFF_FFFF);
        read_check(FIFO_CFG[11:0], FIFO_CFG_ONES, "FIFO_CFG all ones, reserved = 0");
        write_message(FIFO_CFG[11:0], FIFO_CFG_RST);
        read_check(FIFO_CFG[11:0], FIFO_CFG_RST, "FIFO_CFG back to default");

        $display("--- 5. error flags");
        read_check(UNMAPPED_ADDR, 32'h0000_0000, "unmapped address reads 0");
        read_check(SYS_STATUS[11:0], 32'h0000_0001, "SYS_STATUS invalid_addr_err");
        read_check(SYS_STATUS[11:0], 32'h0000_0000, "SYS_STATUS cleared by the read");
        write_message(SYS_VERSION[11:0], 32'h1234_5678);
        read_check(SYS_STATUS[11:0], 32'h0000_0002, "SYS_STATUS ro_wr_err");
        read_check(SYS_VERSION[11:0], SYS_VERSION_VAL, "SYS_VERSION unchanged");
        check("no pixel message before start", pixel_count == 0);

        $display("--- 6a. parser / classifier: broken messages and a colour message");
        send_str("{W02;");                              n_bad++;        // ';' instead of the last address digit
        send_str("{R012,G034,B300}");                   n_bad++;        // colour value above 255
        send_str("{X}");                                n_bad++;        // unknown message type
        read_check(PARSE_ERR_CNT[11:0], n_bad, "PARSE_ERR_CNT counts the broken messages");
        read_check(RX_PKT_CNT[11:0],    n_cmd, "RX_PKT_CNT does not count them");
        send_str("{R012,G034,B255}");                   n_cmd++; n_color++;
        read_check(COLOR_MSG_CNT[11:0], n_color,         "COLOR_MSG_CNT");
        read_check(CFG_MSG_CNT[11:0],   n_cmd - n_color, "CFG_MSG_CNT counts only write / read");
        read_check(PARSE_ERR_CNT[11:0], n_bad,           "PARSE_ERR_CNT unchanged by valid messages");
        read_check(SYS_STATUS[11:0],    32'h0000_0000,   "SYS_STATUS: no register error from the broken messages");

        $display("--- 6b. UART parity error: the byte is dropped, the classifier is soft-reset");
        read_check(PARITY_ERR_CNT[11:0], 32'h0000_0000, "PARITY_ERR_CNT is 0 before the error");
        count0 = response_count;
        send_byte("{"); send_byte("R"); send_byte("0");
        bad_parity = 1;
        send_byte("1");                                         // wrong parity bit: RX_fsm drops this byte
        bad_parity = 0;
        send_byte("3"); send_byte("4"); send_byte("}");         // without the soft reset the parser would see {R034}
        repeat (5*MSG_CLKS) @(posedge uclk);
        check("message with a parity error is dropped: no response", response_count == count0);
        read_check(PARITY_ERR_CNT[11:0], 32'h0000_0001, "PARITY_ERR_CNT counts the dropped byte");
        read_check(PARSE_ERR_CNT[11:0],  n_bad,         "PARSE_ERR_CNT unchanged: not a parse error");
        read_check(RX_PKT_CNT[11:0],     n_cmd,         "RX_PKT_CNT does not count the dropped message");

        $display("--- 7. start image");
        err0 = errors;
        write_message(IMG_CTRL[11:0], 32'h0000_0001);
        wait_pixels(3);
        read_check(IMG_STATUS[11:0], 32'h0004_0100, "IMG_STATUS ready = 0 during the image");
        write_message(IMG_CTRL[11:0], 32'h0000_0001);           // start during an image: ignored
        wait_pixels(pixel_count + 3);
        check("start during an image is ignored, the stream continues in order", errors == err0);

        $display("--- 8. how fast the image goes out: time between pixel messages, no commands from the PC");
        wait_pixels(pixel_count + 2);
        dt_cnt = 0;  dt_sum = 0;
        measure = 1;
        wait_pixels(pixel_count + N_MEASURE);
        measure = 0;
        check($sformatf("%0d pixel messages measured", dt_cnt), dt_cnt == N_MEASURE);
        if (dt_cnt > 0) begin
            overhead   = dt_max - MSG_CLKS;
            period_hw  = MSG_LEN*FRAME_BITS*CLKS_PER_BIT + overhead;    // the gap is FSM clocks: the same at every baud rate
            pix_per_s  = CLK_FREQ_HZ / period_hw;
            lab9_per_s = 100_000_000 / (MSG_LEN*10*100 + overhead);     // Lab 9: 100 MHz, 1 Mbps, 10 bits per byte
            $display("        pixel message period over %0d messages: min %0d, max %0d, average %0d UART clocks",
                     dt_cnt, dt_min, dt_max, dt_sum / dt_cnt);
            $display("        UART time of one message: %0d clocks (16 bytes x %0d bits x %0d), the rest: %0d clocks",
                     MSG_CLKS, FRAME_BITS, CPB, overhead);
            $display("        on the board (%0d MHz, %0d clocks per bit = %0d bps): %0d clocks per pixel message",
                     PLL_MHZ, CLKS_PER_BIT, BAUD_RATE, period_hw);
            $display("          %0d pixels per second (UART limit: %0d)",
                     pix_per_s, CLK_FREQ_HZ / (MSG_LEN*FRAME_BITS*CLKS_PER_BIT));
            $display("          whole image (%0d pixels): %0d ms", N_PIXELS, (N_PIXELS*period_hw) / (CLK_FREQ_HZ/1000));
            $display("          Lab 9 (1 Mbps, no parity): %0d pixels per second, %0d ms per image -> %0d.%0d times faster",
                     lab9_per_s, (N_PIXELS/lab9_per_s)*1000 + ((N_PIXELS%lab9_per_s)*1000)/lab9_per_s,
                     pix_per_s/lab9_per_s, ((pix_per_s%lab9_per_s)*10)/lab9_per_s);
            check("the period is constant: the FIFO always has a pixel ready (the ROM side is not the limit)",
                  dt_min == dt_max);
            check($sformatf("the gap between two messages is %0d clocks, less than one UART byte (%0d)",
                  overhead, BYTE_CLKS), overhead >= 0 && overhead < BYTE_CLKS);
        end

        $display("--- 9. reads in the middle of the image");
        err0 = errors;
        read_reg(IMG_TX_MON[11:0]);
        $display("        IMG_TX_MON = 0x%08h (row %0d, col %0d), pixels received: %0d",
                 rd_val, rd_val[9:0], rd_val[19:10], pixel_count);
        check("IMG_TX_MON row / col follow the stream, no flags",
              rd_val[21:20] == 2'b00 &&
              int'(rd_val[9:0])*IMG_WIDTH + int'(rd_val[19:10]) >= pixel_count - 1 &&
              int'(rd_val[9:0])*IMG_WIDTH + int'(rd_val[19:10]) <= pixel_count + 1);
        level_ok = 1;
        repeat (8) begin
            read_reg(IMG_TX_MON[11:0]);
            read_reg(FIFO_STATUS[11:0]);
            if (rd_val[OVERFLOW_BIT] || rd_val[UNDERFLOW_BIT] || rd_val[FIFO_LVL_W-1:0] > FIFO_DEPTH) begin
                level_ok = 0;
                $display("        FIFO_STATUS = 0x%08h (level %0d)", rd_val, rd_val[FIFO_LVL_W-1:0]);
            end
            wait_pixels(pixel_count + 3);
        end
        check("FIFO_STATUS during the image: level <= FIFO_DEPTH, no overflow, no underflow", level_ok);
        check("16 reads answered between the pixel messages", errors == err0);

        $display("--- 10. CTS back pressure from the PC");
        wait_pixels(pixel_count + 2);
        uart_cts = 1;
        check_stream_stopped("no pixel message while CTS is high");
        count0 = response_count;
        read_message(FIFO_STATUS[11:0]);                        // a read while the PC cannot receive
        repeat (3*MSG_CLKS) @(posedge uclk);
        check("read during CTS: no response yet, RTS is high", response_count == count0 && uart_rts === 1'b1);
        uart_cts = 0;
        waited = 0;
        while (response_count == count0 && waited < 60*MSG_CLKS) begin
            @(posedge uclk);
            waited++;
        end
        check("response arrives after CTS drops", response_count != count0 && rsp_addr === FIFO_STATUS[11:0]);
        wait_pixels(pixel_count + 4);

        $display("--- 11. SYS_CTRL.enable = 0 pauses the image, = 1 resumes");
        err0 = errors;
        write_message(SYS_CTRL[11:0], 32'h0000_0000);
        check_stream_stopped("no pixel message while enable = 0");
        read_check(SYS_CTRL[11:0], 32'h0000_0000, "registers are still served");
        write_message(SYS_CTRL[11:0], 32'h0000_0002);
        wait_pixels(pixel_count + 6);
        check("stream resumed after enable = 1", errors == err0);

        wait_pixels(N_SHORT);
        check($sformatf("%0d pixels received in order, same as the ROM", pixel_count),
              pixel_count >= N_SHORT && n_pix_errors == 0);

        $display("--- 12. SW reset in the middle of the image");
        r0 = rst_low_cnt;  h0 = hw_low_cnt;  c0 = chw_low_cnt;  m0 = muxr_falls;  p0 = pllr_falls;
        ignore_rx = 1;                                          // the message in flight is cut by the reset
        write_message(SYS_CTRL[11:0], 32'h0000_0003);           // sw_rst = 1, enable stays 1
        repeat (3*MSG_CLKS) @(posedge uclk);
        msg_idx = 0;
        ignore_rx = 0;
        n_cmd = 0;  n_color = 0;  n_bad = 0;                    // the counters were reset too
        tx_base = pixel_count + response_count;
        count0 = pixel_count;
        repeat (5*MSG_CLKS) @(posedge uclk);
        check("stream stopped after sw_rst", pixel_count == count0);
        check($sformatf("sw_rst: rst_n was low for %0d clocks (2), hw_rst_n and clk_hw_rst_n stayed high", rst_low_cnt - r0),
              rst_low_cnt == r0 + 2 && hw_low_cnt == h0 && chw_low_cnt == c0);
        check("sw_rst: mux_rst_n and pll_rst_n were asserted once and released, mux_clk is back on pll_clk",
              muxr_falls == m0 + 1 && pllr_falls == p0 + 1 && dut.mux_rst_n === 1'b1 && dut.pll_rst_n === 1'b1 &&
              muxr_on_edge && pllr_on_edge && dut.u_clk_mux.sync2_o === 1'b1 && dut.pll_locked === 1'b1);
        read_check(IMG_STATUS[11:0], 32'h0014_0100, "IMG_STATUS ready again");
        read_check(SYS_CTRL[11:0],   32'h0000_0002, "SYS_CTRL: sw_rst cleared itself, enable kept");
        read_check(RX_PKT_CNT[11:0], n_cmd,         "RX_PKT_CNT restarted");
        read_check(TX_PKT_CNT[11:0], pixel_count + response_count - tx_base, "TX_PKT_CNT restarted");
        read_check(PARSE_ERR_CNT[11:0], 32'h0000_0000, "PARSE_ERR_CNT restarted");

        exp_pix = 0;                                            // a new image starts from pixel (0,0)
        count0 = pixel_count;
        err0 = errors;
        write_message(IMG_CTRL[11:0], 32'h0000_0001);

        if (!FULL_IMAGE) begin
            wait_pixels(count0 + 40);
            check("new image after sw_rst starts from pixel (0,0)", errors == err0);
        end
        else begin
            $display("--- 13. full image");
            while (pixel_count < count0 + N_PIXELS) begin
                wait_pixels(((pixel_count + 8192) < (count0 + N_PIXELS)) ? pixel_count + 8192 : count0 + N_PIXELS);
                $display("        [%0t] %0d pixels received", $time, pixel_count - count0);
            end
            repeat (3*MSG_CLKS) @(posedge uclk);
            check($sformatf("full image: %0d pixels, all in order, same as the ROM", pixel_count - count0),
                  pixel_count == count0 + N_PIXELS && errors == err0);
            read_check(IMG_STATUS[11:0], 32'h0014_0100, "IMG_STATUS ready after the image");
            write_message(IMG_CTRL[11:0], 32'h0000_0001);       // blocked: complete is still set
            repeat (5*MSG_CLKS) @(posedge uclk);
            check("start is blocked while complete is set", pixel_count == count0 + N_PIXELS);
            read_check(IMG_TX_MON[11:0], 32'h0013_FCFF, "IMG_TX_MON complete, row 255, col 255");
            read_check(IMG_TX_MON[11:0], 32'h0003_FCFF, "IMG_TX_MON complete cleared by the read");
            read_check(TX_PKT_CNT[11:0], pixel_count + response_count - tx_base, "TX_PKT_CNT = pixels + responses");
            exp_pix = 0;
            err0 = errors;
            write_message(IMG_CTRL[11:0], 32'h0000_0001);       // accepted now
            wait_pixels(count0 + N_PIXELS + 20);
            check("second image starts from pixel (0,0)", errors == err0);
        end

        check("clk and pll_clk were never enabled together in the whole test", overlap_cnt == 0);
        if (glitch_cnt != 0)
            $display("  WARNING  %0d short mux_clk pulse(s) in the whole test, the shortest: %0.3f ns high, %0.3f ns low",
                     glitch_cnt, min_high, min_low);
        $display("pixel messages: %0d, read responses: %0d", pixel_count, response_count);
        $display("\n=== %s (%0d checks, %0d errors, %0d warnings) ===", errors ? "TEST FAILED" : "TEST PASSED",checks, errors, warnings);
        $finish;
    end

endmodule

