// At 62.5 MHz, scan one column every 250 us and debounce whole frames.
module keypad #(
    parameter integer COLUMN_CYCLES = 15625,
    parameter integer STABLE_FRAMES = 5
) (
    input wire clk, reset,
    input wire [3:0] rows,
    output reg [3:0] cols,
    output reg [7:0] ascii
);
    (* ASYNC_REG = "TRUE" *) reg [3:0] meta, synced;
    reg [15:0] timer;
    reg [11:0] samples;
    reg [7:0] candidate, repeats;
    reg locked;

    // Active-low rows [3:0] are top to bottom. Columns are left to right.
    function [7:0] decode;
        input [15:0] pressed;
        case (pressed)
            16'h0000: decode = 0;
            16'h8000: decode = "1";
            16'h4000: decode = "4";
            16'h2000: decode = "7";
            16'h1000: decode = "0";
            16'h0800: decode = "2";
            16'h0400: decode = "5";
            16'h0200: decode = "8";
            16'h0100: decode = "F";
            16'h0080: decode = "3";
            16'h0040: decode = "6";
            16'h0020: decode = "9";
            16'h0010: decode = "E";
            16'h0008: decode = "A";
            16'h0004: decode = "B";
            16'h0002: decode = "C";
            16'h0001: decode = "D";
            default: decode = 8'hff; // multiple keys
        endcase
    endfunction
    wire [7:0] sample = decode({samples, ~synced});

    always @(posedge clk or posedge reset)
        if (reset) begin
            meta <= 4'hf;
            synced <= 4'hf;
        end else begin
            meta <= rows;
            synced <= meta;
        end

    always @(posedge clk or posedge reset)
        if (reset) begin
            cols <= 4'h7;
            timer <= 0;
            samples <= 0;
            candidate <= 0;
            repeats <= 0;
            ascii <= 0;
            locked <= 0;
        end else if (timer == COLUMN_CYCLES - 1) begin
            timer <= 0;
            cols <= {cols[0], cols[3:1]};
            samples <= {samples[7:0], ~synced};
            if (cols == 4'he) begin
                if (sample != candidate) begin
                    candidate <= sample;
                    repeats <= 1;
                end else if (repeats < STABLE_FRAMES)
                    repeats <= repeats + 1;

                if (STABLE_FRAMES == 1 ||
                    (sample == candidate && repeats >= STABLE_FRAMES - 1)) begin
                    // After an ambiguous press, require a stable release.
                    if (sample == 0) locked <= 0;
                    else if (sample == 8'hff) locked <= 1;
                    ascii <= (locked || sample == 8'hff) ? 0 : sample;
                end
            end
        end else timer <= timer + 1;
endmodule
