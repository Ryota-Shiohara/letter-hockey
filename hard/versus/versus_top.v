`timescale 1ns/1ps
// B: 対戦モード専用トップ (Zybo Z7-20)。
// 左から ioa=P2 KYPD, iob=P2 ENC, ioc=P1 ENC, iod=P1 KYPD。
module versus_top(
    input wire clk_125mhz,
    input wire [3:0] sw, btn,
    output wire [3:0] led,
    output wire [7:0] lcd,
    output wire [3:0] ioa_lo,   // P2 KYPD 列選択
    input wire [3:0] ioa_hi,    // P2 KYPD 行
    input wire [3:0] iob,       // P2 ENC {SW,BTN,B,A}
    input wire [3:0] ioc,       // P1 ENC {SW,BTN,B,A}
    output wire [3:0] iod_lo,   // P1 KYPD 列選択
    input wire [3:0] iod_hi     // P1 KYPD 行
);
    wire clk, reset;
    wire [15:0] keys, counts;

    hockey_system system_core(
        .clk_125mhz(clk_125mhz), .sw(sw), .btn(btn), .led(led), .lcd(lcd),
        .keys(keys), .counts(counts), .clk_62p5mhz(clk), .reset(reset)
    );

    // 下位がID 0 (P1、画面右)、上位がID 1 (P2、画面左)。
    versus_io devices(
        .clk(clk), .reset(reset),
        .rows({ioa_hi, iod_hi}), .cols({ioa_lo, iod_lo}),
        .enc({iob, ioc}), .keys(keys), .counts(counts)
    );
endmodule
