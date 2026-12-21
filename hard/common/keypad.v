// A: one KYPD. Placeholder only, no scan until wiring is confirmed.
module keypad(
    input wire clk, reset,
    input wire [3:0] rows,
    output wire [3:0] cols,
    output wire [7:0] ascii
);
    assign cols = 4'hf;
    assign ascii = 8'h00;
endmodule
