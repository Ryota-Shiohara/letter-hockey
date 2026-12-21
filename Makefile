# Host only. Run make -C soft separately for the FPGA.
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Werror -Isoft/include -Isoft
CORE = soft/common/field.c soft/common/input.c
VIEW = soft/common/display.c
VS = soft/versus/versus.c soft/versus/versus_view.c soft/versus/versus_io.c
SOLO = soft/solo/solo.c soft/solo/solo_view.c soft/solo/solo_io.c
MOCK = tests/common/mock_devices.c

.PHONY: test common versus solo integration
test: common versus solo integration

common: tests/common/field_test.c $(CORE) soft/common/keypad.c soft/common/rotary_enc.c
	$(CC) $(CFLAGS) $^ -o tests/common/field_test.exe
	./tests/common/field_test.exe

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
