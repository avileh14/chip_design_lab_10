`timescale 1ns/1ps

//rom - the image: three ROMs (red, green, blue) of ROM_DEPTH x ROM_WIDTH, one address reads all three.
//The contents are loaded from the three provided .mem files (mem/) with $readmemh:
//one 32-bit hex word per line, 16384 lines per file.
//   red   word = {R0,R1,R2,R3}   green word = {G0,G1,G2,G3}   blue word = {B0,B1,B2,B3}
//The file names are given without a path: Vivado finds them because mem/*.mem are added to the
//project (simulation and synthesis). In a command-line simulator, run it from the mem/ folder.

module rom 
    import pkg_sys::*; (
    input  logic                  clk,
    input  logic [ROM_ADDR_W-1:0] addr,
    output logic [ROM_WIDTH-1:0]  red_data,
    output logic [ROM_WIDTH-1:0]  green_data,
    output logic [ROM_WIDTH-1:0]  blue_data
);

    // elaboration-time check (no hardware)
    generate
        if (ROM_DEPTH != 16384 || ROM_WIDTH != 32) begin : G_SIZE_CHECK
            $error("rom: the .mem files hold 16384 words of 32 bits - the package dimensions do not match");
        end
    endgenerate

    // the three tables (Vivado infers block RAM with these contents)
    logic [ROM_WIDTH-1:0] RED_TABLE   [0:ROM_DEPTH-1];
    logic [ROM_WIDTH-1:0] GREEN_TABLE [0:ROM_DEPTH-1];
    logic [ROM_WIDTH-1:0] BLUE_TABLE  [0:ROM_DEPTH-1];

    initial begin
        $readmemh("red_hex.mem",   RED_TABLE);
        $readmemh("green_hex.mem", GREEN_TABLE);
        $readmemh("blue_hex.mem",  BLUE_TABLE);
    end

    // synchronous read: the data is valid one clock after the address
    always_ff @(posedge clk) begin
        red_data   <= RED_TABLE[addr];
        green_data <= GREEN_TABLE[addr];
        blue_data  <= BLUE_TABLE[addr];
    end

endmodule
