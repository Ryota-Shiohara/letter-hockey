`timescale 1ns/1ps
module devices_tb;
    reg clk = 0;
    reg [3:0] btn = 3;
    wire slow, reset;
    reg [7:0] enc = 0;
    reg [15:0] matrix = 0;
    wire [7:0] cols;
    wire [15:0] keys, counts, solo_keys, solo_counts;
    wire [3:0] solo_cols;
    integer i;
    reg [127:0] expected;
    always #4 clk = ~clk;

    function [3:0] rows;
        input [3:0] col;
        input [15:0] pressed;
        case (col)
            7: rows = ~pressed[15:12];
            11: rows = ~pressed[11:8];
            13: rows = ~pressed[7:4];
            14: rows = ~pressed[3:0];
            default: rows = 4'hx;
        endcase
    endfunction

    hockey_system dut(.clk_125mhz(clk), .btn(btn), .sw(4'b0),
                       .keys(keys), .counts(counts), .clk_62p5mhz(slow), .reset(reset));
    versus_io vs(.clk(slow), .reset(reset), .enc(enc), .keys(keys), .counts(counts),
                 .rows({rows(cols[7:4],16'h0008),rows(cols[3:0],matrix)}), .cols(cols));
    solo_io solo(.clk(slow), .reset(reset), .enc(enc[3:0]), .keys(solo_keys),
                 .counts(solo_counts), .rows(rows(solo_cols,matrix)), .cols(solo_cols));
    // Shorten only the physical settling times.
    defparam vs.k0.COLUMN_CYCLES=6, vs.k1.COLUMN_CYCLES=6, solo.k0.COLUMN_CYCLES=6;
    defparam vs.e0.STABLE_CYCLES=4, vs.e1.STABLE_CYCLES=4, solo.e0.STABLE_CYCLES=4;

    task settle;
        begin repeat (170) @(negedge slow); end
    endtask
    task turn;
        input [7:0] pins;
        begin enc = pins; repeat (10) @(negedge slow); end
    endtask
    initial begin
        force dut.dataadr = 32'hff10;
        force dut.memwrite = 0;
        #40 btn = 0;
        settle;
        if (keys !== 16'h4100) $fatal(1,"idle/second keypad");
        matrix = 16'h8000;
        repeat (30) @(negedge slow);
        matrix = 0;
        settle;
        if (keys !== 16'h4100) $fatal(1,"bounce");
        expected = "1470258F369EABCD";
        for (i=0; i<16; i=i+1) begin
            matrix = 16'h8000 >> i;
            settle;
            if (keys !== {8'h41,expected[127-i*8 -: 8]} || solo_keys !== {8'h00,keys[7:0]})
                $fatal(1,"key index %d",i);
            if (dut.readdata !== {16'b0,keys}) $fatal(1,"key address");
            matrix = 0;
            settle;
            if (keys !== 16'h4100) $fatal(1,"release");
        end
        matrix = 16'h8001;
        settle;
        matrix = 1;
        settle;
        if (keys[7:0] !== 0) $fatal(1,"ambiguous");
        matrix = 0;
        settle;
        matrix = 1;
        settle;
        if (keys[7:0] !== "D") $fatal(1,"unlock");

        force dut.dataadr = 32'hff14;
        turn(8'h12); turn(8'h33); turn(8'h21); turn(0);
        if (counts !== 16'hff01 || solo_counts !== 1 || dut.readdata !== 32'hff01)
            $fatal(1,"opposite directions");
        enc = 2;
        repeat (2) @(negedge slow);
        turn(0); turn(2); turn(0); turn(3); turn(0);
        if (counts !== 16'hff01) $fatal(1,"bounce or invalid transitions");
        turn(8'h21); turn(8'h33); turn(8'h12); turn(0);
        if (counts !== 0) $fatal(1,"reverse");
        $display("KYPD + ENC OK");
        $finish;
    end
    initial #200000 $fatal(1,"timeout");
endmodule
