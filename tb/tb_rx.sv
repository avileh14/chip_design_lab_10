`timescale 1ns / 1ps

module tb_rx;

    localparam CPB   = 16;           // clocks per bit in simulation 
    localparam T_CLK = 10;           // clock period in ns
    localparam T_BIT = CPB * T_CLK;    // one bit = 160 ns

    logic clk = 0, rst_n = 0;
    logic [7:0] rx_byte;
    logic rx = 1, seq_busy = 0, rx_ready, byte_err;
    
    int errors = 0;                    //number of errors in the test
    int n_err = 0;                 // number of byte errors Pulses 
    int n_ready = 0;                 // number of rx_ready pulses

    RX_fsm #(.CLKS_PER_BIT(CPB)) dut (.clk(clk), .rst_n(rst_n),
                                       .rx(rx), .seq_busy(seq_busy),
                                       .rx_byte(rx_byte), .rx_ready(rx_ready),
                                       .byte_err(byte_err));

    always #(T_CLK/2) clk = ~clk;

    always @(posedge clk)           // count the rx_ready pulses
        if (rx_ready) n_ready++;

       
    always @(posedge clk) // count the byte_err pulses
        if (byte_err) n_err++;

    // drive one 8E1 frame on the rx line: start, 8 data (LSB first), parity, stop
    // good_stop = 0 sends a 0 stop bit (framing error); bit_ns = bit time (T_BIT, or slower / faster for drift)
    // bit_ns must be even: the edges stay on odd ns, never on a posedge (multiples of 10 ns), so no race
    task automatic send_byte(input logic [7:0] b, input logic good_parity,
                             input logic good_stop = 1'b1, input int bit_ns = T_BIT);
        @(negedge clk);
        rx = 0;                         // start bit
        #(bit_ns);
        for (int i = 0; i < 8; i++) begin // data, LSB first
            rx = b[i];
            #(bit_ns);
        end
        rx = good_parity ? ^b : ~^b;     // parity bit (good or wrong)
        #(bit_ns);
        rx = good_stop;                 // stop bit (1, or 0 = framing error)
        #(bit_ns);
        rx = 1;                         // line idle
    endtask

    task automatic send_and_check(input logic [7:0] b, input logic good_parity,
                                  input int bit_ns = T_BIT);
        int ready_before, err_before;      // counters before this frame
        ready_before = n_ready;
        err_before   = n_err;
        send_byte(b, good_parity, 1'b1, bit_ns);
        idle(CPB/2);                       // margin: with a fast PC the frame ends before the DUT samples the stop bit
        if (good_parity) begin
            // expect: rx_ready once, rx_byte == b, no byte_err
            if (n_ready == ready_before + 1 && rx_byte == b && n_err == err_before)
                $display("Byte %h PASSED", b);
            else begin
                $display("Byte %h FAILED: rx_ready=%0d, rx_byte=%h, byte_err=%0d", b, n_ready - ready_before, rx_byte, n_err - err_before);
                errors++;
            end
        end
        else begin
            // expect: no rx_ready, one byte_err
            if (n_ready == ready_before && n_err == err_before + 1)
                $display("Byte %h dropped (wrong parity) PASSED", b);
            else begin
                $display("Byte %h with wrong parity FAILED: rx_ready=%0d, rx_byte=%h, byte_err=%0d", b, n_ready - ready_before, rx_byte, n_err - err_before);
                errors++;
            end
        end
    endtask

    // wait n clocks
    task automatic idle(input int n);
        repeat (n) @(negedge clk);
    endtask

    initial begin
        int ready_before, err_before;
        logic [7:0] b;
        logic       good;

        #20 rst_n = 1;

        // test 1: good bytes - each one is received once, no byte_err
        $display("--- test 1: good bytes");
        send_and_check(8'hA5, 1);
        send_and_check(8'h00, 1);
        send_and_check(8'hFF, 1);
        send_and_check(8'h80, 1);              // MSB only -> parity bit = 1
        send_and_check(8'h01, 1);              // LSB only -> parity bit = 1

        // test 2: wrong parity - the frame is dropped (no rx_ready), one byte_err
        //         and the next good byte is received normally
        $display("--- test 2: wrong parity");
        send_and_check(8'hA5, 0);
        send_and_check(8'h3C, 1);
        send_and_check(8'h00, 0);              // parity 0 -> sent as 1
        send_and_check(8'hFF, 0);
        send_and_check(8'h5A, 1);

        // test 3: stop bit = 0 (framing error) - the frame is dropped,
        //         no rx_ready and no byte_err (byte_err is for the parity only)
        $display("--- test 3: framing error (stop bit = 0)");
        ready_before = n_ready;
        err_before   = n_err;
        send_byte(8'h77, 1, 1'b0);
        idle(2*CPB);                          // line back to idle before the next frame
        if (n_ready == ready_before && n_err == err_before)
            $display("Byte 77 with stop = 0 dropped PASSED");
        else begin
            $display("Byte 77 with stop = 0 FAILED: rx_ready=%0d, byte_err=%0d",
                     n_ready - ready_before, n_err - err_before);
            errors++;
        end
        send_and_check(8'h3C, 1);              // the next good byte is received

        // test 4: glitch on the line (0 for 4 clocks, shorter than half a bit)
        //         the start-bit check (samples 6-8) sees 1 -> back to IDLE, nothing received
        $display("--- test 4: start-bit glitch");
        ready_before = n_ready;
        err_before   = n_err;
        @(negedge clk);
        rx = 0;
        idle(4);
        rx = 1;
        idle(2*CPB);
        if (n_ready == ready_before && n_err == err_before)
            $display("Glitch ignored PASSED");
        else begin
            $display("Glitch FAILED: rx_ready=%0d, byte_err=%0d",
                     n_ready - ready_before, n_err - err_before);
            errors++;
        end
        send_and_check(8'hC3, 1);              // a real frame after the glitch

        // test 5: seq_busy - the byte waits in STORE_DATA, rx_ready only after seq_busy drops
        $display("--- test 5: seq_busy back pressure");
        ready_before = n_ready;
        seq_busy = 1;
        send_byte(8'h96, 1);
        idle(5*CPB);                          // sequencer still busy
        if (n_ready != ready_before) begin
            $display("seq_busy FAILED: rx_ready while seq_busy = 1");
            errors++;
        end
        seq_busy = 0;
        idle(4);
        if (n_ready == ready_before + 1 && rx_byte == 8'h96)
            $display("Byte 96 held while busy, released after seq_busy PASSED");
        else begin
            $display("seq_busy FAILED: rx_ready=%0d, rx_byte=%h (expected 1, 96)",
                     n_ready - ready_before, rx_byte);
            errors++;
        end
        idle(2*CPB);
        if (n_ready != ready_before + 1) begin   // exactly one pulse
            $display("seq_busy FAILED: %0d rx_ready pulses", n_ready - ready_before);
            errors++;
        end

        // test 6: baud drift - the PC clock is +/-2.5% off (bit = 156 / 164 ns instead of 160)
        $display("--- test 6: baud drift +/-2.5%%");
        send_and_check(8'h55, 1, T_BIT - 4);   // PC 2.5% faster
        send_and_check(8'hAA, 1, T_BIT - 4);
        send_and_check(8'h55, 1, T_BIT + 4);   // PC 2.5% slower
        send_and_check(8'hAA, 1, T_BIT + 4);

        // test 7: random bytes back to back, ~10% with a wrong parity
        $display("--- test 7: 200 random bytes");
        for (int k = 0; k < 200; k++) begin
            b    = 8'($urandom_range(0, 255));
            good = ($urandom_range(0, 9) != 0);
            send_and_check(b, good);
        end

        if (errors == 0) $display("tb_rx PASSED");
        else             $display("tb_rx FAILED, %0d errors", errors);
        $finish;
    end

endmodule