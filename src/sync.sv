`timescale 1ns/1ps

//sync - 2-FF synchronizers for the asynchronous UART input pins
module sync(
    input logic clk,
    input logic rst_n,                      //synchronized reset (hw_rst_n from rst_sync)
    input logic uart_cts,                   //serial line from the PC (asynchronous)
    input logic uart_rxd,                   //flow control from the PC (asynchronous)

    output logic cts_s,                     //uart_rxd, synchronized to clk
    output logic rxd_s                      //uart_cts, synchronized to clk 
);

//reset value 1: the uart line is idle high, and cts = 1 means "PC not ready",
//so nothing is received or sent until the lines were really sampled
    logic [1:0] rxd_ff;
    logic [1:0] cts_ff;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rxd_ff <= 2'b11;
            cts_ff <= 2'b11;
        end
        else begin
            rxd_ff <= {rxd_ff[0], uart_rxd};
            cts_ff <= {cts_ff[0], uart_cts};
        end
    end

    assign rxd_s = rxd_ff[1];
    assign cts_s = cts_ff[1];

endmodule
