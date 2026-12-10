`timescale 1ns/1ps

// msg_composer - builds the 16-byte TX message for tx_fsm.
// Combinational, sits inside the sequencer: the sequencer latches every input and chooses
// the message type, this block only places the bytes. Byte 0 is sent first and sits in
// tx_msg[127:120] (byte k = tx_msg[127-8k -: 8]).
//
//   RGF read response : {R A2 A1 A0 , V 00 DH1 DH0 , V 00 DL1 DL0}
//                       A2 A1 A0 = address as 3 ASCII hex characters (as the parser reads it),
//                       data bytes are binary - same format as the Lab 7 tx_fsm
//   image pixel       : {R R2 R1 R0 , C C2 C1 C0 , P R G B}
//                       row / col = 24-bit binary fields, only the low IMG_DIM_W bits are used,
//                       P = 8-bit R, G, B

module msg_composer
    import pkg_sys::*;
    import pkg_rgf::*;
#(
    parameter  int IMG_DIM_W = 10,                      // row / col width ("limit to 10 bits")
    localparam int RSP_ADDR_W = 12,                     // the address is echoed as 3 hex characters
    localparam int MSG_W     = MSG_LEN*BYTE             // 128, MSG_LEN (bytes in every TX message) is in pkg_sys
)(
    input  logic                  img_msg,              // 0 = RGF read response, 1 = image pixel
    input  logic [RSP_ADDR_W-1:0] rsp_addr,             // RGF response: address that was read (0x000..0xFFF,
                                                        // the parser accepts only 3 hex characters)
    input  logic [DATA_W-1:0]     rsp_data,             // RGF response: value that was read
    input  logic [IMG_DIM_W-1:0]  row,                  // pixel: row
    input  logic [IMG_DIM_W-1:0]  col,                  // pixel: column
    input  logic [N_CH*BYTE-1:0]  pixel,                // pixel: {R, G, B}
    output logic [MSG_W-1:0]      tx_msg                // to tx_fsm
);

    localparam int FIELD_W = 3*BYTE;                    // R / C / P fields are 24 bits

    // one hex digit (0..15) -> its ASCII character "0".."9", "A".."F" (same as the Lab 7 tx_fsm)
    function automatic logic [BYTE-1:0] hex_char(input logic [3:0] v);
        return (v <= 4'd9) ? 8'("0") + 8'(v) : 8'("A") + 8'(v) - 8'd10;
    endfunction

    logic [MSG_W-1:0] rsp_msg;                          // RGF read response
    logic [MSG_W-1:0] pix_msg;                          // image pixel

    //                 0    1    2                         3                        4
    assign rsp_msg = { "{", "R", hex_char(rsp_addr[11:8]), hex_char(rsp_addr[7:4]), hex_char(rsp_addr[3:0]),
    //                 5    6    7      8                 9
                       ",", "V", 8'h00, rsp_data[31:24],  rsp_data[23:16],
    //                 10   11   12     13                14               15
                       ",", "V", 8'h00, rsp_data[15:8],   rsp_data[7:0],   "}" };

    //                 0    1    2..4             5    6    7..9             10   11   12..14  15
    assign pix_msg = { "{", "R", FIELD_W'(row),   ",", "C", FIELD_W'(col),   ",", "P", pixel,  "}" };

    assign tx_msg = img_msg ? pix_msg : rsp_msg;

endmodule
