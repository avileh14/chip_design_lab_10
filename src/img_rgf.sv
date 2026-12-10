`timescale 1ns/1ps

//IMG RGF - image register file
//0x0000 IMG_STATUS (RO):[9:0] height  [19:10] width  [20] ready
//0x0004 IMG_TX_MON (RO + R0C):[9:0] row  [19:10] col (RO)  [20] complete  [21] error 
//0x0008 IMG_CTRL (RW):[0] start (self-clearing, reads 0)
module img_rgf 
        import pkg_rgf::*;
        import pkg_sys::*;
(
    input logic clk,
    input logic rst_n,
    input logic img_idle,                   //from sequencer: 1 = idle, shown as IMG_STATUS.ready
    input logic [IMG_DIM_W-1:0] img_row,    //from sequencer: row of the pixel being sent
    input logic [IMG_DIM_W-1:0] img_col,    //from sequencer: column of the pixel being sent
    input logic img_complete,               //from sequencer, 1-cycle pulse: last pixel message was sent
    input logic img_error,                  //from sequencer, 1-cycle pulse: image transfer error

    output logic start_img,                 //to sequencer, 1-cycle pulse: start a new image read                
    rgf_bus_if.rw_r0c_slave bus             //interface with addr_xbar
);

    img_status_reg_t img_status_reg;
    img_tx_mon_reg_t img_tx_mon_reg;
    img_ctrl_reg_t img_ctrl_reg;
    logic complete_q, error_q;                  
    logic img_status_sel, img_tx_mon_sel, img_ctrl_sel;
    logic mon_rd;
    logic start_ok;

    assign start_img = img_ctrl_reg.start_q;

//address decoder
    always_comb begin : reg_addr_dec
        img_status_sel = '0;
        img_tx_mon_sel = '0;
        img_ctrl_sel   = '0;
        unique case (bus.addr)
            IMG_STATUS: img_status_sel = '1;
            IMG_TX_MON: img_tx_mon_sel = '1; 
            IMG_CTRL: img_ctrl_sel = '1;
            default: ; 
        endcase
    end

    assign mon_rd = bus.rd_en && img_tx_mon_sel;

//register values as the PC reads them
    assign img_status_reg = '{ready: img_idle, width: IMG_WIDTH_VAL, height: IMG_HEIGHT_VAL};
    assign img_tx_mon_reg = '{error_q: error_q, complete_q: complete_q, col: img_col, row: img_row};

//read mux
    always_comb begin : reg_read
        bus.rdata = '0;
        if (!bus.wr_en) begin
            unique case (1'b1)
                img_status_sel: bus.rdata = DATA_W'(img_status_reg);
                img_tx_mon_sel: bus.rdata = DATA_W'(img_tx_mon_reg);
                img_ctrl_sel: bus.rdata = '0;   //starts read at 0
                default: ;
            endcase
        end
    end

//IMG_CTRL - start is accepted only when complete and error are both cleared,
//and clears itself one clock after it was set (the sequencer also checks that it is idle)
    assign start_ok = !complete_q && !error_q;

    always_ff @(posedge clk or negedge rst_n) begin : img_ctrl_wr
        if (!rst_n) begin
            img_ctrl_reg <= '0;
        end
        else if (bus.wr_en && img_ctrl_sel) begin
            img_ctrl_reg.start_q <= bus.wdata[0] && start_ok;
        end
        else begin
            img_ctrl_reg.start_q <= 1'b0;
        end
    end

//img_tx_mon
    always_ff @(posedge clk or negedge rst_n) begin : img_tx_mon_wr
        if (!rst_n) begin
            complete_q <= 1'b0;
            error_q <= 1'b0;
        end
        else begin
            complete_q <= (complete_q && !mon_rd) || img_complete;
            error_q <= (error_q && !mon_rd) || img_error;
        end
    end

    endmodule


