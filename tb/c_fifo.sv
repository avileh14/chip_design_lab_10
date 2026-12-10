`timescale 1ns / 1ps

package c_fifo_pkg;
    import pkg_sys::*;
    import pkg_rgf::*;

    class tb_fifo_c;
        local int    fifo_level;          // current number of words in the FIFO
        local int    depth;               // FIFO size
        local int    almost_full_thr;     // almost_full is set when fifo_level >= this
        local int    almost_empty_thr;    // almost_empty is set when fifo_level <= this
        local logic  full;                // fifo_level == depth      (read with get_full())
        local logic  empty;               // fifo_level == 0          (read with get_empty())
        local logic  almost_empty;        // fifo_level <= almost_empty_thr (read with get_almost_empty())
        local logic  almost_full;         // fifo_level >= almost_full_thr  (read with get_almost_full())
        local logic  underflow;           // the last read was from an empty FIFO
        local logic  overflow;            // the last write was to a full FIFO

        function new(int depth            = FIFO_DEPTH,
                     int almost_full_thr  = int'(FIFO_AF_THR_RST),
                     int almost_empty_thr = int'(FIFO_AE_THR_RST));
            this.fifo_level       = 0;
            this.depth            = depth;
            this.almost_full_thr  = almost_full_thr;
            this.almost_empty_thr = almost_empty_thr;
            this.underflow        = 1'b0;
            this.overflow         = 1'b0;
            update_flags();
        endfunction

        local function void update_flags();
            full         = (fifo_level >= depth);
            empty        = (fifo_level == 0);
            almost_full  = (fifo_level >= almost_full_thr);
            almost_empty = (fifo_level <= almost_empty_thr);
        endfunction

        function logic get_full();
            return full;
        endfunction

        function logic get_empty();
            return empty;
        endfunction

        function logic get_almost_full();
            return almost_full;
        endfunction

        function logic get_almost_empty();
            return almost_empty;
        endfunction

        function logic get_overflow();
            return overflow;
        endfunction

        function logic get_underflow();
            return underflow;
        endfunction

        function int get_level();
            return fifo_level;
        endfunction

        // back to the state after reset: empty FIFO, no overflow / underflow (depth and thresholds are kept)
        function void reset();
            fifo_level = 0;
            overflow   = 1'b0;
            underflow  = 1'b0;
            update_flags();
        endfunction

        // one write on the wclk side: the level goes up by one, a write to a full FIFO is dropped
        function void write();
            if (fifo_level >= depth) overflow = 1'b1;
            else begin
                fifo_level++;
                overflow = 1'b0;
            end
            update_flags();
        endfunction

        // one read on the rclk side: the level goes down by one (it never goes below 0)
        function void read();
            if (fifo_level == 0) underflow = 1'b1;
            else begin
                fifo_level--;
                underflow = 1'b0;
            end
            update_flags();
        endfunction
    endclass

endpackage
