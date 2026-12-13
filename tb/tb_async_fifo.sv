`timescale 1ns / 1ps

// tb_async_fifo - self-checking testbench for async_fifo (Lab 10)
//
// Two independent clocks: in Lab 10 each sides runs on a different domain 
// The FIFO is built for two clocks (Gray pointers + 2-FF synchronizers).
// Reference model: a queue of pixels. Two passive monitors update it:
//   - write monitor (posedge wclk): an accepted write (wr_en && !full) pushes wr_data to the queue
//   - read monitor  (posedge rclk): an accepted read  (rd_en && !empty) compares rd_data with the
//     head of the queue (the FIFO is show-ahead) and pops it
// So every pixel is checked in every test, also in the random traffic.
//
// Flags: each side sees the other pointer only through 2 FFs, so after a write the read side
// (empty, rd_level) updates 2-3 rclk later, and after a read the write side (full, AF, AE,
// wr_level) updates 2-3 wclk later. check_flags() first waits (settle) until both sides agree.
//
// Tests:
//   1  reset (after power-up and in the middle)       5  almost_empty (threshold 2 and 5)
//   2  fill to full, write while full (overflow)      6  pointer wrap (16 -> 0, several times)
//   3  read while empty (underflow)                   7  random traffic, writer faster
//   4  almost_full (threshold 8 and 12)                8  random traffic, reader faster
//                                                     9  random traffic, the same clock (as in Lab 9)

module tb_async_fifo;
    import pkg_sys::*;
    import pkg_rgf::*;

// ------------------------------------- clocks and resets -------------------------------
// ---------------------------------------------------------------------------------------
    real  wclk_half = 5.0;      // wclk 100 MHz (tests 8 / 9 change it)
    real  rclk_half = 3.90625;     // rclk ~128 MHz - not a multiple of wclk, so the edges move 
    logic wclk = 0, rclk = 0;
    logic wrst_n = 0, rrst_n = 0;

    always #(wclk_half) wclk = ~wclk;
    always #(rclk_half) rclk = ~rclk;

    fifo_if fifo_bus ();        // write side and read side of the FIFO

    async_fifo dut (
        .wclk   (wclk),
        .wrst_n (wrst_n),
        .rclk   (rclk),
        .rrst_n (rrst_n),
        .wr_bus (fifo_bus),     // wr_en, wr_data, thresholds -> full, AF, AE, wr_level, overflow
        .rd_bus (fifo_bus)      // rd_en -> rd_data, empty, rd_level, underflow
    );

// ------------------------------------- errors ------------------------------------------
// ---------------------------------------------------------------------------------------
    int errors = 0;

    // one check: print FAIL and count it if the condition is false
    function automatic void check(string name, logic ok);
        if (ok !== 1'b1) begin
            $error("[%0t] FAIL  %s", $time, name);
            errors++;
        end
    endfunction

    // stop the simulation if it hangs
    initial begin
        #20ms;
        $error("tb_async_fifo: TIMEOUT");
        $finish;
    end

// ------------------------------------- reference model + monitors ----------------------
// ---------------------------------------------------------------------------------------
    logic [FIFO_WIDTH-1:0] model_q [$];     // the pixels that should be in the FIFO, oldest first
    int wr_cnt = 0, rd_cnt = 0;             // accepted writes / reads
    int overflow_cnt = 0, underflow_cnt = 0;

    // write monitor: what the FIFO accepted at this wclk edge
    always @(posedge wclk) begin
        if (wrst_n) begin
            if (fifo_bus.wr_en && !fifo_bus.full) begin
                model_q.push_back(fifo_bus.wr_data);
                wr_cnt++;
            end
            if (fifo_bus.overflow) overflow_cnt++;
        end
    end

    // read monitor: what the FIFO gave at this rclk edge (show-ahead: rd_data is the head before the read)
    always @(posedge rclk) begin
        if (rrst_n) begin
            if (fifo_bus.rd_en && !fifo_bus.empty) begin
                if (model_q.size() == 0)
                    check("read accepted but the model is empty (a pixel came from nowhere)", 1'b0);
                else
                    check($sformatf("read #%0d: got %h expected %h", rd_cnt, fifo_bus.rd_data, model_q[0]),
                          fifo_bus.rd_data === model_q[0]);
                void'(model_q.pop_front());
                rd_cnt++;
            end
            if (fifo_bus.underflow) underflow_cnt++;
        end
    end

// ------------------------------------- driver tasks ------------------------------------
// ---------------------------------------------------------------------------------------
// the TB drives every input on the negedge of its own clock, so the FIFO samples it stable on the posedge

    logic [FIFO_WIDTH-1:0] next_px = '0;    // running pixel value: every written pixel is different

    // idle inputs, thresholds as after reset of fifo_rgf
    task automatic init_inputs();
        fifo_bus.wr_en                  = 1'b0;
        fifo_bus.wr_data                = '0;
        fifo_bus.rd_en                  = 1'b0;
        fifo_bus.almost_full_threshold  = FIFO_AF_THR_RST;     // 8
        fifo_bus.almost_empty_threshold = FIFO_AE_THR_RST;     // 2
    endtask

    // write n pixels back to back (wr_en high n wclk cycles). The model gets only the accepted ones
    task automatic push_n(int n);
        repeat (n) begin
            @(negedge wclk);
            fifo_bus.wr_en   = 1'b1;
            fifo_bus.wr_data = next_px;
            next_px++;
        end
        @(negedge wclk) fifo_bus.wr_en = 1'b0;
    endtask

    // read n pixels back to back (rd_en high n rclk cycles). The read monitor checks the data
    task automatic pop_n(int n);
        repeat (n) begin
            @(negedge rclk) fifo_bus.rd_en = 1'b1;
        end
        @(negedge rclk) fifo_bus.rd_en = 1'b0;
    endtask

    // wait until both sides see the other pointer (synchronizers: 2 FFs + margin, on both clocks)
    task automatic settle();
        repeat (FIFO_SYNC_STAGES+2) @(posedge wclk);
        repeat (FIFO_SYNC_STAGES+2) @(posedge rclk);
        repeat (FIFO_SYNC_STAGES+2) @(posedge wclk);
        @(negedge wclk);
    endtask

    // compare all the flags with the model (after settle: no traffic, both sides agree)
    task automatic check_flags(string where);
        int n;
        settle();
        n = model_q.size();
        check($sformatf("%s: wr_level %0d expected %0d", where, fifo_bus.wr_level, n), fifo_bus.wr_level == n);
        check($sformatf("%s: rd_level %0d expected %0d", where, fifo_bus.rd_level, n), fifo_bus.rd_level == n);
        check($sformatf("%s: full %b expected %b", where, fifo_bus.full, n == FIFO_DEPTH), fifo_bus.full === (n == FIFO_DEPTH));
        check($sformatf("%s: empty %b expected %b", where, fifo_bus.empty, n == 0), fifo_bus.empty === (n == 0));
        check($sformatf("%s: almost_full %b expected %b (threshold %0d)", where, fifo_bus.almost_full,
                        n >= fifo_bus.almost_full_threshold, fifo_bus.almost_full_threshold),
              fifo_bus.almost_full === (n >= fifo_bus.almost_full_threshold));
        check($sformatf("%s: almost_empty %b expected %b (threshold %0d)", where, fifo_bus.almost_empty,
                        n <= fifo_bus.almost_empty_threshold, fifo_bus.almost_empty_threshold),
              fifo_bus.almost_empty === (n <= fifo_bus.almost_empty_threshold));
    endtask

    // reset both sides together: the FIFO is empty after reset, so is the model.
    // reset is asserted asynchronously and released on the negedge of each clock
    task automatic do_reset();
        wrst_n = 1'b0;
        rrst_n = 1'b0;
        init_inputs();
        model_q.delete();
        repeat (3) @(negedge wclk);
        repeat (3) @(negedge rclk);
        @(negedge wclk) wrst_n = 1'b1;
        @(negedge rclk) rrst_n = 1'b1;
    endtask

    // random traffic: the writer acts like img_reader (writes only when !full), the reader like the
    // sequencer (reads only when !empty). Each side on its own clock, with its own random rate.
    // Stops after n_px pixels were written, then the reader empties the FIFO.
    task automatic random_traffic(string name, int n_px, int wr_pct, int rd_pct);
        int wr0, rd0;
        wr0 = wr_cnt;
        rd0 = rd_cnt;
        fork
            begin : writer
                // the count is checked after the clock edge, so no extra pixel is written after the last one
                forever begin
                    @(negedge wclk);
                    if (wr_cnt - wr0 >= n_px) break;
                    fifo_bus.wr_en   = !fifo_bus.full && ($urandom_range(99) < wr_pct);
                    fifo_bus.wr_data = $urandom;
                end
                fifo_bus.wr_en = 1'b0;
            end
            begin : reader
                forever begin
                    @(negedge rclk);
                    if (rd_cnt - rd0 >= n_px) break;
                    fifo_bus.rd_en = !fifo_bus.empty && ($urandom_range(99) < rd_pct);
                end
                fifo_bus.rd_en = 1'b0;
            end
        join
        check($sformatf("%s: wrote %0d read %0d pixels", name, wr_cnt - wr0, rd_cnt - rd0),
              (wr_cnt - wr0) == n_px && (rd_cnt - rd0) == n_px);
        check_flags($sformatf("%s: empty at the end", name));
        $display("[%0t] %s: %0d pixels, wclk %0.1f ns / rclk %0.1f ns", $time, name, n_px, 2*wclk_half, 2*rclk_half);
    endtask

// ------------------------------------- tests -------------------------------------------
// ---------------------------------------------------------------------------------------

    initial begin
        init_inputs();
        do_reset();

// test 1: state after reset, and reset in the middle of work
        $display("[%0t] Test 1: reset", $time);
        check_flags("after reset");
        check("after reset: overflow is 0",  fifo_bus.overflow  === 1'b0);
        check("after reset: underflow is 0", fifo_bus.underflow === 1'b0);
        push_n(5);
        check_flags("5 pixels before the reset in the middle");
        do_reset();
        check_flags("after the reset in the middle");

// test 2: fill to full, then write while full - overflow, the pixel is dropped, nothing changes
        $display("[%0t] Test 2: fill to full, write while full", $time);
        do_reset();
        push_n(FIFO_DEPTH);
        check_flags("16 pixels: full");
        begin
            int ov0;                                            // declared, then assigned: an initializer here
            ov0 = overflow_cnt;                                 // would run once at time 0 (static variable)
            push_n(1);                                          // FIFO full: this pixel must be dropped
            check($sformatf("overflow pulses %0d expected 1", overflow_cnt - ov0), overflow_cnt - ov0 == 1);
        end
        check_flags("after the dropped pixel: still 16");
        pop_n(FIFO_DEPTH);                                      // the 16 pixels in order, not the dropped one
        check_flags("empty again");

// test 3: read while empty - underflow, nothing is read, the read pointer does not move
        $display("[%0t] Test 3: read while empty", $time);
        do_reset();
        begin
            int uf0;
            uf0 = underflow_cnt;
            pop_n(1);                                           // FIFO empty: underflow
            check($sformatf("underflow pulses %0d expected 1", underflow_cnt - uf0), underflow_cnt - uf0 == 1);
        end
        check_flags("after the underflow: still empty");
        push_n(3);
        settle();                                               // the read side sees the 3 pixels only 2-3 rclk later -
                                                                // a read before that is another underflow
        pop_n(3);                                               // the 3 pixels in order: the pointer did not move
        check_flags("empty again");

// test 4: almost_full - on when level >= threshold (reset value 8), and it follows a new threshold
        $display("[%0t] Test 4: almost_full", $time);
        do_reset();
        push_n(7);      check_flags("level 7, AF threshold 8");
        push_n(1);      check_flags("level 8, AF threshold 8");     // exactly on the threshold
        push_n(1);      check_flags("level 9, AF threshold 8");
        pop_n(2);       check_flags("level 7 again");
        @(negedge wclk) fifo_bus.almost_full_threshold = 12;        // a new threshold (from fifo_rgf)
        push_n(5);      check_flags("level 12, AF threshold 12");
        pop_n(1);       check_flags("level 11, AF threshold 12");
        pop_n(11);
        fifo_bus.almost_full_threshold = FIFO_AF_THR_RST;
        check_flags("empty again");

// test 5: almost_empty - on when level <= threshold (reset value 2), and it follows a new threshold
        $display("[%0t] Test 5: almost_empty", $time);
        do_reset();
        push_n(4);      check_flags("level 4, AE threshold 2");
        pop_n(1);       check_flags("level 3, AE threshold 2");
        pop_n(1);       check_flags("level 2, AE threshold 2");     // exactly on the threshold
        pop_n(1);       check_flags("level 1, AE threshold 2");
        @(negedge wclk) fifo_bus.almost_empty_threshold = 5;        // a new threshold
        push_n(5);      check_flags("level 6, AE threshold 5");
        pop_n(1);       check_flags("level 5, AE threshold 5");
        pop_n(5);
        fifo_bus.almost_empty_threshold = FIFO_AE_THR_RST;
        check_flags("empty again");

// test 6: pointer wrap - the pointers count 0..31 (wrap bit + 4 address bits), the address wraps 15 -> 0
        $display("[%0t] Test 6: pointer wrap", $time);
        do_reset();
        push_n(12);  settle();  pop_n(12);                          // pointers at 12
        push_n(10);                                                 // write pointer 22: address 6, wrap bit 1
        check_flags("level 10 across the wrap");
        check($sformatf("write pointer wrapped: wr_ptr_bin %0d (wrap bit %b)", dut.wr_ptr_bin, dut.wr_ptr_bin[FIFO_ADDR]),
              dut.wr_ptr_bin[FIFO_ADDR] == 1'b1);
        settle();
        pop_n(10);
        repeat (3) begin                                            // full / empty around the whole ring, 3 more times
            push_n(FIFO_DEPTH);  settle();  pop_n(FIFO_DEPTH);
        end
        check_flags("empty after the wraps");

// test 7: random traffic, writer faster (wclk 100 MHz, rclk ~27 MHz): the FIFO fills, full stops the writer
        $display("[%0t] Test 7: random traffic, writer faster", $time);
        wclk_half = 5.0;
        rclk_half = 18.5;
        do_reset();
        random_traffic("test 7", 2000, 80, 90);

// test 8: random traffic, reader faster: the FIFO stays almost empty, empty stops the reader
        $display("[%0t] Test 8: random traffic, reader faster", $time);
        wclk_half = 18.5;
        rclk_half = 5.0;
        do_reset();
        random_traffic("test 8", 2000, 90, 80);

// test 9: random traffic, the same clock on both sides - as the FIFO is used in Lab 9
        $display("[%0t] Test 9: random traffic, the same clock", $time);
        wclk_half = 5.0;
        rclk_half = 5.0;
        do_reset();
        random_traffic("test 9", 2000, 70, 70);

// test 10: random traffic at the Lab 10 clocks: wclk = clk 100 MHz, rclk = mux_clk 128 MHz (PLL locked)
        $display("[%0t] Test 10: random traffic, Lab 10 clocks", $time);
        wclk_half = 5.0;
        rclk_half = 3.90625;
        do_reset();
        random_traffic("test 10", 2000, 90, 70);   // 90 M/s in, ~90 M/s out: the level moves up and down

// the only overflow / underflow pulses are the ones of tests 2 and 3 (the random writer / reader respect full / empty)
        check($sformatf("overflow pulses in the whole run: %0d expected 1", overflow_cnt), overflow_cnt == 1);
        check($sformatf("underflow pulses in the whole run: %0d expected 1", underflow_cnt), underflow_cnt == 1);

        $display("\n[%0t] === %s (%0d errors), %0d pixels written, %0d read ===",
                 $time, errors ? "TEST FAILED" : "ALL TESTS PASSED", errors, wr_cnt, rd_cnt);
        $finish;
    end

endmodule
