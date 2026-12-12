## Lab 10 - 2 clock domain FIFO with flow control back pressure (ROM image to the PC over UART, RTS/CTS)
## Board: Nexys A7 / Nexys 4 DDR (pins from the Digilent master XDC)

## Clock 100 MHz
set_property -dict { PACKAGE_PIN E3  IOSTANDARD LVCMOS33 } [get_ports { clk }]
create_clock -add -name sys_clk_pin -period 10.00 -waveform {0 5} [get_ports { clk }]

## asynchronous clocks
set_clock_groups -asynchronous -group [get_clocks sys_clk_pin] -group [get_clocks clk_out1_clk_wiz_0]

## CPU reset push-button (active low)
set_property -dict { PACKAGE_PIN C12 IOSTANDARD LVCMOS33 } [get_ports { cpu_resetn }]

## USB-UART (names from the FPGA's side)
## uart_rxd: FPGA receives on UART_TXD_IN, uart_txd: FPGA transmits on UART_RXD_OUT
set_property -dict { PACKAGE_PIN C4  IOSTANDARD LVCMOS33 } [get_ports { uart_rxd }]
set_property -dict { PACKAGE_PIN D4  IOSTANDARD LVCMOS33 } [get_ports { uart_txd }]

## USB-UART flow control (names from the FPGA's side), high = stop
## uart_cts: input,  driven by the FT2232 RTS (PC can receive when low)
## uart_rts: output, drives the FT2232 CTS (FPGA is busy when high)
set_property -dict { PACKAGE_PIN E5  IOSTANDARD LVCMOS33 } [get_ports { uart_cts }]
set_property -dict { PACKAGE_PIN D3  IOSTANDARD LVCMOS33 } [get_ports { uart_rts }]

## Configuration
set_property CFGBVS VCCO [current_design]
set_property CONFIG_VOLTAGE 3.3 [current_design]