`timescale 1ns/1ps

module async_fifo
    import pkg_sys::*;                              // import: FIFO_ADDR, FIFO_WIDTH, FIFO_DEPTH, FIFO_SYNC_STAGES
(
    input logic     wclk,                           //    ports: write clock
    input logic     wrst_n,                         //    write-side reset
    input logic     rclk,                           //    read clock
    input logic     rrst_n,                         //    read-side reset
    fifo_if.fifo_wr wr_bus,                         //    write side: wr_en, wr_data, thresholds -> flags
    fifo_if.fifo_rd rd_bus                          //    read side:  rd_en -> rd_data, empty, underflow 
);

logic [FIFO_WIDTH-1:0] mem [0:FIFO_DEPTH-1]; // dual-port RAM: 16 entries, 24 bits each (one pixel {R,G,B})
logic [FIFO_ADDR:0] wr_ptr_bin, rd_ptr_bin, wr_ptr_sync_bin, rd_ptr_sync_bin;       // write and read pointers (FIFO_ADDR+1 bits (5), MSB = wrap bit)
logic [FIFO_ADDR:0] wr_ptr_gray, rd_ptr_gray, wr_ptr_sync_gray, rd_ptr_sync_gray;                        // gray pointers (FIFO_ADDR+1 bits (5), MSB = wrap bit)
logic [FIFO_ADDR:0] wr_ptr_bin_next , rd_ptr_bin_next;  // next binary pointers (FIFO_ADDR+1 bits (5), MSB = wrap bit)
logic wr_ok;
logic rd_ok;  

assign wr_ptr_bin_next = wr_ptr_bin + 1;
assign rd_ptr_bin_next = rd_ptr_bin + 1;
// write enable, but only if the FIFO is not full
assign wr_ok = wr_bus.wr_en && !wr_bus.full;
// read enable, but only if the FIFO is not empty
assign rd_ok = rd_bus.rd_en && !rd_bus.empty; 

////Functions: binary to gray code, gray to binary code////
// binary to gray code function
function automatic logic [FIFO_ADDR:0] bin2gray(input logic [FIFO_ADDR:0] bin);
    return (bin >> 1) ^ bin;
endfunction

// gray to binary code function
function automatic logic [FIFO_ADDR:0] gray2bin(input logic [FIFO_ADDR:0] gray);
    logic [FIFO_ADDR:0] bin;
    for (int i = FIFO_ADDR; i >= 0; i--) begin
        if (i == FIFO_ADDR) bin[i] = gray[i];
        else bin[i] = gray[i] ^ bin[i+1];
    end
    return bin;
endfunction

////Write side (wclk domain): RAM write port, write pointer////
always_ff @(posedge wclk) begin : ram_write
    if (wr_ok) 
        mem[wr_ptr_bin[FIFO_ADDR-1:0]] <= wr_bus.wr_data;      
end


always_ff @(posedge wclk or negedge wrst_n) begin : wr_ptr_reg
    if (!wrst_n) begin
        wr_ptr_bin <= '0;
        wr_ptr_gray <= '0;
    end
    else if (wr_ok) begin
        wr_ptr_bin <= wr_ptr_bin_next;
        wr_ptr_gray <= bin2gray(wr_ptr_bin_next); // binary to gray code
    end
end

////Read side (rclk domain): read pointer, RAM read port////
assign rd_bus.rd_data = mem[rd_ptr_bin[FIFO_ADDR-1:0]]; 

always_ff @(posedge rclk or negedge rrst_n) begin : rd_ptr_reg
    if (!rrst_n) begin
        rd_ptr_bin <= '0;
        rd_ptr_gray <= '0;
    end
    else if (rd_ok) begin
        rd_ptr_bin <= rd_ptr_bin_next;
        rd_ptr_gray <= bin2gray(rd_ptr_bin_next); // binary to gray code
    end
end

////Pointer synchronizers (Gray, 2-FF): rd -> wclk, wr -> rclk////
// read pointer -> write side (wclk domain)
sync_ndff #(
    .WIDTH  (FIFO_ADDR+1),          // 5-bit Gray pointer
    .STAGES (FIFO_SYNC_STAGES)      // 2 FFs
) u_rd_ptr_sync (
    .clk    (wclk),                 // the clock of the side that RECEIVES the pointer
    .rst_n  (wrst_n),
    .d      (rd_ptr_gray),          // from the read side
    .q      (rd_ptr_sync_gray)      // synchronized to wclk
);

assign rd_ptr_sync_bin = gray2bin(rd_ptr_sync_gray);   // combinational, no extra FF

// write pointer -> read side (rclk domain)
sync_ndff #(
    .WIDTH  (FIFO_ADDR+1),          // 5-bit Gray pointer
    .STAGES (FIFO_SYNC_STAGES)      // 2 FFs
) u_wr_ptr_sync (
    .clk    (rclk),                 // the clock of the side that RECEIVES the pointer
    .rst_n  (rrst_n),
    .d      (wr_ptr_gray),          // from the write side
    .q      (wr_ptr_sync_gray)      // synchronized to rclk
);
assign wr_ptr_sync_bin = gray2bin(wr_ptr_sync_gray);   // combinational, no extra FF


////Flags: full / almost_full / almost_empty / wr_level (wclk), empty / rd_level (rclk)////
always_comb begin : flow_ctrl
    
    // write side flags
    wr_bus.wr_level = wr_ptr_bin - rd_ptr_sync_bin;     
    wr_bus.full = (rd_ptr_sync_bin[FIFO_ADDR] != wr_ptr_bin[FIFO_ADDR]) && (rd_ptr_sync_bin[FIFO_ADDR-1:0] == wr_ptr_bin[FIFO_ADDR-1:0]); // full if the wrap bit is different and the rest of the bits are equal
    wr_bus.almost_empty = (wr_bus.wr_level <= (FIFO_ADDR+1)'(wr_bus.almost_empty_threshold));
    wr_bus.almost_full = (wr_bus.wr_level >= (FIFO_ADDR+1)'(wr_bus.almost_full_threshold));
    wr_bus.overflow = wr_bus.wr_en && wr_bus.full;

    // read side flags
    rd_bus.rd_level = wr_ptr_sync_bin - rd_ptr_bin;   // read-side level (for fifo_rgf in the read clock domain)
    rd_bus.empty = (rd_ptr_bin == wr_ptr_sync_bin);  
    rd_bus.underflow = rd_bus.rd_en && rd_bus.empty;
end



endmodule
