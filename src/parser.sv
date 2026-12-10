`timescale 1ns/1ps
//parser - combinational only
//gets the new byte and the sampled state / fields (cur) from the classifier, and calculates
//the state / fields after this byte (nxt), which message was completed and if the byte is an error.
//the outputs are meaningful only in the cycle that rx_ready = 1 - the classifier samples them then
module parser
    import pkg_sys::*;
    import pkg_rgf::*;
    import pkg_msg::*;
(
    input logic [BYTE-1:0] rx_byte,     //from RX_fsm
    input parse_ctx_t cur,              //sampled state and fields, from the classifier                                           

    output parse_ctx_t nxt,             //state and fields after this bye, to the classifier
    output opcode_t opcode,             //the message that this byte completes
    output logic msg_valid,             //this byte completes a legal message
    output logic parse_err              //this byte breaks a message that was in progress
);

    logic is_digit;                     
    logic in_range;                     //all three colour values <= 255
    logic addr_is_digits;               //the 3 characters after R were decimal digits
    logic is_hex;                       //rx_byte is an asddi hex digit
    logic [3:0] hex_val;                
    logic in_bin_field;                 //the next byte is binary data of a V field
    logic in_msg;                       //a messafe is in progress (strated and not completed yet)

    assign is_digit = rx_byte >= "0" && rx_byte <= "9";
    assign is_hex   = is_digit || (rx_byte >= "A" && rx_byte <= "F") || (rx_byte >= "a" && rx_byte <= "f");
    assign hex_val  = is_digit ? rx_byte[3:0] : 4'(rx_byte[3:0] + 4'd9);   //"A"/"a" = 0x41/0x61 -> 1 + 9 = 10
    assign in_range = (cur.rgb[2] <= 10'd255) && (cur.rgb[1] <= 10'd255) && (cur.rgb[0] <= 10'd255);
    assign in_bin_field = (cur.state == WVH) || (cur.state == WVL);

    //after 'R' the 3 characters are kept both as a hex address (one digit each) and as a decimal value;
    //byte 5 decides: "}" = read command, "," = colour message (only if they were 0-9).
    //hex digits A-F give nibbles 10-15, so "all nibbles <= 9" means all three were decimal digits
    assign addr_is_digits = (cur.addr[11:8] <= 4'd9) && (cur.addr[7:4] <= 4'd9) && (cur.addr[3:0] <= 4'd9);

 //next state and next field values
    always_comb begin 
        nxt = cur;              //fields keep their value unless the byte changes them
        nxt.state = IDLE;       //a byte that does not fit the format ends the message
        nxt.byte_cnt = '0;

   
        //a "{" always starts a new message, except inside the binary data of a V field
        if (rx_byte == "{" && !in_bin_field) nxt.state = MSG_START;
        else case (cur.state)
            IDLE        :  if(rx_byte == "{") nxt.state = MSG_START;
            MSG_START   : begin 
                            nxt.addr = '0;                                //address: 3 hex digits -> 0x000..0xFFF
                            if (rx_byte == "R") nxt.state = RED;
                            else if (rx_byte == "W") nxt.state = WR;
                        end
            //read address (hex) or red value (decimal): accepted only if the character is a hex digit
            RED         : if (is_hex) begin
                              nxt.state = R1;
                              nxt.addr  = {cur.addr[ADDR_W-5:0], hex_val};
                              if (is_digit) nxt.rgb[2] = 10'(rx_byte[3:0] * 100);
                          end
            R1          : if (is_hex) begin
                              nxt.state = R2;
                              nxt.addr  = {cur.addr[ADDR_W-5:0], hex_val};
                              if (is_digit) nxt.rgb[2] = cur.rgb[2] + 10'(rx_byte[3:0] * 10);
                          end
            R2          : if (is_hex) begin
                              nxt.state = R3;
                              nxt.addr  = {cur.addr[ADDR_W-5:0], hex_val};
                              if (is_digit) nxt.rgb[2] = cur.rgb[2] + 10'(rx_byte[3:0]);
                          end
            R3          : begin
                              if (rx_byte == "}") nxt.state = RD_MSG_END;
                              else if (rx_byte == "," && addr_is_digits) nxt.state = R_COMMA;
                          end
            //colour message
            R_COMMA     : if (rx_byte == "G") nxt.state = GREEN;
            GREEN       : if (is_digit) begin
                              nxt.state  = G1;
                              nxt.rgb[1] = 10'(rx_byte[3:0] * 100);
                          end
            G1          : if (is_digit) begin
                              nxt.state  = G2;
                              nxt.rgb[1] = cur.rgb[1] + 10'(rx_byte[3:0] * 10);
                          end
            G2          : if (is_digit) begin
                              nxt.state  = G3;
                              nxt.rgb[1] = cur.rgb[1] + 10'(rx_byte[3:0]);
                          end
            G3          : if (rx_byte == ",") nxt.state = G_COMMA;
            G_COMMA     : if (rx_byte == "B") nxt.state = BLUE;
            BLUE        : if (is_digit) begin
                              nxt.state  = B1;
                              nxt.rgb[0] = 10'(rx_byte[3:0] * 100);
                          end
            B1          : if (is_digit) begin
                              nxt.state  = B2;
                              nxt.rgb[0] = cur.rgb[0] + 10'(rx_byte[3:0] * 10);
                          end
            B2          : if (is_digit) begin
                              nxt.state  = B3;
                              nxt.rgb[0] = cur.rgb[0] + 10'(rx_byte[3:0]);
                          end
            B3          : if (rx_byte == "}" && in_range) nxt.state = RGB_MSG_END;

            //write command: {W A2 A1 A0 , V 00 DH1 DH0 , V 00 DL1 DL0} (16 bytes)
            //A2 A1 A0 = address 0x000..0xFFF as 3 ASCII hex digits
            WR          : if (is_hex) begin nxt.state = WA2; nxt.addr = {cur.addr[ADDR_W-5:0], hex_val}; end
            WA2         : if (is_hex) begin nxt.state = WA1; nxt.addr = {cur.addr[ADDR_W-5:0], hex_val}; end
            WA1         : if (is_hex) begin nxt.state = WA0; nxt.addr = {cur.addr[ADDR_W-5:0], hex_val}; end
            WA0         : if (rx_byte == ",") nxt.state = W_COMMA1;
            W_COMMA1    : if (rx_byte == "V") nxt.state = WVH;           //byte_cnt starts at 0
            //each V field = 3 binary bytes: the first is "don't care" (any value, not stored),
            //the last 2 are shifted into next_data: first field -> bits 31:16, second -> bits 15:0
            WVH         : begin
                            if (cur.byte_cnt != 2'd0) nxt.data = {cur.data[DATA_W-BYTE-1:0], rx_byte};
                            nxt.byte_cnt = cur.byte_cnt + 1'b1;
                            nxt.state   = (cur.byte_cnt == 2'd2) ? WDH : WVH;
                          end
            WDH         : if (rx_byte == ",") nxt.state = W_COMMA2;
            W_COMMA2    : if (rx_byte == "V") nxt.state = WVL;           //hex_cnt starts at 0
            WVL         : begin
                            if (cur.byte_cnt != 2'd0) nxt.data = {cur.data[DATA_W-BYTE-1:0], rx_byte};
                            nxt.byte_cnt = cur.byte_cnt + 1'b1;
                            nxt.state   = (cur.byte_cnt == 2'd2) ? WDL : WVL;
                          end
            WDL         : if (rx_byte == "}") nxt.state = WR_MSG_END;

            default     : ;
        endcase
    end

//which message does this byte complete
    always_comb begin
        case (nxt.state)
            WR_MSG_END  : opcode = OP_WRITE;
            RD_MSG_END  : opcode = OP_READ;
            RGB_MSG_END : opcode = OP_COLOR;
            default     : opcode = OP_NONE;
        endcase
    end

    assign msg_valid = (opcode!= OP_NONE);

    //error: a message was in progress and this byte does not continue it -
    //an illegal character / value (next state = IDLE) or a new "{" before the end (next state = MSG_START).
    //bytes between messages (state IDLE or one of the *_MSG_END states) are not an error
    assign in_msg = (cur.state != IDLE)       && (cur.state != RGB_MSG_END) &&
                    (cur.state != RD_MSG_END) && (cur.state != WR_MSG_END);

    assign parse_err = in_msg && ((nxt.state == IDLE) || (nxt.state == MSG_START));

endmodule
