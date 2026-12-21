// pins[1:0] = {B,A}. One full quadrature cycle per detent by default.
module rotary_enc #(
    parameter integer STABLE_CYCLES = 6250,
    parameter integer EDGES_PER_STEP = 4
) (
    input wire clk, reset,
    input wire [3:0] pins,
    output reg [7:0] count
);
    (* ASYNC_REG = "TRUE" *) reg [1:0] meta, synced;
    reg [1:0] candidate, previous;
    reg [15:0] stable;
    reg ready;
    integer phase;

    always @(posedge clk or posedge reset)
        if (reset) begin
            meta <= 0;
            synced <= 0;
        end else begin
            meta <= pins[1:0];
            synced <= meta;
        end

    always @(posedge clk or posedge reset)
        if (reset) begin
            count <= 0;
            phase <= 0;
            candidate <= 0;
            previous <= 0;
            stable <= 0;
            ready <= 0;
        end else if (synced != candidate) begin
            candidate <= synced;
            stable <= 0;
        end else if (stable < STABLE_CYCLES) begin
            stable <= stable + 1;
            if (stable == STABLE_CYCLES - 1) begin
                ready <= 1;
                previous <= candidate;
                if (ready && previous != candidate)
                    case ({previous, candidate})
                        // Clockwise is positive in the game (opposite to the lab counter).
                        4'b0010, 4'b1011, 4'b1101, 4'b0100:
                            if (phase == EDGES_PER_STEP - 1) begin
                                count <= count + 1;
                                phase <= 0;
                            end else phase <= phase + 1;
                        4'b0001, 4'b0111, 4'b1110, 4'b1000:
                            if (phase == 1 - EDGES_PER_STEP) begin
                                count <= count - 1;
                                phase <= 0;
                            end else phase <= phase - 1;
                        default: phase <= 0; // both bits changed: resynchronize
                    endcase
            end
        end
endmodule
