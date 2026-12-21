// B: ID 0 = P1, ID 1 = P2. versus_top.v maps these slots to the Pmod connectors.
module versus_io(
    input wire clk, reset,
    input wire [7:0] rows, enc,
    output wire [7:0] cols,
    output wire [15:0] keys, counts
);
    keypad k0(.clk(clk), .reset(reset), .rows(rows[3:0]), .cols(cols[3:0]), .ascii(keys[7:0]));
    rotary_enc e0(.clk(clk), .reset(reset), .pins(enc[3:0]), .count(counts[7:0]));
    keypad k1(.clk(clk), .reset(reset), .rows(rows[7:4]), .cols(cols[7:4]), .ascii(keys[15:8]));
    rotary_enc e1(.clk(clk), .reset(reset), .pins(enc[7:4]), .count(counts[15:8]));
endmodule
