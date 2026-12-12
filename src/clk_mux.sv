`timescale 1ns/1ps


module clk_mux (
    input logic clk1, clk2,
    input logic rst_n1, rst_n2,
    input logic select,
    output logic clk_out
);

logic i_and1, i_and2;
logic sync1_o, sync2_o;

sync_ndff sys_clk_sync (
    .clk(clk1), .rst_n(rst_n1),
    .d(i_and1), .q(sync1_o)
);

sync_ndff pll_clk_sync (
    .clk(clk2), .rst_n(rst_n2),
    .d(i_and2), .q(sync2_o)
);

assign i_and1 = !select && !sync2_o;

assign i_and2 = select && !sync1_o;

assign clk_out = (clk1 && sync1_o) || (clk2 && sync2_o);

endmodule