`timescale 1ns/1ps

package pkg_rgf;

//general parameters
  parameter int ADDR_W = 24;
  parameter int DATA_W = 32;

//addr_xbar parameters
  parameter int N_RGF = 4;
  typedef enum int {
      IMG_IDX = 0,
      FIFO_IDX = 1,
      CNT_IDX = 2,
      SYS_IDX = 3
      } rgf_idx_t;

//img_rgf parameters
    import pkg_sys::IMG_DIM_W;      //row/col/height/width field width: 10 bits (defined once, in pkg_sys)

//img_rgf register types
  typedef struct packed {
    logic ready;                    //[20] 1 = sequencer idle, a new image read can start
    logic [IMG_DIM_W-1:0] width;    //[19:10] image width  (constant)
    logic [IMG_DIM_W-1:0] height;   //[9:0] image height (constant)
  } img_status_reg_t;

  typedef struct packed {
    logic error_q;                  //[21] image transfer error (sticky, R0C)
    logic complete_q;               //[20] image transfer complete (sticky, R0C)
    logic [IMG_DIM_W-1:0] col;      //[19:10] column of the pixel being sent (RO)
    logic [IMG_DIM_W-1:0] row;      //[9:0] row of the pixel being sent (RO)
  } img_tx_mon_reg_t;

  typedef struct packed {
    logic start_q;                  //[0] start image read, self-clearing (reads 0)
  } img_ctrl_reg_t;

//img_rgf constant values
  parameter logic [IMG_DIM_W-1:0] IMG_HEIGHT_VAL = IMG_DIM_W'(pkg_sys::IMG_HEIGHT); //10'h100
  parameter logic [IMG_DIM_W-1:0] IMG_WIDTH_VAL = IMG_DIM_W'(pkg_sys::IMG_WIDTH);   //10'h100

//fifo_rgf parameters
  parameter int FIFO_THR_W = $clog2(pkg_sys::FIFO_DEPTH);      //threshold field width
  parameter int FIFO_LVL_W = $clog2(pkg_sys::FIFO_DEPTH) + 1;  //level field width (0..FIFO_DEPTH)

//fifo_rgf register types (full 32-bit layout, rsvd bits read 0). bit numbers are for FIFO_DEPTH = 16
  typedef struct packed {
    logic [DATA_W-2*FIFO_THR_W-1:0] rsvd;     //[31:8]
    logic [FIFO_THR_W-1:0] almost_empty_thr;  //[7:4]
    logic [FIFO_THR_W-1:0] almost_full_thr;   //[3:0]
  } fifo_cfg_reg_t;

  typedef struct packed {
    logic [DATA_W-FIFO_LVL_W-7:0] rsvd;       //[31:11]
    logic underflow_q;                        //[10] pop while empty (sticky, R0C)
    logic overflow_q;                         //[9] push while full (sticky, R0C)
    logic almost_empty;                       //[8]
    logic almost_full;                        //[7]
    logic empty;                              //[6]
    logic full;                               //[5]
    logic [FIFO_LVL_W-1:0] level;             //[4:0] pixels stored in the FIFO
  } fifo_status_reg_t;

//fifo_rgf reset values
  parameter logic [FIFO_THR_W-1:0] FIFO_AF_THR_RST = FIFO_THR_W'(8);  //almost_full 8 + overshoot (<= 5 pixels) fits in FIFO_DEPTH = 16
  parameter logic [FIFO_THR_W-1:0] FIFO_AE_THR_RST = FIFO_THR_W'(2);


//sys_rgf register types
  parameter int SYS_CTRL_DATA_W   = 2;
  parameter int SYS_STATUS_DATA_W = 2;

  typedef struct packed {
    logic enable_q;             //[1] sequencer enable (ROM read + image transmit)
    logic sw_rst_q;             //[0] SW reset, self-clearing (reads 0)
  } sys_ctrl_reg_t;

  typedef struct packed {
    logic ro_wr_err_q;          //[1] write to a read-only register 
    logic invalid_addr_err_q;   //[0] access to an unmapped address
  } sys_status_reg_t;

//sys_rgf reset values
  parameter sys_ctrl_reg_t     SYS_CTRL_RST    = '{enable_q: 1'b1, sw_rst_q: 1'b0};
  parameter sys_status_reg_t   SYS_STATUS_RST  = '{ro_wr_err_q: 1'b0, invalid_addr_err_q: 1'b0};
  parameter logic [DATA_W-1:0] SYS_VERSION_VAL = 32'h000A_0001;   //[31:16] lab 10, [15:0] revision 1
  
  typedef enum logic [ADDR_W-1:0] {
                IMG_STATUS    = 'h0000,
                IMG_TX_MON    = 'h0004,
                IMG_CTRL      = 'h0008,
                FIFO_CFG      = 'h000C,
                FIFO_STATUS   = 'h0010,
                PARSE_ERR_CNT = 'h0014,
                RX_PKT_CNT    = 'h0018,
                TX_PKT_CNT    = 'h001C,
                COLOR_MSG_CNT = 'h0020,
                CFG_MSG_CNT   = 'h0024,
                PARITY_ERR_CNT= 'h0028,
                SYS_CTRL      = 'h002C,
                SYS_STATUS    = 'h0030,
                SYS_VERSION   = 'h0034
  } regs_addr_t;

endpackage

