`timescale 1ns/1ps
// CNT RGF - counters register file (all read only)
// 0x0018 RX_PKT_CNT    : [31:0] valid RX packets received (all message types)
// 0x001C TX_PKT_CNT    : [31:0] TX messages transmitted (RGF read responses and image pixel messages)
// 0x0014 PARSE_ERR_CNT : [31:0] invalid RX messages (parse errors)
// 0x0020 COLOR_MSG_CNT : [31:0] valid RX packets that were colour messages
// 0x0024 CFG_MSG_CNT   : [31:0] valid RX packets that were config messages (write / read commands)
// 0x0028 PARITY_ERR_CNT : [31:0] RX frames dropped for a wrong parity bit (8E1, even parity)

//Clock domain: clk = mux_clk in chip_top. All the inputs come from blocks on the same clock
//(classifier, tx_fsm, RX_fsm), so no synchronizer is needed.

module cnt_rgf     
    import pkg_rgf::*;
(
    input logic clk,
    input logic rst_n,
    input logic rx_pkt, color_msg, cfg_msg,  // from classifier
    input logic tx_pkt,                      // from tx_fms
    input logic parse_err,                   // from classifier, 1-cycle pulse: invalid message
    input logic parity_err,                  // from RX_fsm, 1-cycle pulse: parity bit mismatch
    rgf_bus_if.ro_slave bus                  // interface with addr_xbar
);

logic [DATA_W-1:0] rx_pkt_reg;
logic [DATA_W-1:0] tx_pkt_reg;
logic [DATA_W-1:0] color_msg_reg;
logic [DATA_W-1:0] cfg_msg_reg;
logic [DATA_W-1:0] parse_err_reg;
logic [DATA_W-1:0] parity_err_reg;

always_comb begin : reg_read_dec
    bus.rdata = '0;
    bus.err = '0;
    unique case(bus.addr)
        RX_PKT_CNT    : bus.rdata = rx_pkt_reg;
        TX_PKT_CNT    : bus.rdata = tx_pkt_reg;
        COLOR_MSG_CNT : bus.rdata = color_msg_reg;
        CFG_MSG_CNT   : bus.rdata = cfg_msg_reg;
        PARSE_ERR_CNT : bus.rdata = parse_err_reg;
        PARITY_ERR_CNT: bus.rdata = parity_err_reg;
        default : bus.err = '1;
    endcase
end

always_ff @(posedge clk or negedge rst_n) begin : data_count_and_sort
    if (!rst_n) begin
        rx_pkt_reg <= '0;
        tx_pkt_reg <= '0;
        color_msg_reg <= '0;
        cfg_msg_reg <= '0;
        parse_err_reg <= '0;
        parity_err_reg <= '0;
    end
    else begin
        rx_pkt_reg <= rx_pkt_reg + DATA_W'(rx_pkt);
        tx_pkt_reg <= tx_pkt_reg + DATA_W'(tx_pkt);
        color_msg_reg <= color_msg_reg + DATA_W'(color_msg);
        cfg_msg_reg <= cfg_msg_reg + DATA_W'(cfg_msg);
        parse_err_reg <= parse_err_reg + DATA_W'(parse_err);
        parity_err_reg <= parity_err_reg + DATA_W'(parity_err);
    end
end
endmodule