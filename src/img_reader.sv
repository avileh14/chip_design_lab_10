`timescale 1ns/1ps

module img_reader
    import pkg_sys::*;
    (
    input logic  wclk, wrst_n,    // write clock and reset (to the FIFO)
    input logic img_start,          // accepted start from the sequencer (IMG_CTRL.start && enable && idle)
    input logic enable,             // 1 = ROM reads enabled from sys_rgf (SYS_CTRL.enable)
    input  logic [PUSH_WIDTH-1:0] rom_red_data,      // {R0,R1,R2,R3} from the ROM
    input  logic [PUSH_WIDTH-1:0] rom_green_data,    // {G0,G1,G2,G3}
    input  logic [PUSH_WIDTH-1:0] rom_blue_data,     // {B0,B1,B2,B3}
    output logic [ROM_ADDR_W-1:0] rom_addr,          // to the RGB ROMs
    fifo_if.writer fifo_bus  // write side: wr_en, wr_data, flags -> FIFO
    );

    logic        pushing;        // 1 = image transfer in progress on the ROM side (until the last word is loaded)
    logic        pause;          // 1 = ROM reads stopped: set at almost_full, cleared at almost_empty
    logic [1:0]  push_cntr;      // 0..3: word_load once every 4 cycles (the buffer sends 4 pixels)
    logic        rom_last;       // 1 = rom_addr points to the last ROM word of the image
    logic        push_ok;        // 1 = ROM reading may go on (image in progress, not paused, enabled, FIFO not full)
    logic       word_load;      // 1 = load the current ROM word into the buffer (once every 4 cycles while push_ok)

    // word buffer: holds the 3 ROM words while their 4 pixels are sent to the FIFO
    logic [PUSH_WIDTH-1:0] red_word_q, green_word_q, blue_word_q;   // {C0,C1,C2,C3} of the loaded word
    logic [1:0]            px_idx;     // pixel being sent: 0..3 (C0 first = the MSB byte)
    logic [2:0]            px_left;    // pixels of the loaded word not sent yet: 0..4
    
    assign rom_last       = (rom_addr == ROM_ADDR_W'(ROM_DEPTH-1));
    assign push_ok        = pushing && !pause && enable && !fifo_bus.full;
    assign word_load      = push_ok && (push_cntr == 2'd3);         // once every 4 cycles

    // ROM address counter: back to 0 on a new image, +1 every time a word is loaded into the buffer,
    // stays on the last word at the end of the image (no wrap - otherwise the image would start again)
    always_ff @(posedge wclk or negedge wrst_n) begin : rom_addr_cnt
        if (!wrst_n)
            rom_addr <= '0;
        else if (img_start)
            rom_addr <= '0;                     // new image: first word
        else if (word_load && !rom_last)
            rom_addr <= rom_addr + 1'b1;        // the word was loaded: next word
    end

    // transfer flag (ROM side): on from img_start until the last word is loaded
    always_ff @(posedge wclk or negedge wrst_n) begin : pushing_flag
        if (!wrst_n)
            pushing <= '0;
        else if (img_start)
            pushing <= '1;                      // new image: start pushing
        else if (word_load && rom_last)
            pushing <= '0;                      // the last word was loaded: stop
    end

    // pause flag (hysteresis): stop at almost_full, resume only at almost_empty
    always_ff @(posedge wclk or negedge wrst_n) begin : pause_flag
        if (!wrst_n)
            pause <= '0;
        else if (fifo_bus.almost_full)
            pause <= '1;                        // FIFO almost full: stop reading the ROM
        else if (fifo_bus.almost_empty)
            pause <= '0;                        // FIFO almost empty: resume
    end

    // push counter: 0,1,2,3,0,... while push_ok - word_load at 3 (one ROM word every 4 cycles)
    always_ff @(posedge wclk or negedge wrst_n) begin : push_cntr_gen
        if (!wrst_n)
            push_cntr <= '0;
        else if (img_start)
            push_cntr <= '0;                    // new image: count from 0
        else if (push_ok)
            push_cntr <= push_cntr + 1'b1;      // 2 bits wrap by themselves
    end




    // word buffer: unpacks the loaded ROM word into 4 pixels, one per cycle
    
    // a pixel is pushed while the buffer holds pixels and the FIFO has room
    // (on full the pixel waits in the buffer - nothing is lost even with a wrong almost_full threshold)
    assign fifo_bus.wr_en   = (px_left != '0) && !fifo_bus.full;
    assign fifo_bus.wr_data = {red_word_q  [PUSH_WIDTH-1 - px_idx*BYTE -: BYTE],      // pixel k = {Rk, Gk, Bk}
                               green_word_q[PUSH_WIDTH-1 - px_idx*BYTE -: BYTE],
                               blue_word_q [PUSH_WIDTH-1 - px_idx*BYTE -: BYTE]};

    // the 3 words are stored on word_load (rom_addr has been stable, so the ROM data is valid)
    always_ff @(posedge wclk or negedge wrst_n) begin : word_buffer
        if (!wrst_n) begin
            red_word_q   <= '0;
            green_word_q <= '0;
            blue_word_q  <= '0;
        end
        else if (word_load) begin
            red_word_q   <= rom_red_data;
            green_word_q <= rom_green_data;
            blue_word_q  <= rom_blue_data;
        end
    end

    // pixel counters: 4 pixels after every word_load, the next pixel only after the current one entered the FIFO
    // word_load wins: it comes together with the push of the last pixel of the previous word
    always_ff @(posedge wclk or negedge wrst_n) begin : pixel_cntr
        if (!wrst_n) begin
            px_idx  <= '0;
            px_left <= '0;
        end
        else if (img_start) begin
            px_idx  <= '0;                      // new image: empty buffer
            px_left <= '0;
        end
        else if (word_load) begin
            px_idx  <= '0;                      // new word: start from C0
            px_left <= 3'd4;
        end
        else if (fifo_bus.wr_en) begin
            px_idx  <= px_idx + 1'b1;           // the pixel entered the FIFO: next pixel
            px_left <= px_left - 1'b1;
        end
    end

    // a new word must never overwrite pixels that were not sent:
    // on word_load the buffer is empty, or its last pixel is pushed in the same cycle
    assert property (@(posedge wclk) disable iff (!wrst_n)
                     word_load |-> (px_left == '0) || (px_left == 3'd1 && fifo_bus.wr_en))
        else $error("img_reader: word_load while %0d pixels are still in the buffer", px_left);

endmodule
