`timescale 1ns/1ps

//classifier - sampled 
//1. holds the state and the fields of the message that is being received (cur) for the parser
//2. after a valid parsing indication (msg_valid) holds the opcode and the values for the sequencer
//everything is sampled only when rx_ready = 1 (a new byte arrived, the parser outputs are valid)
//3. soft reset (Lab 10): phy_err = 1 (a frame was dropped by RX_fsm, wrong parity bit) clears cur to IDLE,
//   so the message in progress is thrown away and the next message starts clean from '{'.
//   The outputs (req_*, counters' pulses) are not touched: they belong to the last legal message.

module classifier
    import pkg_sys::*;
    import pkg_rgf::*;
    import pkg_msg::*;

(
    input logic clk, rst_n,
    
    //RX_fsm
    input logic rx_ready, 
    input logic phy_err,            //from RX_fsm (byte_err), 1-cycle pulse: a frame was dropped -> soft reset of the message in progress            

    //parser
    input parse_ctx_t nxt,              //state and fields after this byte
    input opcode_t opcode,              //the message that this byte completes
    input logic msg_valid,              //this byte completes a legal message
    input logic parse_err,              //this byte breaks a message
    output parse_ctx_t cur,             //sampled state and fields, to the parser

    //sequencer
    output opcode_t req_opcode,         //last valid message type (held)
    output logic [ADDR_W-1:0] req_addr, //register address{A2,A1,A0} (held)
    output logic [DATA_W-1:0] req_wdata,//write data {DH1,DH0,DL1,DL0} (held)
    output logic req_wen,               //write comand
    output logic req_ren,               //read command

    //cnf_rgf
    output logic rx_pkt,                //any valid packet
    output logic color_msg,             //valid colur message
    output logic cfg_msg,               //valid write/read command

    //colour message 
    output logic [BYTE-1:0] row_index, col_index, pixel_value,
    output logic RGB_wr_en,

    output logic parse_err_evt          //an invalid message was recieved
);

//state and fields of the message that is being received
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n)
            cur <= '0;                  //all fields 0, state = IDLE (IDLE = 0)
        else if (phy_err) 
            cur <= '0;                  //soft reset of the message in progress
        else if (rx_ready)
            cur <= nxt;
    end
    

//outputs: loaded when a legal message was completed
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            req_opcode <= OP_NONE;
            req_addr <= '0;
            req_wdata <= '0;
            req_wen <= '0;
            req_ren <= '0;
            row_index <= '0;
            col_index <= '0;
            pixel_value <= '0;
            RGB_wr_en <= '0;
            rx_pkt <= '0;
            color_msg <= '0;
            cfg_msg <= '0;
            parse_err_evt <= '0;
        end
        else begin
            req_wen <= '0;
            req_ren <= '0;
            RGB_wr_en <= '0;
            rx_pkt <= '0;
            color_msg <= '0;
            cfg_msg <= '0;
            parse_err_evt <= rx_ready && parse_err;

            if (rx_ready && msg_valid) begin
                req_opcode <= opcode;
                rx_pkt <= '1;
                case (opcode)
                    OP_WRITE: begin
                        req_addr <= nxt.addr;
                        req_wdata <= nxt.data;
                        req_wen <= '1;
                        cfg_msg <= '1;
                    end
                    OP_READ: begin
                        req_addr <= nxt.addr;
                        req_ren <= '1;
                        cfg_msg <= '1;
                    end
                    OP_COLOR : begin
                        {row_index, col_index, pixel_value} <= {nxt.rgb[2][7:0], nxt.rgb[1][7:0], nxt.rgb[0][7:0]};
                        RGB_wr_en <= '1;
                        color_msg <= '1;
                    end
                    default : ;
                endcase
            end        
        end
    end

endmodule

