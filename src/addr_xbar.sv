`timescale 1ns/1ps
// addr_xbar - Address Translation Bar (combinational)
// Master side: seq_xbar_if from the sequencer. Slave side: one rgf_bus_if per RGF.
// rdata / rvalid are valid in the same cycle that the master raises ren.

module addr_xbar 
    import pkg_rgf::*;
(
    seq_xbar_if.slave seq_bus,               //register bus from the sequencer (master)
    
    output logic invalid_addr_evt,          //to sys_rgf
    output logic ro_wr_evt,                 //to sys_rgf

    rgf_bus_if.rw_r0c_master img_bus,       //img_rgf read & write
    rgf_bus_if.rw_r0c_master fifo_bus,      //fifo_rgf read & write
    rgf_bus_if.ro_master cnt_bus,           //cnt_rgf read only
    rgf_bus_if.rw_r0c_master sys_bus        //sys_rgf read & write
);

    logic [N_RGF-1:0] slave_sel;
    logic addr_invalid;
    logic addr_aligned;

    assign addr_aligned = (seq_bus.addr[1:0] == 2'b00);

    //address decoder 
        always_comb begin: slave_sel_dec
            slave_sel = '0;
            addr_invalid = 1'b0;

            if(!addr_aligned)
                addr_invalid = 1'b1;
            else if(seq_bus.addr <= IMG_CTRL) //img_status is address 0  
                slave_sel[IMG_IDX] = 1'b1;
            else if(seq_bus.addr >= FIFO_CFG && seq_bus.addr <= FIFO_STATUS)
                slave_sel[FIFO_IDX] = 1'b1;
            else if (seq_bus.addr >= PARSE_ERR_CNT && seq_bus.addr <= PARITY_ERR_CNT)
                slave_sel[CNT_IDX] = 1'b1;
            else if (seq_bus.addr >= SYS_CTRL && seq_bus.addr <= SYS_VERSION)
                slave_sel[SYS_IDX] = 1'b1;
            else
                addr_invalid = 1'b1;    
        end

    //broadcast from master to all RGF
    assign img_bus.addr = regs_addr_t'(seq_bus.addr);
    assign img_bus.wdata = seq_bus.wdata;
    assign img_bus.wr_en = seq_bus.wen && slave_sel[IMG_IDX];
    assign img_bus.rd_en = seq_bus.ren && slave_sel[IMG_IDX];

    assign fifo_bus.addr = regs_addr_t'(seq_bus.addr);
    assign fifo_bus.wdata = seq_bus.wdata;
    assign fifo_bus.wr_en = seq_bus.wen && slave_sel[FIFO_IDX];
    assign fifo_bus.rd_en = seq_bus.ren && slave_sel[FIFO_IDX];

    assign cnt_bus.addr = regs_addr_t'(seq_bus.addr); //read only - no data and no wr_en

    assign sys_bus.addr  = regs_addr_t'(seq_bus.addr);
    assign sys_bus.wdata = seq_bus.wdata;
    assign sys_bus.wr_en = seq_bus.wen && slave_sel[SYS_IDX];
    assign sys_bus.rd_en = seq_bus.ren && slave_sel[SYS_IDX];

    //read selected rgf to master
    always_comb begin: rdata_mux
        unique case (1'b1)
            slave_sel[IMG_IDX]: seq_bus.rdata = img_bus.rdata;
            slave_sel[FIFO_IDX]: seq_bus.rdata = fifo_bus.rdata;
            slave_sel[CNT_IDX]: seq_bus.rdata = cnt_bus.rdata;
            slave_sel[SYS_IDX]: seq_bus.rdata = sys_bus.rdata;
            default: seq_bus.rdata = '0;             //invalid address reads as 0
        endcase
    end

    //error events
    assign invalid_addr_evt = (seq_bus.wen || seq_bus.ren) && addr_invalid;

    //read-only targets: the whole cnt_rgf, IMG_STATUS (RO), IMG_TX_MON (RO + R0C),
    //FIFO_STATUS (RO + R0C), SYS_STATUS (R0C), SYS_VERSION (RO)
    assign ro_wr_evt = seq_bus.wen && (slave_sel[CNT_IDX] ||
                                      seq_bus.addr == IMG_STATUS ||
                                      seq_bus.addr == IMG_TX_MON ||
                                      seq_bus.addr == FIFO_STATUS ||
                                      seq_bus.addr == SYS_STATUS ||
                                      seq_bus.addr == SYS_VERSION);

    //read response to the sequencer: valid in the same cycle as ren, also for an invalid address
    assign seq_bus.rvalid = seq_bus.ren;


endmodule                              




