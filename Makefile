# Host only. Run make -C soft separately for the FPGA.
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Werror -Isoft/include -Isoft
CORE = soft/common/field.c soft/common/input.c
VIEW = soft/common/display.c
VS = soft/versus/versus.c soft/versus/versus_view.c soft/versus/versus_io.c
SOLO = soft/solo/solo.c soft/solo/solo_view.c soft/solo/solo_io.c
MOCK = tests/common/mock_devices.c

.PHONY: test common lcd lcd-rtl devices devices-rtl versus solo integration
test: common versus solo integration

common: tests/common/field_test.c $(CORE) | lcd devices
	$(CC) $(CFLAGS) $^ -o tests/common/field_test.exe
	./tests/common/field_test.exe

devices: tests/common/devices_test.c soft/common/keypad.c soft/common/rotary_enc.c soft/common/input.c
	$(CC) $(CFLAGS) -DDEVICE_TEST $^ -o tests/common/devices_test.exe
	./tests/common/devices_test.exe

devices-rtl: soft/program.dat
	iverilog -g2005 -s devices_tb -o tests/common/devices_tb.exe hard/top.v hard/mips.v hard/multdiv.v hard/parts.v hard/common/*.v hard/versus/versus_io.v hard/solo/solo_io.v tests/common/devices_tb.v
	cd soft && vvp ../tests/common/devices_tb.exe

lcd: tests/common/lcd_test.c soft/common/board.c $(VIEW)
	$(CC) $(CFLAGS) -DLCD_TEST $^ -o tests/common/lcd_test.exe
	./tests/common/lcd_test.exe

lcd-rtl: soft/program.dat
	iverilog -g2005 -s lcd_tb -o tests/common/lcd_tb.exe hard/top.v hard/mips.v hard/multdiv.v hard/parts.v tests/common/lcd_tb.v
	cd soft && vvp ../tests/common/lcd_tb.exe

versus: tests/versus/versus_test.c $(VS) $(VIEW) $(MOCK)
	$(CC) $(CFLAGS) $^ -o tests/versus/versus_test.exe
	./tests/versus/versus_test.exe

solo: tests/solo/solo_test.c $(SOLO) $(VIEW) $(MOCK)
	$(CC) $(CFLAGS) $^ -o tests/solo/solo_test.exe
	./tests/solo/solo_test.exe

integration: tests/common/app_test.c soft/common/app.c $(CORE) $(VIEW) $(VS) $(SOLO) $(MOCK)
	$(CC) $(CFLAGS) $^ -o tests/common/app_test.exe
	./tests/common/app_test.exe
	$(CC) -std=gnu99 -ffreestanding -Isoft/include -fsyntax-only soft/test.c
