`timescale 1ns/1ps
// 端子 -> versus_top -> CPUの読出し値まで、左右の割り当てを確認する。
module versus_top_tb;
    reg clk = 0;
    reg [3:0] btn = 3, iob = 0, ioc = 0;
    reg [15:0] left = 0, right = 0;     // 押下中のキー (列順 7,B,D,E)
    wire [3:0] ioa_lo, iod_lo;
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

    versus_top dut(.clk_125mhz(clk), .sw(4'b0), .btn(btn),
        .ioa_lo(ioa_lo), .ioa_hi(rows(ioa_lo, left)), .iob(iob), .ioc(ioc),
        .iod_lo(iod_lo), .iod_hi(rows(iod_lo, right)));
    defparam dut.devices.k0.COLUMN_CYCLES=6, dut.devices.k1.COLUMN_CYCLES=6;
    defparam dut.devices.e0.STABLE_CYCLES=4, dut.devices.e1.STABLE_CYCLES=4;

    task check;
        input [31:0] address, value;
        begin
            force dut.system_core.dataadr = address;
            #1 if (dut.system_core.readdata !== value) begin
                $display("NG %h: %h, expected %h", address, dut.system_core.readdata, value);
                $fatal(1);
            end
        end
    endtask
    task settle;
        begin repeat (170) @(negedge dut.clk); end
    endtask
    task turn;
        input [1:0] p2, p1;
        begin
            iob = {2'b11, p2};          // ボタン・スイッチの状態は影響しない
            ioc = {2'b00, p1};
            repeat (10) @(negedge dut.clk);
        end
    endtask

    initial begin
        force dut.system_core.memwrite = 0;
        #40 btn = 0;
        settle;
        check(32'hff10, 0);
        expected = "1470258F369EABCD";
        for (i = 0; i < 16; i = i + 1) begin
            right = 16'h8000 >> i;      // iod = P1 = 下位
            settle;
            check(32'hff10, {24'b0, expected[127-i*8 -: 8]});
            left = 16'h0001 << i;       // ioa = P2 = 上位。同時押し
            settle;
            check(32'hff10, {16'b0, expected[i*8 +: 8], expected[127-i*8 -: 8]});
            right = 0;
            settle;
            check(32'hff10, {16'b0, expected[i*8 +: 8], 8'b0});
            left = 0;
            settle;
        end
        turn(0,2); turn(0,3); turn(0,1); turn(0,0);
        check(32'hff14, 32'h0001);      // ioc = P1 時計回り
        turn(2,0); turn(3,0); turn(1,0); turn(0,0);
        check(32'hff14, 32'h0101);      // iob = P2 時計回り
        turn(1,2); turn(3,3); turn(2,1); turn(0,0);
        check(32'hff14, 32'h0002);      // 同時に逆方向
        $display("VERSUS TOP OK");
        $finish;
    end
    initial #400000 begin $display("timeout"); $fatal(1); end
endmodule
