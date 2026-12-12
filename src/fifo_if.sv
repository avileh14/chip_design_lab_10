`timescale 1ns/1ps

// fifo_if - img_reader -> async FIFO -> sequencer, thresholds / status <-> fifo_rgf (Lab 9)
// One pixel {R,G,B} per entry: img_reader unpacks the ROM words and pushes one pixel per cycle.
// The FIFO takes this interface twice: fifo_wr (wr_clk domain) and fifo_rd (rd_clk domain).
interface fifo_if
    import pkg_sys::*;
();
// write side (wr_clk)
logic                   wr_en;                                          // push wr_data
logic [FIFO_WIDTH-1:0]  wr_data;                                        // {R, G, B} of one pixel
logic                   full, almost_full, almost_empty, overflow;      // write-side flags (vs the synchronized read pointer)
logic [FIFO_ADDR:0]     wr_level;                                       // write-side level: entries as seen by the write side (0..FIFO_DEPTH)
logic [FIFO_ADDR-1:0]   almost_full_threshold, almost_empty_threshold;  // from fifo_rgf (FIFO_CFG)

// read side (rd_clk)
logic                   rd_en;                                          // pop rd_data
logic [FIFO_WIDTH-1:0]  rd_data;                                        // oldest pixel (show-ahead)
logic                   empty, underflow;                               // read-side flags (vs the synchronized write pointer)
logic [FIFO_ADDR:0]     rd_level;                                       // read-side level: entries as seen by the read side (0..FIFO_DEPTH)

modport fifo_wr (                       // async FIFO, write side
    input  wr_en, wr_data, almost_full_threshold, almost_empty_threshold,
    output full, almost_full, almost_empty, wr_level, overflow
);

modport fifo_rd (                       // async FIFO, read side
    input  rd_en,
    output rd_data, empty, underflow, rd_level
);

modport writer (                        // img_reader: pushes pixels (write side)
    output wr_en, wr_data,
    input  full, almost_full, almost_empty, overflow
);

modport sequencer (                     // pops pixels (read side); overflow comes as a separate synchronized
    output rd_en,                       // input, it is made on the write side (another clock)
    input  rd_data, empty, underflow
);

modport fifo_rgf (                      // FIFO_CFG thresholds out, FIFO_STATUS in
    output almost_full_threshold, almost_empty_threshold,
    input  rd_level, full, empty, almost_full, almost_empty, overflow, underflow
);

endinterface