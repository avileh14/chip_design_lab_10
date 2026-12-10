`timescale 1ns/1ps

// N-stage flip-flop synchronizer (Lec 9: 2-FF / 3-FF synchronizer).
// A multi-bit input must change one bit at a time (Gray code), otherwise the bits can be sampled in different cycles.
module sync_ndff #(
    parameter int WIDTH  = 1,                           // bits to synchronize
    parameter int STAGES = pkg_sys::FIFO_SYNC_STAGES    // flip-flops in the chain (>= 2)
)(
    input  logic             clk,                       // destination clock
    input  logic             rst_n,                     // destination reset (async assert)
    input  logic [WIDTH-1:0] d,                         // from the source clock domain
    output logic [WIDTH-1:0] q                          // synchronized, STAGES cycles later
);

   logic [STAGES-1:0][WIDTH-1:0] sync_ff;   // [0] samples d, [STAGES-1] is the output

    always_ff @(posedge clk or negedge rst_n) begin : sync_chain
        if (!rst_n)
            sync_ff <= '0;
        else
            sync_ff <= {sync_ff[STAGES-2:0], d};        // shift: d -> [0] -> [1] -> ... -> [STAGES-1]
    end

    assign q = sync_ff[STAGES-1];

endmodule
