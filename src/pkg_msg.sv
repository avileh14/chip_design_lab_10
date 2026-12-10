`timescale 1ns/1ps

//types shared by the parser (combinational) and the classifier (sampled)
package pkg_msg;

    import pkg_rgf::ADDR_W;
    import pkg_rgf::DATA_W;

 //message FSM states (moved here from parser, the list itself did not change)
    typedef enum logic [5:0] {IDLE = 0, MSG_START,
                              RED, R1, R2, R3, R_COMMA,
                              GREEN, G1, G2, G3, G_COMMA,
                              BLUE, B1, B2, B3, RGB_MSG_END,
                              RD_MSG_END,
                              WR, WA2, WA1, WA0,
                              W_COMMA1, WVH, WDH,
                              W_COMMA2, WVL, WDL, WR_MSG_END} msg_state_t;

//type of a message that was received completely and is legal
    typedef enum logic [2:0] {OP_NONE = 0,          //no message was completed
                              OP_WRITE,             //{W A2A1A0, Vxx DH! DHO, Vxx DL1 DL0}
                              OP_READ,              //{R A2A1A0}
                              OP_COLOR} opcode_t;   //{Rddd,Gddd,Bddd}
 
//everything the parser has to remember between two bytes
//the flops are in the classifier (cur), the parser calculates the next value (nxt)
    typedef struct packed {
        msg_state_t state;                          //fsm state
        logic [2:0][9:0]   rgb;                     //colour values while they are received: [2]=R, [1]=G, [0]=B
        logic [ADDR_W-1:0] addr;                    //address of a W/R command
        logic [DATA_W-1:0] data;                    //data of a W command
        logic [1:0]        byte_cnt;                //bytes received in the current V field (0..2)
    } parse_ctx_t;

endpackage
