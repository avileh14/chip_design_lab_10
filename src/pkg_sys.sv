`timescale 1ns/1ps

package pkg_sys;

//system-uart
    parameter int CLK_FREQ_HZ = 100_000_000;
    parameter int BAUD_RATE = 1_000_000;                //Lab 8: 1 Mbps (was 57_600)
    parameter int CLKS_PER_BIT = CLK_FREQ_HZ/BAUD_RATE; //100
 
 //data
    parameter int BYTE = 8;                             //one sRGB channel / UART byte
    parameter int N_CH = 3;                             //{R, G, B}
    parameter int MSG_LEN = 16;                         //bytes in every TX message

//color-pwm path
    parameter int N_LED = 2;                            //index 0 = LED16, index 1 = LED17
    parameter int PWM_SLOTS_DEF = 1024;                 //PWM resolution after reset (PWM_CFG.time_slots)
    parameter int PWM_SLOTS_MAX = 8192;                 //largest legal PWM_CFG.time_slots
    parameter int DUTY_W = $clog2(PWM_SLOTS_MAX);       //duty / PWM counter width: 13 bits
    parameter int GAMMA_W = 10;                         //black_magic_box entry width
    parameter int CIE_SCALE_DEF = 128;                  //brightness, out of 256

//FIFO - async FIFO (Lab 9): one pixel {R,G,B} per entry
    parameter int FIFO_WIDTH       = N_CH*BYTE;                 // 24: {R, G, B} of one pixel
    parameter int FIFO_DEPTH       = 16;                        // power of 2 (Gray pointers); almost_full 8 + overshoot <= 5 fits
    parameter int FIFO_ADDR        = $clog2(FIFO_DEPTH);        // 4 address bits (+1 wrap bit in the pointers)
    parameter int FIFO_SYNC_STAGES = 2;                         // FFs in each pointer synchronizer (wr->rd, rd->wr)
    parameter int PUSH_WIDTH       = 32;                        // ROM word: {C0,C1,C2,C3}, 4 pixels of one colour
    parameter int COLOR_NUM        = 3;                         // R,G,B
    parameter int PUSH_BYTES_NUM   = PUSH_WIDTH / BYTE;         // 4 pixels per ROM word (the sequencer unpacks them)

//image
    parameter int IMG_HEIGHT = 256;                                   // rows    (fixed by the RGB ROMs)
    parameter int IMG_WIDTH  = 256;                                   // columns
    parameter int IMG_DIM_W  = 10;                                    // row / col width ("limit to 10 bits")
    parameter int ROM_WIDTH  = 32;
    parameter int ROM_DEPTH  = IMG_HEIGHT*IMG_WIDTH/PUSH_BYTES_NUM;   // 16384 words, 4 pixels each
    parameter int ROM_ADDR_W = $clog2(ROM_DEPTH);                     // 14

//display selectiom
    typedef enum logic [1:0] {T0, T1, T2, T3} digits_t; //T0=B, T1=G, T2=R, T3=LED
    typedef enum logic [7:0] {LEDS13_12 = 8'b11000000, 
                              LEDS10_9  = 8'b00110000, 
                              LEDS8_7   = 8'b00001100, 
                              LEDS5_4   = 8'b00000011} leds_t;

endpackage

