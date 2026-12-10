`timescale 1ns/1ps

// A multi-bit input must change one bit at a time (Gray code), otherwise the bits can be sampled in different cycles.

module pulse_sync #(
    parameter int WIDTH  = 1,                           // bits to synchronize
    parameter int STAGES = 3                            // destination flip-flops in the chain
)(
    input  logic             clk_src, clk_dest,         // source and destination clocks
    input  logic             rst_src_n, rst_dest_n,     // destination reset (async assert)
    input  logic [WIDTH-1:0] d,                         // from the source clock domain
    output logic [WIDTH-1:0] q                          // synchronized, STAGES cycles later
);

   logic [STAGES-1:0][WIDTH-1:0] sync_ff;   // [0] samples tff_q, [STAGES-1] is the output
   logic [WIDTH-1:0] tff_q;                 // output of the source T-FF

   always_ff @(posedge clk_src or negedge rst_src_n) begin : source_T_FF
        if (!rst_src_n) 
            tff_q <= '0;
        else
            tff_q <= tff_q ^ d;
   end

    always_ff @(posedge clk_dest or negedge rst_dest_n) begin : sync_chain
        if (!rst_dest_n)
            sync_ff <= '0;
        else
            sync_ff <= {sync_ff[STAGES-2:0], tff_q};        
    end

    assign q = sync_ff[STAGES-1] ^ sync_ff[STAGES-2];

endmodule
