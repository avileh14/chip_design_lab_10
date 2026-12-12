`timescale 1ns/1ps

module uart_tx #(
    parameter int CLKS_PER_BIT = pkg_sys::CLKS_PER_BIT            
)(
    input logic clk,
    input logic rst_n,
    input logic tx_start,          // from tx_fsm
    input logic [7:0] tx_data,     // from tx_fsm

    output logic tx,               // to uart_txd
    output logic tx_busy,          // currently unused
    output logic tx_done           // to tx_fsm
);

    localparam int BCW = $clog2(CLKS_PER_BIT);  // baud counter width: 35 is 6 bits
    localparam int FRAME_BITS = 11;             // start, 8 data, parity, stop (8E1)

    logic [BCW-1:0] baud_cnt;               // clocks inside the current bit
    logic [3:0] bit_idx;                    // which of the 11 frame bits is on the line
    logic [FRAME_BITS-1:0] shift_reg;       // frame = {stop, parity, data[7:0], start}

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin                      //default
            tx_done <= 1'b0;                    
            tx <= 1'b1;
            tx_busy <= 1'b0;
            baud_cnt <= '0;
            bit_idx <= '0;
            shift_reg <= '1;
        end

        else if (!tx_busy) begin            //idle 
            tx_done <= 1'b0;
            if (tx_start) begin
                shift_reg <= {1'b1, ^tx_data, tx_data, 1'b0};   //even parity: 1 when tx_data has an odd number of ones
                tx <= 1'b0;
                tx_busy <= 1'b1;
                baud_cnt <= '0;
                bit_idx <= '0;
            end
        end

        else begin                                 //busy
            tx_done <= 1'b0;                        
            if (baud_cnt == CLKS_PER_BIT-1) begin  //currnet bit time is over
                baud_cnt<= '0;

                if (bit_idx == 4'(FRAME_BITS-1)) begin         //stop bit finished
                    tx_busy <= 1'b0;
                    tx_done <= 1'b1;
                    tx <= 1'b1;
                end

                else begin                          //move to next bit
                    shift_reg <= {1'b1, shift_reg[FRAME_BITS-1:1]};
                    tx <= shift_reg[1];
                    bit_idx <= bit_idx + 1'b1;
                end
            end

            else begin                      //still inside the current bit
                baud_cnt <= baud_cnt + 1'b1;
            end
        end
    end

endmodule







