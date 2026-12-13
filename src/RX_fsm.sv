`timescale 1ns / 1ps

module RX_fsm #(
    parameter int CLKS_PER_BIT = pkg_sys::CLKS_PER_BIT   // default from the package (100 at 1 Mbps).
)(
    input  logic clk, rst_n,
    input  logic rx,             // rx_s from sync module
    input logic seq_busy,        // from sequencer
    
    output logic [7:0] rx_byte,  // to parser
    output logic rx_ready,       // to parser, one-cycle pulse: 1 byte collected
    output logic byte_err        // // 1-cycle pulse: the parity bit of the byte is wrong (even parity)
);

localparam int OVERSAMPLE = 16;                                      // baud ticks per bit
localparam int ACC_W      = $clog2(CLKS_PER_BIT + OVERSAMPLE);       // width of the fractional tick accumulator

typedef enum logic [2:0] {IDLE, CHECK_START_BIT, SAMPLE_DATA, PARITY_BIT, STOP_BIT, STORE_DATA} state_t;
state_t current_state, next_state;

logic rx_meta, rx_sync, rx_prev; // 2-FF synchronizer + previous value (edge detect)
logic [ACC_W-1:0] tick_acc; // fractional tick generator: +OVERSAMPLE every clock, tick when >= CLKS_PER_BIT
logic baud_tick; // pulse every 1/16 bit
logic [3:0] ticks16_cntr; // 16 ticks per bit (free running)
logic [2:0] bits_cntr; // data bits sampled: 0..7
logic [7:0] shift_reg_byte; // current byte
logic [2:0] start_samples; // samples at ticks 6,7,8 of the start bit

// 2-FF synchronizer for the asynchronous rx input
always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n)
        {rx_meta, rx_sync, rx_prev} <= 3'b111;   // high = line idle
    else begin
        rx_meta <= rx;
        rx_sync <= rx_meta;
        rx_prev <= rx_sync;
    end
end

// Baud tick generator: held in reset while IDLE, so it starts aligned to the start-bit edge.
// Adds OVERSAMPLE every clock and keeps the remainder, so on average there are exactly
// OVERSAMPLE ticks per CLKS_PER_BIT clocks (100/16 = 6.25 -> a tick every 6 or 7 clocks).
// An integer divider (CLKS_PER_BIT/16 = 6) would make a bit 96 clocks long and drift ~4% per bit.
always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
        tick_acc  <= '0;
        baud_tick <= 1'b0;
    end else if (current_state == IDLE) begin
        tick_acc  <= '0;
        baud_tick <= 1'b0;
    end else if (tick_acc + OVERSAMPLE >= CLKS_PER_BIT) begin
        tick_acc  <= ACC_W'(tick_acc + OVERSAMPLE - CLKS_PER_BIT);
        baud_tick <= 1'b1;
    end else begin
        tick_acc  <= ACC_W'(tick_acc + OVERSAMPLE);
        baud_tick <= 1'b0;
    end
end

// Sequential: state + datapath
always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
        current_state <= IDLE;
        ticks16_cntr <= '0;
        bits_cntr <= '0;
        shift_reg_byte <= '0;
        start_samples <= 3'b111;
        rx_ready <= 1'b0;
        byte_err <= '0;
    end else begin
        current_state <= next_state;
        rx_ready <= 1'b0;   // default: 1 cycle pulse
        byte_err <= '0;    // default: 1 cycle pulse

        case (current_state)
            IDLE: begin
                ticks16_cntr  <= '0;
                bits_cntr <= '0;
                start_samples <= 3'b111;   // "not valid" until 3 real samples arrive
            end

            CHECK_START_BIT: if (baud_tick) begin
                ticks16_cntr <= ticks16_cntr + 1'b1;
                if (ticks16_cntr >= 4'd6 && ticks16_cntr <= 4'd8)
                    start_samples <= {start_samples[1:0], rx_sync};
            end

            SAMPLE_DATA: if (baud_tick) begin
                ticks16_cntr <= ticks16_cntr + 1'b1;  // wraps 15 -> 0
                if (ticks16_cntr == 4'd7) begin // middle of the bit
                    shift_reg_byte <= {rx_sync, shift_reg_byte[7:1]}; // LSB first
                    bits_cntr <= bits_cntr + 1'b1;
                end
            end

            PARITY_BIT: if (baud_tick) begin
                ticks16_cntr <= ticks16_cntr + 1'b1;  // wraps 15 -> 0
                if (ticks16_cntr == 4'd7) // middle of the bit
                    byte_err <= (rx_sync != ^shift_reg_byte); // parity bit is 1 if the number there's an odd number of bits in shift_reg_byte
            end

            STOP_BIT: if (baud_tick) ticks16_cntr <= ticks16_cntr + 1'b1;
            
            STORE_DATA: if (!seq_busy) rx_ready <= 1'b1; // byte complete, handed over only when the sequencer is free
            
            default: ;
        endcase
    end
end

// Combinational: next-state
always_comb begin
    next_state = current_state;
    unique case (current_state)
        IDLE:
            if (rx_prev && !rx_sync) // falling edge = start bit
                next_state = CHECK_START_BIT;

        CHECK_START_BIT:
            if (baud_tick && ticks16_cntr == 4'd9)
                next_state = (start_samples == 3'b000) ? SAMPLE_DATA : IDLE;  // else glitch

        SAMPLE_DATA:
            if (baud_tick && ticks16_cntr == 4'd7 && bits_cntr == 3'd7)
                next_state = PARITY_BIT; // 8th data bit

        PARITY_BIT:
            if(baud_tick && ticks16_cntr == 4'd7)
                next_state = (rx_sync == ^shift_reg_byte) ? STOP_BIT : IDLE; 

        STOP_BIT:
            if (baud_tick && ticks16_cntr == 4'd7) // middle of the stop bit
                next_state = rx_sync ? STORE_DATA : IDLE; // 0 = framing error

         STORE_DATA:                   // back pressure: hold the byte while the sequencer is busy.
            if (!seq_busy)             // the line is not sampled here, so a 2nd byte sent meanwhile is lost
                next_state = IDLE;

        default:
            next_state = IDLE;
    endcase
end

assign rx_byte = shift_reg_byte;

endmodule