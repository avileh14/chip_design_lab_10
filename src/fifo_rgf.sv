`timescale 1ns/1ps
//FIFO RGF - async FIFO register file (Lab 9, FIFO_DEPTH = 16)
//0x000C FIFO_CFG    (RW)       : [3:0] almost_full_thr  [7:4] almost_empty_thr
//0x0010 FIFO_STATUS (RO + R0C) : [4:0] level  [5] full  [6] empty  [7] almost_full
//                                [8] almost_empty (RO)  [9] overflow  [10] underflow
//
//Clock domains: fifo_rgf runs on clk (the FIFO read side). From the async FIFO:
//  read side  (no sync needed) : rd_level, empty, underflow
//  write side (synchronized)   : full, almost_full, almost_empty - 2-FF (sync_ndff)
//                                overflow                        - pulse synchronizer
//TODO (next lab, two clocks): the thresholds almost_full_thr / almost_empty_thr go from clk
//  to the FIFO write side (clk_ROM) without a synchronizer. They are multi-bit and change rarely,
//  so they need a mux synchronizer (a 2-FF "new value" flag, then load the whole value on clk_ROM),
//  and the clk_ROM side needs its own reset. In Lab 9 clk_ROM = clk, so this is not a bug yet.

module fifo_rgf 
    import pkg_rgf::*;
(
    input logic clk, clk_ROM,              
    input logic rst_n,                      //clk reset
    input logic rst_ROM_n,                  //clk_ROM reset (source side of the overflow pulse synchronizer)
    
    fifo_if.fifo_rgf fifo_bus,              //interacts with the FIFO
    rgf_bus_if.rw_r0c_slave bus             //interface with addr_xbar
);    

    fifo_cfg_reg_t fifo_cfg_reg;            //FIFO_CFG as the PC reads it
    fifo_cfg_reg_t fifo_cfg_wdata;          //bus.wdata split into the FIFO_CFG fields
    fifo_status_reg_t fifo_status_reg;      //FIFO_STATUS as the PC reads it
    logic [FIFO_THR_W-1:0] almost_full_thr_q;
    logic [FIFO_THR_W-1:0] almost_empty_thr_q;
    logic overflow_q, underflow_q;           
    logic fifo_cfg_sel, fifo_status_sel;
    logic status_rd;
    logic fifo_full_sync;
    logic almost_full_sync;
    logic almost_empty_sync;
    logic overflow_sync;

    assign fifo_bus.almost_full_threshold  = almost_full_thr_q;
    assign fifo_bus.almost_empty_threshold = almost_empty_thr_q;

//address decoder
    always_comb begin: reg_addr_dec
        fifo_cfg_sel = '0;
        fifo_status_sel = '0;
        unique case (bus.addr)
            FIFO_CFG: fifo_cfg_sel = '1;
            FIFO_STATUS: fifo_status_sel = '1;
            default: ;
        endcase    
    end

    assign status_rd = bus.rd_en && fifo_status_sel;

//register values as the PC reads them (rsvd bits read 0) 
    assign fifo_cfg_reg = '{rsvd: '0, almost_empty_thr: almost_empty_thr_q,
                            almost_full_thr: almost_full_thr_q};

    assign fifo_status_reg = '{rsvd: '0, underflow_q: underflow_q, overflow_q: overflow_q,
                               almost_empty: almost_empty_sync, almost_full: almost_full_sync,
                               empty: fifo_bus.empty, full: fifo_full_sync, level: fifo_bus.rd_level};

    assign fifo_cfg_wdata = fifo_cfg_reg_t'(bus.wdata);

//read mux
    always_comb begin: reg_read
        bus.rdata = '0;
        if(!bus.wr_en) begin
            unique case (1'b1)
                fifo_cfg_sel: bus.rdata = fifo_cfg_reg;
                fifo_status_sel: bus.rdata = fifo_status_reg;
                default: ;
            endcase
        end
    end

//2FF sync - for full, almost_full and almost_empty (computed on the FIFO write side)
    sync_ndff full_2ff_sync (
        .clk(clk), .rst_n(rst_n), 
        .d(fifo_bus.full), .q(fifo_full_sync)
    );

    sync_ndff almost_full_2ff_sync(
        .clk(clk), .rst_n(rst_n), 
        .d(fifo_bus.almost_full), .q(almost_full_sync)
    );

    sync_ndff almost_empty_2ff_sync(
        .clk(clk), .rst_n(rst_n),
        .d(fifo_bus.almost_empty), .q(almost_empty_sync)
    );

//pulse sync - for the overflow signal
    pulse_sync ocerflow_pulse_sync(
        .clk_src(clk_ROM), .clk_dest(clk),
        .rst_src_n(rst_ROM_n), .rst_dest_n(rst_n),
        .d(fifo_bus.overflow), .q(overflow_sync)
    );


//FIFO_CFG
    always_ff @(posedge clk or negedge rst_n) begin: fifo_cfg_wr
        if(!rst_n) begin
            almost_full_thr_q <= FIFO_AF_THR_RST;
            almost_empty_thr_q <= FIFO_AE_THR_RST;
        end
        else if(bus.wr_en && fifo_cfg_sel) begin
            almost_full_thr_q <= fifo_cfg_wdata.almost_full_thr;
            almost_empty_thr_q <= fifo_cfg_wdata.almost_empty_thr;
        end
    end

//FIFO_STATUS
    always_ff @(posedge clk or negedge rst_n) begin: fifo_status_wr 
        if(!rst_n) begin
            overflow_q  <= 1'b0;
            underflow_q <= 1'b0;
        end
        else begin
            overflow_q  <= (overflow_q  && !status_rd) || overflow_sync;
            underflow_q <= (underflow_q && !status_rd) || fifo_bus.underflow;
        end    
    end

endmodule





