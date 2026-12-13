`timescale 1ns/1ps

//tb_parser - self-checking testbench for parser.sv + classifier.sv
//drives rx_byte + 1-cycle rx_ready like RX_fsm does, and checks the classifier outputs:
//  {W A2 A1 A0 , V 00 DH1 DH0 , V 00 DL1 DL0} -> req_wen pulse, req_addr, req_wdata, req_opcode = OP_WRITE
//  {R A2 A1 A0}                               -> req_ren pulse, req_addr, req_opcode = OP_READ
//  {Rddd,Gddd,Bddd}                           -> RGB_wr_en pulse, {row_index,col_index,pixel_value} = {R,G,B}
//  a message that is broken in the middle     -> no output, one parse_err_evt pulse
//  rx_pkt / color_msg / cfg_msg pulses for cnt_rgf
//A2 A1 A0 = address as 3 ASCII hex characters, the data bytes are binary, the byte after each V is not used.

module tb_parser;
    import pkg_sys::*;
    import pkg_rgf::*;
    import pkg_msg::*;

    localparam int CLK_PERIOD = 10;             //100 MHz
    localparam int BYTE_GAP = 20;               //clocks between bytes (real UART at 1 Mbps: ~1,000)

    logic clk = 0, rst_n = 0;
    logic rx_ready = 0;
    logic [BYTE-1:0] rx_byte = '0;

//DUT: parser (combinational) + classifier (sampled)
    parse_ctx_t cur, nxt;                       //classifier <-> parser
    opcode_t opcode;
    logic msg_valid, parse_err;

    opcode_t req_opcode;                        //classifier outputs
    logic [ADDR_W-1:0] req_addr;
    logic [DATA_W-1:0] req_wdata;
    logic req_wen, req_ren;
    logic [BYTE-1:0] row_index, col_index, pixel_value;
    logic RGB_wr_en;
    logic rx_pkt, color_msg, cfg_msg;
    logic parse_err_evt;

    parser u_parser (
        .rx_byte (rx_byte),
        .cur (cur),
        .nxt (nxt),
        .opcode (opcode),
        .msg_valid (msg_valid),
        .parse_err(parse_err)
    );

    classifier u_classifier (
        .clk (clk),
        .rst_n (rst_n),
        .rx_ready (rx_ready),
        .nxt (nxt),
        .opcode (opcode),
        .msg_valid (msg_valid),
        .parse_err (parse_err),
        .phy_err (1'b0),
        .cur (cur),
        .req_opcode (req_opcode),
        .req_addr (req_addr),
        .req_wdata (req_wdata),
        .req_wen (req_wen),
        .req_ren (req_ren),
        .row_index (row_index),
        .col_index (col_index),
        .pixel_value (pixel_value),
        .RGB_wr_en (RGB_wr_en),
        .rx_pkt (rx_pkt),
        .color_msg (color_msg),
        .cfg_msg (cfg_msg),
        .parse_err_evt (parse_err_evt)
    );

    always #(CLK_PERIOD/2) clk = ~clk;

//monitor: count the clocks that each output pulse is high, and remember the last values ---
//a pulse that is 1 clock wide adds exactly 1, so "+1" in a check also proves the pulse width
    int wen_cnt = 0, ren_cnt = 0, rgb_cnt = 0, err_cnt = 0;
    int pkt_cnt = 0, col_cnt = 0, cfg_cnt = 0;
    logic [ADDR_W-1:0] last_addr;
    logic [DATA_W-1:0] last_wdata;
    logic [BYTE-1:0] last_r, last_g, last_b;

    always @(posedge clk) begin
        if (req_wen) begin
            wen_cnt++; last_addr = req_addr; last_wdata = req_wdata; 
            end
        if (req_ren) begin
            ren_cnt++; last_addr = req_addr; 
            end
        if (RGB_wr_en) begin
            rgb_cnt++;
            {last_r, last_g, last_b} = {row_index, col_index, pixel_value};
        end
        if (parse_err_evt) err_cnt++;
        if (rx_pkt) pkt_cnt++;
        if (color_msg) col_cnt++;
        if (cfg_msg) cfg_cnt++;
    end

//stimulus helpers
    int byte_gap = BYTE_GAP;                  //clocks between bytes, changed by the back-to-back test

    task automatic send_byte(input byte b);
        @(negedge clk) begin rx_byte = b; rx_ready = 1; end
        @(negedge clk) rx_ready = 0;
        repeat (byte_gap) @(negedge clk);
    endtask

    task automatic send_str(input string s);
        for (int i = 0; i < s.len(); i++) send_byte(s[i]);
        repeat (3) @(negedge clk);             //let the outputs settle
    endtask

    //message buffer for the W / R messages (their data bytes are binary)
    byte mbuf [32];
    int  mlen = 0;

    task automatic m_clear(); 
        mlen = 0;
    endtask
    task automatic m_add(input byte b);
        mbuf[mlen] = b; mlen++; 
    endtask
    task automatic m_send();
        for (int i = 0; i < mlen; i++) send_byte(mbuf[i]);
        repeat (3) @(negedge clk);
    endtask

    //one hex digit (0..15) -> its ASCII character "0".."9", "A".."F"
    function automatic byte hex_char(input logic [3:0] v);
        return (v <= 4'd9) ? 8'("0") + 8'(v) : 8'("A") + 8'(v) - 8'd10;
    endfunction

    //build {W A2 A1 A0 , V 00 DH1 DH0 , V 00 DL1 DL0} in mbuf (16 bytes)
    task automatic wr_msg(input logic [11:0] a, input logic [31:0] d);
        m_clear();
        m_add("{"); m_add("W"); m_add(hex_char(a[11:8])); m_add(hex_char(a[7:4])); m_add(hex_char(a[3:0]));
        m_add(","); m_add("V"); m_add(8'h00); m_add(d[31:24]); m_add(d[23:16]);
        m_add(","); m_add("V"); m_add(8'h00); m_add(d[15:8]);  m_add(d[7:0]);
        m_add("}");
    endtask

    //build {R A2 A1 A0} in mbuf (6 bytes)
    task automatic rd_msg(input logic [11:0] a);
        m_clear();
        m_add("{"); m_add("R"); m_add(hex_char(a[11:8])); m_add(hex_char(a[7:4])); m_add(hex_char(a[3:0]));
        m_add("}");
    endtask

//checkers
    int checks = 0, errors = 0;

    //counters before a message, and the expected change after it
    int w0, r0, c0, e0;

    task automatic check(input string name, input logic ok);
        checks++;
        if (ok) $display("  pass  %s", name);
        else begin
            $display("  fail  %s", name);
            //what really happened since the last snap(), and the outputs as they are now
            $display("        got: req_wen +%0d, req_ren +%0d, RGB_wr_en +%0d, parse_err_evt +%0d",
                     wen_cnt - w0, ren_cnt - r0, rgb_cnt - c0, err_cnt - e0);
            $display("             req_addr 0x%06h, req_wdata 0x%08h, req_opcode %s, RGB %0d,%0d,%0d",
                     req_addr, req_wdata, req_opcode.name(), last_r, last_g, last_b);
            errors++;
        end
    endtask

    task automatic snap();
        w0 = wen_cnt; r0 = ren_cnt; c0 = rgb_cnt; e0 = err_cnt;
    endtask

    function automatic logic delta(input int dw, input int dr, input int dc, input int de);
        return (wen_cnt == w0 + dw) && (ren_cnt == r0 + dr) && (rgb_cnt == c0 + dc) && (err_cnt == e0 + de);
    endfunction

    //send the message that is in mbuf - it SHOULD give one write request
    task automatic send_expect_write(input string name, input logic [11:0] a, input logic [31:0] d);
        snap();
        m_send();
        check($sformatf("%-34s -> write addr 0x%03h data 0x%08h", name, a, d),
              delta(1, 0, 0, 0) && last_addr == ADDR_W'(a) && last_wdata == d && req_opcode == OP_WRITE);
    endtask

    task automatic expect_write(input logic [11:0] a, input logic [31:0] d);
        wr_msg(a, d);
        send_expect_write("write", a, d);
    endtask

    //send the message that is in mbuf - it SHOULD give one read request
    task automatic send_expect_read(input string name, input logic [11:0] a);
        snap();
        m_send();
        check($sformatf("%-34s -> read  addr 0x%03h", name, a),
              delta(0, 1, 0, 0) && last_addr == ADDR_W'(a) && req_opcode == OP_READ);
    endtask

    task automatic expect_read(input logic [11:0] a);
        rd_msg(a);
        send_expect_read("read", a);
    endtask

    //colour message that SHOULD be accepted
    task automatic expect_rgb(input string msg, input int r, input int g, input int b);
        snap();
        send_str(msg);
        check($sformatf("%-34s -> RGB %0d,%0d,%0d", msg, r, g, b),
              delta(0, 0, 1, 0) && last_r == r[7:0] && last_g == g[7:0] && last_b == b[7:0] &&
              req_opcode == OP_COLOR);
    endtask

    //text message that is broken: no output, one parse_err_evt pulse
    task automatic expect_error(input string msg, input string why);
        snap();
        send_str(msg);
        check($sformatf("%-34s -> parse error (%s)", msg, why), delta(0, 0, 0, 1));
    endtask

    //the message that is in mbuf is broken: no output, one parse_err_evt pulse
    task automatic send_expect_error(input string why);
        snap();
        m_send();
        check($sformatf("%-34s -> parse error", why), delta(0, 0, 0, 1));
    endtask

    //bytes that are not part of a message: no output and no error
    task automatic expect_quiet(input string msg, input string why);
        snap();
        send_str(msg);
        check($sformatf("%-34s -> ignored, no error (%s)", msg, why), delta(0, 0, 0, 0));
    endtask

//the tests
    initial begin
        $dumpfile("tb_parser.vcd");
        $dumpvars(0, tb_parser);

        repeat (3) @(negedge clk); rst_n = 1;

        $display("--- 1. valid write commands");
        expect_write(12'h028, 32'h0000_0002);                         //SYS_CTRL = enable
        expect_write(12'h00C, 32'h00AB_CDEF);
        expect_write(12'hFFF, 32'h7B7B_7B7B);                         //'{' bytes in the data must not restart
        wr_msg(12'h008, 32'h0000_0001); mbuf[7] = 8'hA5; mbuf[12] = 8'h7B;
        send_expect_write("write, byte after V is not 00", 12'h008, 32'h0000_0001);
        wr_msg(12'h00C, 32'h1234_5678); mbuf[4] = "c";
        send_expect_write("write, lower-case address 00c", 12'h00C, 32'h1234_5678);

        $display("--- 2. valid read commands");
        expect_read(12'h030);                                         //SYS_VERSION
        expect_read(12'hABC);
        expect_read(12'h123);                                         //{R123} = read, not a colour

        $display("--- 3. valid colour messages");
        expect_rgb("{R012,G034,B255}",  12,  34, 255);
        expect_rgb("{R000,G000,B000}",   0,   0,   0);
        expect_rgb("{R255,G255,B255}", 255, 255, 255);

        $display("--- 4. broken messages: no output, one parse error each");
        expect_error("{R012;G034,B255}", "';' instead of ','");
        expect_error("{R012,G03X,B255}", "'X' is not a digit");
        expect_error("{R012,G034BB255}", "missing ','");
        expect_error("{R012,G034,B2558", "missing '}'");
        expect_error("{X012,G034,B255}", "unknown message type");
        expect_error("{L016}",           "led message was removed in Lab 9");
        expect_error("{R0G0}",           "'G' is not a hex digit");
        expect_error("{R0AB,G034,B255}", "',' after a hex address");
        wr_msg(12'h028, 32'h1); mbuf[2]  = "G";   send_expect_error("W: 'G' in the address");
        wr_msg(12'h028, 32'h1); mbuf[5]  = ";";   send_expect_error("W: ';' instead of ','");
        wr_msg(12'h028, 32'h1); mbuf[6]  = "X";   send_expect_error("W: 'X' instead of 'V'");
        wr_msg(12'h028, 32'h1); mbuf[15] = "]";   send_expect_error("W: missing '}'");
        check("outputs kept after the broken messages",
              last_r == 255 && last_g == 255 && last_b == 255 && req_addr == ADDR_W'(12'h123));

        $display("--- 5. colour values above 255 are rejected");
        expect_error("{R256,G100,B100}", "R > 255");
        expect_error("{R100,G999,B100}", "G > 255");
        expect_error("{R100,G100,B300}", "B > 255");

        $display("--- 6. restart and truncated messages");
        //a new '{' in the middle of a message: the old message is an error, the new one is accepted
        snap();
        send_str("{R012,G0{R100,G101,B102}");
        check("'{' in the middle: 1 error + the new message accepted",
              delta(0, 0, 1, 1) && last_r == 100 && last_g == 101 && last_b == 102);
        //a message that stops in the middle: nothing yet, the error comes with the next '{'
        expect_quiet("{R012,G0", "truncated, still waiting");
        snap();
        send_str("{R007,G008,B009}");
        check("message after a truncated one: 1 error + accepted",
              delta(0, 0, 1, 1) && last_r == 7 && last_g == 8 && last_b == 9);

        $display("--- 7. bytes between messages: ignored, not an error");
        expect_quiet("[R012,G034,B255}", "wrong opening character");
        expect_quiet("abc}},V",          "no message is open");
        expect_rgb("{R001,G002,B003}", 1, 2, 3);                      //still alive after the junk

        $display("--- 8. classifier behaviour");
        //the request values are held until the next valid message
        expect_write(12'h004, 32'hCAFE_F00D);
        send_str("{R012;G034,B255}");
        send_str("xyz");
        check("req_addr / req_wdata / req_opcode held after junk",
              req_addr == ADDR_W'(12'h004) && req_wdata == 32'hCAFE_F00D && req_opcode == OP_WRITE);

        //two messages with the minimum spacing between the bytes
        byte_gap = 0;
        snap();
        wr_msg(12'h010, 32'h0000_00FF); m_send();
        rd_msg(12'h02C);                m_send();
        check("two messages back-to-back (write + read)",
              delta(1, 1, 0, 0) && last_addr == ADDR_W'(12'h02C) && last_wdata == 32'h0000_00FF);
        byte_gap = BYTE_GAP;

        //packet counters (to cnt_rgf)
        begin
            int p0, k0, f0;
            p0 = pkt_cnt; k0 = col_cnt; f0 = cfg_cnt;
            snap();
            send_str("{R010,G020,B030}");                             //colour
            wr_msg(12'h004, 32'h2); m_send();                         //write
            rd_msg(12'h018);        m_send();                         //read
            send_str("{R012;G034,B255}");                             //invalid
            check($sformatf("rx_pkt +3 (got +%0d)",    pkt_cnt - p0), pkt_cnt == p0 + 3);
            check($sformatf("color_msg +1 (got +%0d)", col_cnt - k0), col_cnt == k0 + 1);
            check($sformatf("cfg_msg +2 (got +%0d)",   cfg_cnt - f0), cfg_cnt == f0 + 2);
            check($sformatf("parse_err_evt +1 (got +%0d)", err_cnt - e0), err_cnt == e0 + 1);
        end

        //reset in the middle of a message: the message is dropped, the outputs are cleared
        snap();
        send_str("{W02");
        @(negedge clk) rst_n = 0;
        repeat (2) @(negedge clk);
        check("reset clears the outputs",
              req_opcode == OP_NONE && req_addr == '0 && req_wdata == '0 && cur.state == IDLE);
        rst_n = 1;
        expect_quiet("8,V", "rest of the message that was dropped");
        expect_read(12'h030);

        $display("\n=== %s (%0d checks, %0d errors) ===", errors ? "TEST FAILED" : "TEST PASSED", checks, errors);
        $finish;
    end
endmodule
