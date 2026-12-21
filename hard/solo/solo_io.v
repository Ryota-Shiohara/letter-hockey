// C: logical device slots only. No physical pin assignments yet.
module solo_io(
    input wire clk, reset,
    input wire [3:0] rows, enc,
    output wire [3:0] cols,
    output wire [15:0] keys, counts
);
    keypad k0(.clk(clk), .reset(reset), .rows(rows[3:0]), .cols(cols[3:0]), .ascii(keys[7:0]));
    rotary_enc e0(.clk(clk), .reset(reset), .pins(enc[3:0]), .count(counts[7:0]));
    assign keys[15:8] = 8'h00;
    assign counts[15:8] = 8'h00;
endmodule
