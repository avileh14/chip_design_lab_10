`timescale 1ns/1ps
//FIFO RGF - async FIFO register file (Lab 10, FIFO_DEPTH = 16)
//0x000C FIFO_CFG    (RW)       : [3:0] almost_full_thr  [7:4] almost_empty_thr
//0x0010 FIFO_STATUS (RO + R0C) : [4:0] level  [5] full  [6] empty  [7] almost_full
//                                [8] almost_empty (RO)  [9] overflow  [10] underflow
//
//Clock domains: the register bus and FIFO_CFG / FIFO_STATUS run on clk (the FIFO read side).
//  clk_ROM is the FIFO write side, rst_ROM_n is its reset.
//From the async FIFO to clk:
//  read side  (no sync needed) : rd_level, empty, underflow
//  write side (synchronized)   : full, almost_full, almost_empty - 2-FF (sync_ndff)
//                                overflow                        - pulse_sync (clk_ROM -> clk)
//From clk to the FIFO write side (clk_ROM):
//  almost_full_thr / almost_empty_thr - mux synchronizer (multi-bit, quasi-static):
//  a FIFO_CFG write (cfg_wr) goes through pulse_sync -> thr_load_rom, which loads the stable
//  *_thr_q values into the clk_ROM copies (*_thr_rom_q) used by the FIFO.
//  The PC reads back the clk-side copies (*_thr_q).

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
    logic [FIFO_THR_W-1:0] almost_full_thr_rom_q;    // clk_ROM side - copy used by the FIFO
    logic [FIFO_THR_W-1:0] almost_empty_thr_rom_q;
    logic thr_load_rom;             // 1-cycle pulse on clk_ROM: load the new thresholds
    logic overflow_q, underflow_q;           
    logic fifo_cfg_sel, fifo_status_sel;
    logic status_rd;
    logic cfg_wr;
    logic fifo_full_sync;
    logic almost_full_sync;
    logic almost_empty_sync;
    logic overflow_sync;

    assign fifo_bus.almost_full_threshold  = almost_full_thr_rom_q;
    assign fifo_bus.almost_empty_threshold = almost_empty_thr_rom_q;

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
    assign cfg_wr    = bus.wr_en && fifo_cfg_sel;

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
    pulse_sync overflow_pulse_sync(
        .clk_src(clk_ROM), .clk_dest(clk),
        .rst_src_n(rst_ROM_n), .rst_dest_n(rst_n),
        .d(fifo_bus.overflow), .q(overflow_sync)
    );

//pulse sync - "new thresholds" strobe, clk -> clk_ROM 
    pulse_sync thr_pulse_sync(
        .clk_src(clk), .clk_dest(clk_ROM),
        .rst_src_n(rst_n), .rst_dest_n(rst_ROM_n),
        .d(cfg_wr), .q(thr_load_rom)
    ); 

//ROM side: load the new thresholds into the FIFO
    always_ff @(posedge clk_ROM or negedge rst_ROM_n) begin: thr_load_rom_reg
        if(!rst_ROM_n) begin
            almost_full_thr_rom_q <= FIFO_AF_THR_RST;
            almost_empty_thr_rom_q <= FIFO_AE_THR_RST;
        end
        else if(thr_load_rom) begin
            almost_full_thr_rom_q <= almost_full_thr_q;
            almost_empty_thr_rom_q <= almost_empty_thr_q;
        end
    end

//FIFO_CFG
    always_ff @(posedge clk or negedge rst_n) begin: fifo_cfg_wr
        if(!rst_n) begin
            almost_full_thr_q <= FIFO_AF_THR_RST;
            almost_empty_thr_q <= FIFO_AE_THR_RST;
        end
        else if(cfg_wr) begin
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





