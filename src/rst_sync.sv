`timescale 1ns/1ps

//rst_sync - reset synchronizer
//asynchronous assert:  rst_n goes low as soon as arst_n goes low, no clock is needed
//synchronous release:  rst_n goes high only on a clock edge, STAGES clock edges after arst_n was released,
//                      so all the flops that use rst_n leave the reset in the same clock cycle
//                      (no reset recovery / removal violation)
//one instance per clock domain: clk is the clock of the flops that will use rst_n

module rst_sync #(
    parameter int STAGES = 2            //flip-flops in the chain (>= 2)
)(
    input logic clk,                    //clock of the domain that uses rst_n
    input logic arst_n,                 //asynchronous reset in, active low
    input logic soft_rst,               //synchronous restart request, 1 = reset (connect 1'b0 if not used)

    output logic rst_n                  //synchronized reset out, active low
);

    logic [STAGES-1:0] rst_ff;          //[0] is the first flop, [STAGES-1] is the output

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n)
            rst_ff <= '0;               //asynchronous assert
        else if (soft_rst)
            rst_ff <= '0;               //soft reset: registered, so rst_n is glitch-free
        else
            rst_ff <= {rst_ff[STAGES-2:0], 1'b1};       //release: the 1 moves one flop every clock
    end

    assign rst_n = rst_ff[STAGES-1];

endmodule



