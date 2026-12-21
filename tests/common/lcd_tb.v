`timescale 1ns/1ps
// Run from soft/ with program.dat present. Drive the CPU bus to test LCD MMIO.
module lcd_tb;
    reg clk = 0;
    reg [3:0] btn = 3;
    wire [7:0] lcd;
    wire [3:0] led;
    reg [31:0] word;
    reg [7:0] received;
    integer bits;
    always #4 clk = ~clk;
    hockey_system dut(.clk_125mhz(clk), .btn(btn), .sw(4'b0), .lcd(lcd), .led(led),
                      .keys(16'b0), .counts(16'b0));

    always @(posedge lcd[3]) if (!lcd[0]) begin
        received = {received[6:0], lcd[1]};
        bits = bits + 1;
    end

    task send;
        input [9:0] value;
        begin
            @(negedge dut.clk_62p5mhz);
            bits = 0;
            word = {22'b0, value};
            force dut.memwrite = 1;
            @(negedge dut.clk_62p5mhz);
            force dut.memwrite = 0;
            if (value[9]) begin
                if (lcd[7:6] !== 2'b11) $fatal(1, "power");
            end else begin
                if (dut.readdata !== 1 || lcd[4] !== value[8]) $fatal(1, "busy/DC");
                @(posedge lcd[0]);
                #1;
                if (bits != 8 || received !== value[7:0]) $fatal(1, "SPI payload");
            end
            if (dut.readdata !== 0 || led !== 0) $fatal(1, "idle/LED");
        end
    endtask

    initial begin
        force dut.dataadr = 32'hff0c;
        force dut.writedata = word;
        force dut.memwrite = 0;
        #40 btn = 0;
        send(10'h200);
        send(10'h0a0);
        send(10'h020);
        send(10'h100);
        send(10'h1a5);
        send(10'h1ff);
        $display("LCD SPI OK");
        $finish;
    end
    initial #100000 $fatal(1, "timeout");
endmodule
