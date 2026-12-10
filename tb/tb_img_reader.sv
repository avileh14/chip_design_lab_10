`timescale 1ns / 1ps

module tb_img_reader;
    import pkg_sys::*;
    import pkg_rgf::*;
    import c_fifo_pkg::*;

    //logic                rclk = 0;        // the main system clock 
    logic                  wclk = 0;        // the clock the img_reader, ROM and FIFO wr_ptr are timed to
    logic                  wrst_n = 1'b0;     // in reset from time 0, released by the reset task
    logic [ROM_ADDR_W-1:0] rom_addr;
    logic [PUSH_WIDTH-1:0] rom_red_data, rom_green_data, rom_blue_data; 
    logic                  img_start = 1'b0;
    logic                  enable = 1'b1;
    fifo_if fifo_bus();

    img_reader dut (
        .wclk             (wclk),
        .wrst_n           (wrst_n),
        .img_start        (img_start),
        .enable           (enable),
        // FIFO
        .fifo_bus         (fifo_bus),
        // ROM
        .rom_red_data     (rom_red_data),
        .rom_green_data   (rom_green_data),
        .rom_blue_data    (rom_blue_data),
        .rom_addr         (rom_addr)
    );

    always #5 wclk = ~wclk;     // 100 MHz

// ----------------------------------- ROM -----------------------------------------------
// ---------------------------------------------------------------------------------------
    typedef struct packed {
        logic [PUSH_WIDTH-1:0] r, g, b;
    } rom_word_t;

    // ROM model: each pixel holds its own number, {R,G,B} = 4*addr + i,
    // so the pixel the DUT pushes to the FIFO must equal a running pixel counter
    function automatic rom_word_t gen_rom_word(logic [ROM_ADDR_W-1:0] rom_addr);
        rom_word_t word;
        logic [3*BYTE-1:0] pixel_num;
        for (int i = 0; i < PUSH_BYTES_NUM; i++) begin
            pixel_num = (3*BYTE)'(rom_addr) * PUSH_BYTES_NUM + (3*BYTE)'(i);      // pixel number = 4*addr + i
            word.r[PUSH_WIDTH-1 - i*BYTE -: BYTE] = pixel_num[3*BYTE-1 -: BYTE];  // pixel_num[23:16]
            word.g[PUSH_WIDTH-1 - i*BYTE -: BYTE] = pixel_num[2*BYTE-1 -: BYTE];  // pixel_num[15:8]
            word.b[PUSH_WIDTH-1 - i*BYTE -: BYTE] = pixel_num[BYTE-1   -: BYTE];  // pixel_num[7:0]
        end
        return word;
    endfunction

    rom_word_t rom_word;                            // the word for the current address (blocking, used below)
    // sync read: the data comes one cycle after rom_addr, like the BRAM
    always @(posedge wclk) begin
        rom_word        = gen_rom_word(rom_addr);
        rom_red_data   <= rom_word.r;
        rom_green_data <= rom_word.g;
        rom_blue_data  <= rom_word.b;
    end

// ------------------------------------- FIFO --------------------------------------------
// ---------------------------------------------------------------------------------------

    tb_fifo_c fifo_model = new();         // defaults: depth = FIFO_DEPTH, almost_full_thr = FIFO_AF_THR_RST, almost_empty_thr = FIFO_AE_THR_RST

    // --- TB reader: takes pixels from the FIFO (rd_en) ---
    // The writer (img_reader) writes ~1 pixel per cycle, so the reader must be slower,
    // otherwise the FIFO never reaches AF and the flow control is not tested.
    // The real UART reader is thousands of cycles per pixel - too long for simulation,
    // so we keep only the ratio: one read every rd_period cycles.
    int   rd_period = 4;      // read one pixel every rd_period cycles (tests may change it, 1 = fastest)
    logic reader_on = 1'b1;   // 0 = the reader stops (lets the FIFO fill up to full)
    int   rd_cnt    = 0;      // counts cycles between reads
    logic tb_read   = 1'b0;   // 1 = the TB reader takes a pixel this cycle (rd_en)

    // driven on negedge: the bridge updates the model on posedge, so here it is already stable
    always @(negedge wclk) begin
        tb_read <= 1'b0;                          // default: no read
        if (!wrst_n || !reader_on) begin
            rd_cnt <= 0;                          // reader stopped: start counting again when it resumes
        end else if (rd_cnt < rd_period-1) begin
            rd_cnt <= rd_cnt + 1;                 // not our turn yet
        end else if (!fifo_model.get_empty()) begin
            tb_read <= 1'b1;                      // our turn and there is a pixel: take it
            rd_cnt  <= 0;                         // start counting to the next read
        end                                       // our turn but FIFO empty: wait here until a pixel arrives
    end

    // --- bridge: updates the model and drives the FIFO flags the DUT sees ---
    always @(posedge wclk) begin
        if (fifo_bus.wr_en) fifo_model.write();          // the DUT wrote a pixel: update the model
        if (tb_read)        fifo_model.read();           // the TB reader took a pixel

        fifo_bus.full         <= fifo_model.get_full();          // model -> the signals the DUT sees
        fifo_bus.empty        <= fifo_model.get_empty();
        fifo_bus.almost_full  <= fifo_model.get_almost_full();
        fifo_bus.almost_empty <= fifo_model.get_almost_empty();
        fifo_bus.overflow     <= fifo_model.get_overflow();
        fifo_bus.underflow    <= fifo_model.get_underflow();
        
    end


// ------------------------------------- SCOREBOARD --------------------------------------
// ---------------------------------------------------------------------------------------
// Each pixel holds its own number (see the ROM model), so the pixels the DUT writes
// to the FIFO must be 0, 1, 2, ... in order. No queue needed - just a counter.

    logic [FIFO_WIDTH-1:0] exp_pixel = '0;   // the pixel we expect the DUT to write next
    int                    err_cnt   = 0;    // all errors of the run, for the summary at the end

    // report an error and count it
    function automatic void fail(string msg);
        $error("[%0t] %s", $time, msg);
        err_cnt++;
    endfunction

    always @(posedge wclk) begin
        if (fifo_bus.wr_en) begin
            // 1. data check: the pixel arrived in the right order (!== also catches X)
            if (fifo_bus.wr_data !== exp_pixel)
                fail($sformatf("SCOREBOARD: wrong pixel, expected %0d got %0d", exp_pixel, fifo_bus.wr_data));

            // 2. flow check: img_reader must never write while the FIFO is full (a pixel would be lost)
            if (fifo_bus.full)
                fail($sformatf("SCOREBOARD: wr_en while FIFO is full (pixel %0d lost)", exp_pixel));

            exp_pixel <= exp_pixel + 1'b1;
        end

        // a new image starts from pixel 0. Written last so it wins over the increment
        // (a pixel written in the same cycle still belongs to the old image and was checked above)
        if (!wrst_n || img_start)
            exp_pixel <= '0;
    end

// ------------------------------------- TEST HELPERS ------------------------------------
// ---------------------------------------------------------------------------------------

    localparam int N_PIXELS    = IMG_HEIGHT*IMG_WIDTH;   // 65536 pixels in the image (ROM_DEPTH words * 4)
    localparam int TIMEOUT_CYC = N_PIXELS*20;            // safety limit, far above the expected ~N_PIXELS*rd_period
    localparam int MID_IMAGE   = 1000;                   // the pixel where the "mid-image" tests act

    // what happened to the FIFO during the current test
    int   max_level = 0;      // the highest FIFO level seen (FIFO_DEPTH = the FIFO got full)
    int   cyc_now   = 0;      // free-running cycle counter (to measure time)

    always @(posedge wclk) begin
        cyc_now++;
        if (fifo_model.get_level() > max_level) max_level = fifo_model.get_level();
    end

    // reset the DUT and the FIFO model together (the real FIFO is reset by the same wrst_n)
    task automatic reset();
        wrst_n = 1'b0;
        fifo_model.reset();
        repeat (3) @(negedge wclk);
        wrst_n = 1'b1;
    endtask

    // start the image: a one-cycle pulse, like the sequencer sends
    task automatic start_image();
        @(negedge wclk) img_start = 1'b1;
        @(negedge wclk) img_start = 1'b0;
    endtask

    // wait until the scoreboard counted n pixels, or give up after the timeout
    task automatic wait_pixels(int n);
        int cyc = 0;
        while (exp_pixel < n && cyc < TIMEOUT_CYC) begin
            @(posedge wclk);
            cyc++;
        end
        if (exp_pixel < n)
            fail($sformatf("TIMEOUT: only %0d of %0d pixels were written", exp_pixel, n));
    endtask

    // let the image finish, check that nothing is written after it, and let the reader empty the FIFO
    task automatic finish_image(string name);
        wait_pixels(N_PIXELS);
        repeat (100) @(posedge wclk);
        if (exp_pixel != N_PIXELS)
            fail($sformatf("%s: extra writes after the image ended: %0d pixels instead of %0d", name, exp_pixel, N_PIXELS));
        while (!fifo_model.get_empty()) @(posedge wclk);   // next test starts with an empty FIFO
        $display("[%0t] %s: done, %0d pixels, max FIFO level %0d", $time, name, exp_pixel, max_level);
    endtask

    // every test starts from the same defaults
    task automatic new_test(string name);
        @(negedge wclk);
        rd_period = 4;
        reader_on = 1'b1;
        enable    = 1'b1;
        max_level = 0;
        $display("[%0t] ===== %s =====", $time, name);
    endtask

// ------------------------------------- TESTS -------------------------------------------
// ---------------------------------------------------------------------------------------

    // 1. a full image with the default reader: pause must work (AF reached, full never reached)
    task automatic test_full_image();
        new_test("test_full_image");
        start_image();
        finish_image("test_full_image");
        if (max_level < int'(FIFO_AF_THR_RST))
            fail("test_full_image: the FIFO never reached AF, pause was not tested");
        if (max_level >= FIFO_DEPTH)
            fail("test_full_image: the FIFO got full - pause did not stop the writer in time");
    endtask

    // 2. fast reader: img_reader at max throughput, ~1 pixel per cycle, pause never needed
    task automatic test_fast_reader();
        int t0;
        new_test("test_fast_reader");
        rd_period = 1;
        t0 = cyc_now;
        start_image();
        wait_pixels(N_PIXELS);
        $display("[%0t] test_fast_reader: %0d pixels in %0d cycles", $time, N_PIXELS, cyc_now - t0);
        if (cyc_now - t0 > N_PIXELS + 20)
            fail($sformatf("test_fast_reader: too slow, %0d cycles for %0d pixels", cyc_now - t0, N_PIXELS));
        finish_image("test_fast_reader");
        if (max_level >= int'(FIFO_AF_THR_RST))
            fail("test_fast_reader: the FIFO reached AF although the reader is as fast as the writer");
    endtask

    // 3. the FIFO gets full: AF is raised to the FIFO depth, so pause comes only together with full,
    //    and the reader stops for a while. img_reader must wait on full and lose nothing.
    //    (AF = depth-1 is not enough: if the buffer happens to be empty when pause rises, the
    //    overshoot is 0 and the FIFO stops at 15)
    task automatic test_fifo_full();
        new_test("test_fifo_full");
        fifo_model = new(FIFO_DEPTH, FIFO_DEPTH, int'(FIFO_AE_THR_RST));
        start_image();
        wait_pixels(MID_IMAGE);
        @(negedge wclk) reader_on = 1'b0;                // reader stops: the FIFO fills up
        repeat (200) @(negedge wclk);
        if (max_level < FIFO_DEPTH)
            fail("test_fifo_full: the FIFO never got full");
        @(negedge wclk) reader_on = 1'b1;
        finish_image("test_fifo_full");                  // the scoreboard checks no pixel was lost
        fifo_model = new();                              // back to the default thresholds (the FIFO is empty now)
    endtask

    // 4. enable = 0 mid-image: writing stops (at most the word already in the buffer is sent),
    //    and when enable returns it continues from the same pixel
    task automatic test_enable_off();
        int px_off, px_after;
        new_test("test_enable_off");
        start_image();
        wait_pixels(MID_IMAGE);
        @(negedge wclk) enable = 1'b0;
        px_off = exp_pixel;
        repeat (20) @(negedge wclk);
        px_after = exp_pixel;
        if (px_after - px_off > PUSH_BYTES_NUM)
            fail($sformatf("test_enable_off: %0d pixels written after enable=0 (max %0d)", px_after - px_off, PUSH_BYTES_NUM));
        repeat (100) @(negedge wclk);
        if (exp_pixel != px_after)
            fail("test_enable_off: pixels written while enable=0");
        enable = 1'b1;
        finish_image("test_enable_off");                 // the scoreboard checks no pixel was skipped
    endtask

    // 5. img_start mid-image: the image restarts from pixel 0
    task automatic test_restart();
        new_test("test_restart");
        start_image();
        wait_pixels(MID_IMAGE);
        start_image();                                   // the scoreboard now expects pixel 0 again
        finish_image("test_restart");
    endtask

    // 6. reset mid-image: nothing is written until a new img_start, then the image starts from pixel 0
    task automatic test_reset_mid_image();
        new_test("test_reset_mid_image");
        start_image();
        wait_pixels(MID_IMAGE);
        reset();
        repeat (50) @(posedge wclk);
        if (exp_pixel != 0)
            fail("test_reset_mid_image: pixels written after reset without img_start");
        start_image();
        finish_image("test_reset_mid_image");
    endtask

// ------------------------------------- MAIN --------------------------------------------
// ---------------------------------------------------------------------------------------

    initial begin
        reset();

        test_full_image();
        test_fast_reader();
        test_fifo_full();
        test_enable_off();
        test_restart();
        test_reset_mid_image();

        if (err_cnt == 0) $display("[%0t] ALL TESTS PASSED", $time);
        else              $display("[%0t] TESTS FAILED: %0d errors", $time, err_cnt);
        $finish;
    end

endmodule
