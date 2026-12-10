`timescale 1ns/1ps

// Register bus between the sequencer (master) and addr_xbar (slave).
// Replaces the loose master_* ports of Lab 7. The xbar -> RGF side stays rgf_bus_if.
// Timing (same as Lab 7): addr_xbar is combinational, so rdata/rvalid are valid
// in the same cycle that the master raises ren. wen/ren are 1-cycle strobes.

interface seq_xbar_if
  import pkg_rgf::*;
();

  logic              wen;      // write strobe, 1 cycle
  logic              ren;      // read strobe, 1 cycle (also clears R0C registers - raise once per request)
  logic [ADDR_W-1:0] addr;     // register address (may be unmapped - the xbar flags it)
  logic [DATA_W-1:0] wdata;    // write data
  logic [DATA_W-1:0] rdata;    // read data from the selected RGF, 0 for an unmapped address
  logic              rvalid;   // rdata is valid (= ren)

  modport master (             // sequencer
    output wen, ren, addr, wdata,
    input  rdata, rvalid
    );

  modport slave (              // addr_xbar
    input  wen, ren, addr, wdata,
    output rdata, rvalid
    );

endinterface : seq_xbar_if
