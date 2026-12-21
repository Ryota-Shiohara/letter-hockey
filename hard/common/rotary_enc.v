// A: one ENC. Count clockwise detents modulo 256.
module rotary_enc(
    input wire clk, reset,
    input wire [3:0] pins,
    output wire [7:0] count
);
    // TODO: synchronize, debounce and decode quadrature.
    assign count = 8'h00;
endmodule
