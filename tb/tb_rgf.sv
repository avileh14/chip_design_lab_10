`timescale 1ns/1ps

// tb_rgf - self-checking testbench of the register block:
// addr_xbar + img_rgf + fifo_rgf + cnt_rgf + sys_rgf (connected like in chip_top).
// The testbench plays the sequencer (register bus) and the hardware around the RGFs.
// A reference model of the registers runs next to the DUT; every read and every RGF output
// is compared with the model in every clock cycle.
// fifo_rgf reads the FIFO through fifo_bus. The write-side flags reach FIFO_STATUS late:
//   full / almost_full / almost_empty through a 2-FF synchronizer (2 cycles),
//   overflow through a pulse synchronizer (3 cycles).
// Lab 10: the AF / AE thresholds reach the FIFO write side (clk_ROM) through a mux synchronizer,
//   THR_DELAY = 3 cycles after the FIFO_CFG write. The FIFO_CFG read-back is not delayed.
// The model delays the same flags and thresholds by the same number of cycles.
// In this testbench clk_ROM = clk: the delays are checked, not two real clock domains.
// cnt_rgf: PARSE_ERR_CNT (0x014, from the classifier parse_err pulse) and
//   Lab 10 PARITY_ERR_CNT (0x028, from the RX_fsm byte_err pulse: a frame dropped for a wrong parity bit).
// Lab 10 address map: PARITY_ERR_CNT is added after CFG_MSG_CNT, so SYS_CTRL / SYS_STATUS / SYS_VERSION
//   move to 0x02C / 0x030 / 0x034.

module tb_rgf;
    import pkg_rgf::*;
    import pkg_sys::*;

    localparam int CLK_PERIOD = 10;                 // 100 MHz
    localparam int N_RANDOM = 3000;                 //clock cyckes of the random test
    localparam int TIMEOUT_CYCLES = 100_000;

    logic clk = 0;
    logic rst_n = 0;

//register bus: what the sequencer drives into addr_xbar
    logic wen = 0;
    logic ren = 0;
    logic [ADDR_W-1:0] addr = 0;
    logic [DATA_W-1:0] wdata = '0;
    logic [DATA_W-1:0] rdata;
    logic rvalid;

//hardware side: inputs of the RGFs
    logic img_idle = 1;
    logic [IMG_DIM_W-1:0] img_row = '0;
    logic [IMG_DIM_W-1:0] img_col = '0;
    logic img_complete = 0;
    logic img_error = 0;
    logic [FIFO_LVL_W-1:0] fifo_level = '0;
    logic fifo_full = 0;
    logic fifo_empty = 1;
    logic fifo_almost_full = 0;
    logic fifo_almost_empty = 1;
    logic fifo_overflow = 0;
    logic fifo_underflow = 0;
    logic rx_pkt = 0;
    logic color_msg = 0;
    logic cfg_msg = 0;
    logic tx_pkt = 0;
    logic parse_err = 0;                 //classifier: invalid message
    logic parity_err = 0;                //Lab 10: 1-cycle pulse from RX_fsm: a frame dropped for a wrong parity bit

///outputs of the RGFs
    logic start_img;                    //IMG_CTRL.start pulse
    logic sw_rst;                       //SYS_CTRL.sw_rst pulse
    logic enable;                       //SYS_CTRL.enable
    logic [FIFO_THR_W-1:0] af_thr;      //FIFO_CFG.almost_full_thr
    logic [FIFO_THR_W-1:0] ae_thr;      //FIFO_CFG.almost_empty_thr

//design interfaces
    seq_xbar_if xbar_bus ();
    rgf_bus_if img_rgf_bus ();
    rgf_bus_if fifo_rgf_bus ();
    rgf_bus_if cnt_rgf_bus ();
    rgf_bus_if sys_rgf_bus ();
    fifo_if fifo_bus ();
    logic invalid_addr_evt, ro_wr_evt;

    assign xbar_bus.wen = wen;
    assign xbar_bus.ren = ren;
    assign xbar_bus.addr = addr;
    assign xbar_bus.wdata = wdata;
    assign rdata = xbar_bus.rdata;
    assign rvalid = xbar_bus.rvalid;
    assign af_thr = fifo_bus.almost_full_threshold;
    assign ae_thr = fifo_bus.almost_empty_threshold;

//the TB plays the async FIFO: its flags go to fifo_rgf through fifo_bus
    assign fifo_bus.rd_level     = fifo_level;
    assign fifo_bus.full         = fifo_full;
    assign fifo_bus.empty        = fifo_empty;
    assign fifo_bus.almost_full  = fifo_almost_full;
    assign fifo_bus.almost_empty = fifo_almost_empty;
    assign fifo_bus.overflow     = fifo_overflow;
    assign fifo_bus.underflow    = fifo_underflow;

//DUT
    addr_xbar u_addr_xbar (
        .seq_bus (xbar_bus),
        .invalid_addr_evt (invalid_addr_evt),
        .ro_wr_evt (ro_wr_evt),
        .img_bus (img_rgf_bus),
        .fifo_bus (fifo_rgf_bus),
        .cnt_bus (cnt_rgf_bus),
        .sys_bus (sys_rgf_bus)
    );

    img_rgf u_img_rgf (
        .clk (clk),
        .rst_n (rst_n),
        .img_idle (img_idle),
        .img_row (img_row),
        .img_col (img_col),
        .img_complete (img_complete),
        .img_error (img_error),
        .start_img (start_img),
        .bus (img_rgf_bus)
    );

    fifo_rgf u_fifo_rgf (
        .clk (clk),
        .clk_ROM(clk),
        .rst_n (rst_n),
        .rst_ROM_n (rst_n),
        .fifo_bus (fifo_bus),
        .bus (fifo_rgf_bus)
    );

    cnt_rgf u_cnt_rgf (
        .clk (clk),
        .rst_n (rst_n),
        .rx_pkt (rx_pkt),
        .color_msg (color_msg),
        .cfg_msg (cfg_msg),
        .tx_pkt (tx_pkt),
        .parse_err (parse_err),
        .parity_err (parity_err),
        .bus (cnt_rgf_bus)
    );

    sys_rgf u_sys_rgf (
        .clk (clk),
        .rst_n (rst_n),              
        .invalid_addr_evt (invalid_addr_evt),
        .ro_wr_evt (ro_wr_evt),
        .sw_rst (sw_rst),
        .enable (enable),
        .bus (sys_rgf_bus)
    );

//clock
    always #(CLK_PERIOD/2) clk = ~clk;

    int sim_cycles = 0;

    always @(posedge clk) begin : clock_timeout
        sim_cycles <= sim_cycles + 1;
        if (sim_cycles == TIMEOUT_CYCLES)
            $fatal(1, "[%0t] TIMEOUT: the test did not finish in %0d cycles", $time, TIMEOUT_CYCLES);
    end

//reference model: one variable per register flop of the DUT, updated with the same rules as the RGFs.

    logic m_complete, m_error;                          //IMG_TX_MON 
    logic m_start;                                      //IMG_CTRL.start (self-clearing)
    logic [FIFO_THR_W-1:0] m_af_thr, m_ae_thr;          // FIFO_CFG
    localparam int THR_DELAY = 3;  //the number of cycles it takes for the new thresholds to reach the FIFO
    logic [THR_DELAY-1:0] m_ld_pipe;                    //FIFO_CFG write strobe, delayed like the pulse_sync in fifo_rgf
    logic [FIFO_THR_W-1:0] m_af_rom, m_ae_rom;          //thresholds as the FIFO sees them (clk_ROM copy)
    logic m_overflow, m_underflow;                      //FIFO_STATUS 
    logic [DATA_W-1:0] m_rx_cnt, m_tx_cnt, m_color_cnt, m_cfg_cnt, m_parse_cnt, m_parity_cnt;  //cnt_rgf
    //write-side FIFO flags as fifo_rgf sees them, after its synchronizers
    logic [1:0] m_full_s, m_af_s, m_ae_s;               //2-FF: [1] is the value FIFO_STATUS shows
    logic [2:0] m_ovf_s;                                //pulse sync: [2] is overflow 3 cycles ago
    logic m_enable, m_sw_rst;                           //SYS_CTRL
    logic m_invalid_err, m_ro_wr_err;                   //SYS_STATUS 

    // address decoding of the current access
    logic mapped;                               //addr is one of the 14 registers
    logic read_only;                            //addr is a read-only register
    logic invalid_evt, ro_wr_evt_m;             //error events of this access
    logic mon_rd, fifo_rd, sys_rd;              //a read that clears sticky flags

    always_comb begin : access_decode
        mapped = (addr[1:0] == 2'b00) && (addr <= SYS_VERSION);        // 0x000..0x034, no hole
        case (addr)
            IMG_STATUS, IMG_TX_MON, FIFO_STATUS, PARSE_ERR_CNT, RX_PKT_CNT, TX_PKT_CNT,
            COLOR_MSG_CNT, CFG_MSG_CNT, PARITY_ERR_CNT, SYS_STATUS, SYS_VERSION : read_only = 1;
            default : read_only = 0;
        endcase
        invalid_evt = (wen || ren) && !mapped;
        ro_wr_evt_m = wen && mapped && read_only;
        mon_rd  = ren && (addr == IMG_TX_MON);
        fifo_rd = ren && (addr == FIFO_STATUS);
        sys_rd  = ren && (addr == SYS_STATUS);
    end

    always @(posedge clk or negedge rst_n) begin : ref_model
        if (!rst_n) begin
            m_complete <= 0;  m_error <= 0;  m_start <= 0;
            m_af_thr <= FIFO_AF_THR_RST;
            m_ae_thr <= FIFO_AE_THR_RST;
            m_ld_pipe <= '0;
            m_af_rom  <= FIFO_AF_THR_RST;
            m_ae_rom  <= FIFO_AE_THR_RST;
            m_overflow <= 0;  m_underflow <= 0;
            m_rx_cnt <= '0;  m_tx_cnt <= '0;  m_color_cnt <= '0;  m_cfg_cnt <= '0;  m_parse_cnt <= '0; m_parity_cnt <= '0;
            m_full_s <= '0;  m_af_s <= '0;  m_ae_s <= '0;  m_ovf_s <= '0;   // the synchronizers reset to 0
            m_enable <= 1;  m_sw_rst <= 0;
            m_invalid_err <= 0;  m_ro_wr_err <= 0;
        end
        else begin
            //img_rgf: start is accepted only when complete and error are both 0
            if (wen && addr == IMG_CTRL) m_start <= wdata[0] && !m_complete && !m_error;
            else                         m_start <= 0;
            m_complete <= (m_complete && !mon_rd) || img_complete;  // a new event wins over the clear
            m_error    <= (m_error    && !mon_rd) || img_error;

            //fifo_rgf
            if (wen && addr == FIFO_CFG) begin
                m_af_thr <= wdata[FIFO_THR_W-1:0];
                m_ae_thr <= wdata[2*FIFO_THR_W-1:FIFO_THR_W];
            end
            m_full_s <= {m_full_s[0], fifo_full};
            m_af_s   <= {m_af_s[0],   fifo_almost_full};
            m_ae_s   <= {m_ae_s[0],   fifo_almost_empty};
            //mux sync model: the write strobe is delayed THR_DELAY cycles, then the copy is loaded with the
            //thresholds of that moment (a 2nd write inside the window wins, like in fifo_rgf)
            m_ld_pipe <= {m_ld_pipe[THR_DELAY-2:0], (wen && addr == FIFO_CFG)};
            if (m_ld_pipe[THR_DELAY-1]) begin
                m_af_rom <= m_af_thr;
                m_ae_rom <= m_ae_thr;
            end
            m_ovf_s  <= {m_ovf_s[1:0], fifo_overflow};
            m_overflow  <= (m_overflow  && !fifo_rd) || m_ovf_s[2];     // overflow comes through the pulse sync
            m_underflow <= (m_underflow && !fifo_rd) || fifo_underflow; // underflow is a read-side flag: direct

            //cnt_rgf
            m_rx_cnt    <= m_rx_cnt    + DATA_W'(rx_pkt);
            m_tx_cnt    <= m_tx_cnt    + DATA_W'(tx_pkt);
            m_color_cnt <= m_color_cnt + DATA_W'(color_msg);
            m_cfg_cnt   <= m_cfg_cnt   + DATA_W'(cfg_msg);
            m_parse_cnt <= m_parse_cnt + DATA_W'(parse_err);
            m_parity_cnt <= m_parity_cnt + DATA_W'(parity_err);

            //sys_rgf: sw_rst clears itself after one cycle
            if (wen && addr == SYS_CTRL) begin
                m_sw_rst <= wdata[0];
                m_enable <= wdata[1];
            end
            else begin
                m_sw_rst <= 0;
            end
            m_invalid_err <= (m_invalid_err && !sys_rd) || invalid_evt;
            m_ro_wr_err   <= (m_ro_wr_err   && !sys_rd) || ro_wr_evt_m;
        end
    end

    //what a read of addr must return in this cycle
    logic [DATA_W-1:0] exp_rdata;

    always_comb begin : expected_read_data
        case (addr)
            IMG_STATUS    : exp_rdata = DATA_W'({img_idle, IMG_WIDTH_VAL, IMG_HEIGHT_VAL});
            IMG_TX_MON    : exp_rdata = DATA_W'({m_error, m_complete, img_col, img_row});
            FIFO_CFG      : exp_rdata = DATA_W'({m_ae_thr, m_af_thr});
            FIFO_STATUS   : exp_rdata = DATA_W'({m_underflow, m_overflow, m_ae_s[1], m_af_s[1],
                                                 fifo_empty, m_full_s[1], fifo_level});
            PARSE_ERR_CNT : exp_rdata = m_parse_cnt;
            RX_PKT_CNT    : exp_rdata = m_rx_cnt;
            TX_PKT_CNT    : exp_rdata = m_tx_cnt;
            COLOR_MSG_CNT : exp_rdata = m_color_cnt;
            CFG_MSG_CNT   : exp_rdata = m_cfg_cnt;
            PARITY_ERR_CNT: exp_rdata = m_parity_cnt;
            SYS_CTRL      : exp_rdata = DATA_W'({m_enable, 1'b0});      // sw_rst always reads 0
            SYS_STATUS    : exp_rdata = DATA_W'({m_ro_wr_err, m_invalid_err});
            SYS_VERSION   : exp_rdata = SYS_VERSION_VAL;
            default       : exp_rdata = '0;                             // IMG_CTRL and unmapped addresses read 0
        endcase
    end


//checkers

    int n_errors  = 0;
    int n_checked = 0;                                                  //bus accesses that were checked

    always @(posedge clk) begin : check_read_data
        if (rst_n && ren) begin
            if (rdata !== exp_rdata) begin
                $error("[%0t] read addr 0x%06h: data 0x%08h, expected 0x%08h", $time, addr, rdata, exp_rdata);
                n_errors++;
            end
        end
        if (rst_n && (wen || ren)) n_checked++;
    end

    always @(posedge clk) begin : check_rgf_outputs
        if (rst_n) begin
            if (rvalid !== ren) begin
                $error("[%0t] rvalid = %0b, ren = %0b", $time, rvalid, ren);
                n_errors++;
            end
            if (start_img !== m_start) begin
                $error("[%0t] start_img = %0b, expected %0b", $time, start_img, m_start);
                n_errors++;
            end
            if (sw_rst !== m_sw_rst) begin
                $error("[%0t] sw_rst = %0b, expected %0b", $time, sw_rst, m_sw_rst);
                n_errors++;
            end
            if (enable !== m_enable) begin
                $error("[%0t] enable = %0b, expected %0b", $time, enable, m_enable);
                n_errors++;
            end
            if (af_thr !== m_af_rom || ae_thr !== m_ae_rom) begin
                $error("[%0t] thresholds af = %0d ae = %0d, expected af = %0d ae = %0d",
                       $time, af_thr, ae_thr, m_af_rom, m_ae_rom);
                n_errors++;
            end
        end
    end

    //statistics: which situations of the test plan were reached
    int n_reads = 0, n_writes = 0;
    int n_bad_addr = 0, n_ro_wr = 0;
    int n_r0c_clear = 0;                        
    int n_set_wins = 0;                         //a new event in the same cycle as the clearing read
    int n_start_ok = 0, n_start_blocked = 0;
    int n_sw_rst = 0;
    int n_b2b = 0;                              //accesses in two cycles in a row
    logic prev_access = 0;

    always @(posedge clk) begin : situations_monitor
        if (rst_n) begin
            if (ren) n_reads++;
            if (wen) n_writes++;
            if (invalid_evt) n_bad_addr++;
            if (ro_wr_evt_m) n_ro_wr++;
            if ((mon_rd && (m_complete || m_error)) || (fifo_rd && (m_overflow || m_underflow)) ||
                (sys_rd && (m_invalid_err || m_ro_wr_err))) n_r0c_clear++;
            if ((mon_rd && (img_complete || img_error)) ||
                (fifo_rd && (m_ovf_s[2] || fifo_underflow))) n_set_wins++;
            if (wen && addr == IMG_CTRL && wdata[0]) begin
                if (!m_complete && !m_error) n_start_ok++;
                else                         n_start_blocked++;
            end
            if (wen && addr == SYS_CTRL && wdata[0]) n_sw_rst++;
            if ((wen || ren) && prev_access) n_b2b++;
            prev_access <= wen || ren;
        end
    end

//initial functions and tasks
    int n_sent = 0;                             // bus accesses that were sent
    logic all_reached;                          // every situation of the test plan happened at least once

    //every mapped register address (same order as regs_addr_t in pkg_rgf)
    regs_addr_t all_regs [14] = '{IMG_STATUS, IMG_TX_MON, IMG_CTRL, FIFO_CFG, FIFO_STATUS, PARSE_ERR_CNT,
                                  RX_PKT_CNT, TX_PKT_CNT, COLOR_MSG_CNT, CFG_MSG_CNT, PARITY_ERR_CNT,
                                  SYS_CTRL, SYS_STATUS, SYS_VERSION};

    //result of one test step: pass if no checker reported an error since the previous step
    int err0 = 0;                               // n_errors at the start of the current step
    int chk0 = 0;                               // n_checked at the start of the current step

    task automatic step_result (input string name);
        if (n_errors == err0)
            $display("  pass  %s (%0d accesses checked)", name, n_checked - chk0);
        else
            $display("  FAIL  %s (%0d errors in %0d accesses)", name, n_errors - err0, n_checked - chk0);
        err0 = n_errors;
        chk0 = n_checked;
    endtask

    task automatic reset ();
        rst_n = 0;
        repeat (2) @(posedge clk);
        @(negedge clk);
        rst_n = 1;
    endtask

    //n clock cycles with no access
    task automatic idle (input int n = 1);
        repeat (n) @(negedge clk);
    endtask

    //one access = one clock cycle, falling edge to falling edge.
    //two calls in a row give back-to-back accesses (no idle cycle between them).
    task automatic bus_write (input logic [ADDR_W-1:0] a, input logic [DATA_W-1:0] d);
        addr = a;  wdata = d;  wen = 1;  ren = 0;
        n_sent++;
        @(negedge clk);
        wen = 0;
    endtask

    task automatic bus_read (input logic [ADDR_W-1:0] a);
        addr = a;  ren = 1;  wen = 0;
        n_sent++;
        @(negedge clk);
        ren = 0;
    endtask

    //access followed by one idle cycle
    task automatic wr (input logic [ADDR_W-1:0] a, input logic [DATA_W-1:0] d);
        bus_write(a, d);
        idle();
    endtask

    task automatic rd (input logic [ADDR_W-1:0] a);
        bus_read(a);
        idle();
    endtask

    task automatic read_all ();
        foreach (all_regs[i]) rd(all_regs[i]);
    endtask

    //write to a read-only register, then read SYS_STATUS (ro_wr_err must be set by this write)
    task automatic wr_ro (input logic [ADDR_W-1:0] a);
        wr(a, '1);
        rd(SYS_STATUS);
    endtask

    //access an illegal address, then read SYS_STATUS (invalid_addr_err must be set by this access)
    task automatic bad_access (input logic write, input logic [ADDR_W-1:0] a);
        if (write) wr(a, '1);
        else       rd(a);
        rd(SYS_STATUS);
    endtask

    //hardware side back to the state after reset: no events, FIFO empty, sequencer idle
    task automatic hw_quiet ();
        img_complete = 0;  img_error = 0;  fifo_overflow = 0;  fifo_underflow = 0;
        rx_pkt = 0;  color_msg = 0;  cfg_msg = 0;  tx_pkt = 0;  parse_err = 0; parity_err = 0;
        img_idle = 1;  img_row = '0;  img_col = '0;
        fifo_level = '0;  fifo_full = 0;  fifo_empty = 1;
        fifo_almost_full = 0;  fifo_almost_empty = 1;
    endtask

    //new random values on all the hardware inputs
    task automatic hw_random ();
        img_complete   = ($urandom_range(0, 63) == 0);      // sticky-flag events are rare
        img_error      = ($urandom_range(0, 63) == 0);
        fifo_overflow  = ($urandom_range(0, 63) == 0);
        fifo_underflow = ($urandom_range(0, 63) == 0);
        rx_pkt    = ($urandom_range(0, 3) == 0);
        color_msg = rx_pkt && ($urandom_range(0, 1) == 0);  // like the parser: only with an RX packet
        cfg_msg   = rx_pkt && !color_msg;
        tx_pkt    = ($urandom_range(0, 3) == 0);
        parse_err = !rx_pkt && ($urandom_range(0, 7) == 0);   // like the classifier: a broken message is not a packet
        parity_err = ($urandom_range(0, 7) == 0);             // like the RX_fsm: a frame dropped for a wrong parity bit
        img_idle  = $urandom_range(0, 1);
        img_row   = $urandom_range(0, IMG_HEIGHT-1);
        img_col   = $urandom_range(0, IMG_WIDTH-1);
        fifo_level = $urandom_range(0, FIFO_DEPTH);
        fifo_full  = $urandom_range(0, 1);
        fifo_empty = $urandom_range(0, 1);
        fifo_almost_full  = $urandom_range(0, 1);
        fifo_almost_empty = $urandom_range(0, 1);
    endtask

    function automatic void data_display ();
        $display("accesses checked: %0d (reads %0d, writes %0d), errors: %0d", n_checked, n_reads, n_writes, n_errors);
        $display("illegal address: %0d, write to read-only: %0d, back-to-back: %0d", n_bad_addr, n_ro_wr, n_b2b);
        $display("sticky flag cleared by a read: %0d, new event in the clearing cycle: %0d", n_r0c_clear, n_set_wins);
        $display("start accepted: %0d, start blocked: %0d, sw_rst: %0d", n_start_ok, n_start_blocked, n_sw_rst);
    endfunction

    task automatic random_test ();
        logic [ADDR_W-1:0] a;
        for (int i = 0; i < N_RANDOM; i++) begin
            hw_random();
            case ($urandom_range(0, 9))
                0, 1, 2    : idle();                                        // no access in this cycle
                3, 4, 5, 6 : bus_read(all_regs[$urandom_range(0, $size(all_regs)-1)]);  // read a random register
                7, 8       : bus_write(all_regs[$urandom_range(0, $size(all_regs)-1)], $urandom);
                default    : begin                                          // illegal address
                    if ($urandom_range(0, 1)) a = $urandom_range(0, 24'h00003F);    // near the register map
                    else                      a = $urandom_range(0, 24'hFFFFFF);    // anywhere
                    if ((a[1:0] == 2'b00) && (a <= SYS_VERSION))
                        a[0] = 1;                                           // it was mapped: make it not aligned
                    if ($urandom_range(0, 1)) bus_read(a);
                    else                      bus_write(a, $urandom);
                end
            endcase
        end
        hw_quiet();
        idle(3);
    endtask 

//initial
    initial begin
        reset();

        $display("--- 1. reset values");
        read_all();
        step_result("reset values of all the registers");

        $display("--- 2. RW registers: write, read back, reserved bits read 0");
        wr(FIFO_CFG, 32'hFFFF_FFFF);  rd(FIFO_CFG);
        wr(FIFO_CFG, 32'h0000_0000);  rd(FIFO_CFG);
        wr(FIFO_CFG, 32'h0000_0016);  rd(FIFO_CFG);
        wr(SYS_CTRL, 32'hFFFF_FFFC);  rd(SYS_CTRL);     // enable = 0
        wr(SYS_CTRL, 32'h0000_0002);  rd(SYS_CTRL);     // enable = 1
        step_result("write and read back, reserved bits read 0");

        $display("--- 3. write to read-only registers: each one sets ro_wr_err");
        wr_ro(IMG_STATUS);   wr_ro(IMG_TX_MON);     wr_ro(FIFO_STATUS);
        wr_ro(PARSE_ERR_CNT); 
        wr_ro(PARITY_ERR_CNT);
        wr_ro(RX_PKT_CNT);   wr_ro(TX_PKT_CNT);     wr_ro(COLOR_MSG_CNT);  wr_ro(CFG_MSG_CNT);
        wr_ro(SYS_STATUS);   wr_ro(SYS_VERSION);
        rd(SYS_STATUS);                                 // already cleared
        read_all();                                     // nothing was changed
        step_result("writes to read-only registers are blocked and set ro_wr_err");

        $display("--- 4. illegal addresses: each one reads 0 and sets invalid_addr_err");
        bad_access(0, 24'h000038);                      // above the map (the map ends at 0x034)
        bad_access(1, 24'h00003C);
        bad_access(0, 24'h000040);                      // above the map
        bad_access(1, 24'h000040);
        bad_access(0, 24'hFFFFFC);
        bad_access(0, 24'h000001);                      // not aligned
        bad_access(0, 24'h00000E);
        bad_access(1, 24'h00002A);
        rd(SYS_STATUS);                                 // already cleared
        wr(SYS_VERSION, '1);                            // both errors before one read
        rd(24'h000100);
        rd(SYS_STATUS);
        read_all();                                     // nothing was changed
        step_result("illegal addresses read 0 and set invalid_addr_err");

        $display("--- 5. IMG_CTRL.start and SYS_CTRL.sw_rst are self-clearing pulses");
        wr(IMG_CTRL, 32'h0000_0001);  rd(IMG_CTRL);
        wr(IMG_CTRL, 32'h0000_0000);
        bus_write(IMG_CTRL, 32'h0000_0001);             // two starts back-to-back
        bus_write(IMG_CTRL, 32'h0000_0001);
        bus_read(IMG_CTRL);
        idle();
        wr(SYS_CTRL, 32'h0000_0003);  rd(SYS_CTRL);     // sw_rst pulse, enable stays 1
        wr(SYS_CTRL, 32'h0000_0001);  rd(SYS_CTRL);     // sw_rst pulse, enable = 0
        wr(SYS_CTRL, 32'h0000_0002);
        step_result("start and sw_rst are one-cycle pulses and read 0");

        $display("--- 6. sticky flags (R0C): set by a hardware pulse, cleared by a read");
        img_complete = 1;   idle();  img_complete = 0;
        rd(IMG_TX_MON);  rd(IMG_TX_MON);
        img_error = 1;      idle();  img_error = 0;
        fifo_overflow = 1;  idle();  fifo_overflow = 0;
        fifo_underflow = 1; idle();  fifo_underflow = 0;
        rd(FIFO_CFG);                                   // must not clear FIFO_STATUS
        rd(IMG_TX_MON);  rd(FIFO_STATUS);  rd(IMG_TX_MON);  rd(FIFO_STATUS);
        step_result("sticky flags are set by a pulse and cleared by a read");

        $display("--- 7. start is blocked while complete / error is set");
        img_complete = 1;   idle();  img_complete = 0;
        wr(IMG_CTRL, 32'h0000_0001);                    // blocked
        rd(IMG_TX_MON);                                 // clears complete
        wr(IMG_CTRL, 32'h0000_0001);                    // accepted
        step_result("start blocked while complete is set, accepted after the read");

        $display("--- 8. a new event in the same cycle as the clearing read wins");
        img_complete = 1;  fifo_overflow = 1;           // the events stay active during the reads
        bus_read(IMG_TX_MON);
        bus_read(IMG_TX_MON);
        bus_read(FIFO_STATUS);
        bus_read(FIFO_STATUS);
        img_complete = 0;  fifo_overflow = 0;
        idle();
        rd(IMG_TX_MON);  rd(IMG_TX_MON);  rd(FIFO_STATUS);  rd(FIFO_STATUS);
        step_result("an event in the cycle of the clearing read is kept");

        $display("--- 9. counters");
        rx_pkt = 1;  cfg_msg = 1;    idle(5);  rx_pkt = 0;  cfg_msg = 0;
        rx_pkt = 1;  color_msg = 1;  idle(2);  rx_pkt = 0;  color_msg = 0;
        tx_pkt = 1;  idle(7);  tx_pkt = 0;
        parse_err = 1;  idle(3);  parse_err = 0;
        parity_err = 1;  idle(3);  parity_err = 0;
        rd(RX_PKT_CNT);  rd(TX_PKT_CNT);  rd(COLOR_MSG_CNT);  rd(CFG_MSG_CNT);  rd(PARSE_ERR_CNT); rd(PARITY_ERR_CNT);
        step_result("counters count every pulse");

        $display("--- 10. status registers follow the hardware inputs");
        img_idle = 0;  img_row = 10'd255;  img_col = 10'd17;
        fifo_level = 4'd8;  fifo_full = 1;  fifo_empty = 0;  fifo_almost_full = 1;  fifo_almost_empty = 0;
        rd(IMG_STATUS);  rd(IMG_TX_MON);  rd(FIFO_STATUS);
        img_idle = 1;  img_row = 10'd0;  img_col = 10'd255;
        fifo_level = 4'd3;  fifo_full = 0;  fifo_almost_full = 0;
        rd(IMG_STATUS);  rd(IMG_TX_MON);  rd(FIFO_STATUS);
        hw_quiet();
        step_result("status registers follow the hardware inputs");

        $display("--- 11. random: %0d cycles of random accesses and random hardware events", N_RANDOM);
        random_test();
        step_result("random accesses and random hardware events");

        //final checks
        data_display();
        if (n_checked != n_sent) begin
            $error("%0d accesses were checked, %0d were sent", n_checked, n_sent);
            n_errors++;
        end
        all_reached = (n_reads > 0 && n_writes > 0 && n_bad_addr > 0 && n_ro_wr > 0 && n_r0c_clear > 0 &&
                       n_set_wins > 0 && n_start_ok > 0 && n_start_blocked > 0 && n_sw_rst > 0 && n_b2b > 0);
        if (!all_reached) begin
            $error("not every situation of the test plan was reached");
            n_errors++;
        end

        if (n_errors == 0)
            $display("\n=== tb_rgf PASSED: %0d accesses checked, 0 errors ===", n_checked);
        else
            $display("\n=== tb_rgf FAILED: %0d errors ===", n_errors);
        $finish;
    end            

endmodule 
