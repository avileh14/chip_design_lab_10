`timescale 1ns/1ps
//tx_fsm - UART TX MAC. Gets a complete 16-byte message from the sequencer (msg_composer),
//samples it and hands it to uart_tx byte by byte. Byte 0 = tx_msg[127:120] is sent first.
//Flow control: before every byte it waits until the PC is ready (cts_s = 0).

module tx_fsm 
    import pkg_sys::*;
#(
    localparam int MSG_W = MSG_LEN*BYTE         //128, MSG_LEN (bytes in every tx message) is in pkg_sys
)(
    input logic clk,
    input logic rst_n,
    input logic tx_valid,                       //tx is valid                  
    input logic [MSG_W-1:0] tx_msg,            //16 byte message, from sequencer (msg_composer)
    input logic cts_s,                          //from sync: 0 = pc can receive, 1 = stop
    input logic tx_done,                        //from uart_tx

    output logic tx_start,                      //to uart_tx
    output logic [BYTE-1:0] tx_data,            //to uart_tx
    output logic msg_done,
    output logic tx_pkt                         //same pulse, to cnt_rgf
);

    localparam int IDX_W = $clog2(MSG_LEN);

//state encoding
    typedef enum logic [1:0] {
        IDLE = 2'b00,                           //waiting for a read 
        WAIT_CTS = 2'b01,                       //wait uuntil the PC is ready
        SEND = 2'b10,                            //hand 1 byte to uart_tx
        WAIT = 2'b11                           //wait until uart_tx finished the byte
    } state_t;

    state_t curr_st, next;

    logic [MSG_W-1:0] msg_q;                    //sampled message, the next byte to send is msg_q[127:120]
    logic [IDX_W-1:0] byte_idx;                 //index of the byte being sent (0..15)
    logic last_byte;                            //byte_idx is the closing "}"
    logic byte_done;                            //uart_tx finished the current byte

//block 1 - state register
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) curr_st <= IDLE;
        else curr_st <= next;
    end

//block 2 - decoders and next state logic
    always_comb begin
        last_byte = (byte_idx == IDX_W'(MSG_LEN-1));
        byte_done = (curr_st == WAIT) && tx_done;
        next = curr_st;
        unique case (curr_st)
            IDLE: if(tx_valid) next = WAIT_CTS;
            WAIT_CTS: if (!cts_s) next = SEND;
            SEND: next = WAIT;
            WAIT: if (tx_done) next = last_byte ? IDLE : WAIT_CTS;
            default: next = IDLE; 
        endcase
    end

//block 3 - registerd outputs
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            tx_start <= 1'b0;
            tx_data <= '0;
            msg_done <= 1'b0;
            tx_pkt <= 1'b0;
            msg_q <= '0;
            byte_idx <= '0;
        end

        else begin
            tx_start <= (next == SEND);
            msg_done <= byte_done && last_byte;
            tx_pkt <= byte_done && last_byte;

            if (next == SEND) tx_data <= msg_q[MSG_W-1 -: BYTE];

            if(curr_st == IDLE && tx_valid) begin   //sample the message, a tx_valid in any other state is ignored
                msg_q <= tx_msg;
                byte_idx <= '0;
            end

            else if (byte_done) begin               //next byte moves to the top
                 msg_q <= {msg_q[MSG_W-BYTE-1:0], BYTE'(0)};
                 byte_idx <= byte_idx + 1'b1;
            end
        end
    end

    endmodule







