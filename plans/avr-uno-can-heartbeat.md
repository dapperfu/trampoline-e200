# AVR Uno CAN heartbeats

Out of scope for the e200 / DEVKIT-MPC5744P item. No StrictDoc changes and no edits under `examples/ppc` or `reqs/`. This example does not implement `SSS006`, `SRS009`, or `SRS010`.

## Execution status

- [x] Save this plan to plans/avr-uno-can-heartbeat.md and commit it.
- [x] Add can_heartbeat.oil: Timer1 counter, 2 Hz and 10 Hz alarms, two tasks, can_spi resource.
- [ ] Add mcp2515.h and mcp2515.c: 8 MHz / 500 kbit/s init and one standard 8-byte transmit on TXB0.
- [ ] Add can_heartbeat.c: setup, uint8 task on ID 0x100, uint16 task on ID 0x101, counters advance even if transmit fails.
- [ ] Add the hand-written Makefile: goil, avr-gcc, hex, make flash via avrdude.
- [ ] Add CMakeLists.txt with the same sources, hex output, and flash target.
- [ ] Add the example README.
- [ ] Add .gitignore for goil output, build trees, and hex/elf/map.
- [ ] Build can_heartbeat.hex when goil and avr-gcc are installed. Do not flash.

## Decisions

- Trampoline on the Uno, same target as `examples/avr/arduinoUno/blink6`, with a hand-written Makefile and CMakeLists.txt. goil still generates the OS configuration. It does not generate `make.py`, and `BUILD = FALSE` so it does not overwrite the hand-written build files.
- Location: `examples/avr/arduinoUno/can_heartbeat`. This change is only that example.
- Generic MCP2515 module, 8 MHz crystal, chip select on D10 (PB2). SPI mode 0 at 4 MHz on D11, D12, and D13. The INT pin is unused.
- Classical CAN 2.0 at 500 kbit/s. 11-bit IDs. Data frames only.
- `0x100` every 500 ms (2 Hz): DLC 8, byte 0 is an 8-bit counter, bytes 1-7 are 0.
- `0x101` every 100 ms (10 Hz): DLC 8, bytes 0-1 are a 16-bit counter, high byte first, bytes 2-7 are 0.
- Both counters start at 0, transmit the current value, then add 1. They advance even when the transmit does not complete.
- Two basic tasks share `RESOURCE can_spi`. The 10 Hz task has the higher priority.
- Application source is C89 style. Compile those files with `-std=gnu89` because `machines/avr/tpl_machine.h` uses `//` and is pulled in by the generated `tpl_os.h`.
- `make flash` and a CMake `flash` target use `avrdude -c arduino -p m328p -b 115200 -D`. Port comes from `make PORT=...`, else `AVRDUDE_PORT`, else `/dev/ttyACM0`.

## Timing

The Arduino `SystemCounter` ticks about every 1.024 ms. 100 ms is not an integer number of those ticks, so the alarms do not use `SystemCounter`.

Timer1 CTC, prescaler 64, `OCR1A = 2499`:

`(2499 + 1) * 64 / 16000000 = 10 ms`

The 16-bit alarm cycle is 10 ticks. The 8-bit alarm cycle is 50 ticks. `ALARMTIME` equals `CYCLETIME`. Timer1 starts at the end of `setup()` only after the MCP2515 is in normal mode.

## Bit timing

500 kbit/s from the module's 8 MHz oscillator is 8 time quanta of 250 ns (`BRP = 0`): sync 1, prop 1, phase 1 = 3, phase 2 = 3, sample at 62.5 percent.

- `CNF1 = 0x00`
- `CNF2 = 0x90`
- `CNF3 = 0x02`

## Check

If `goil`, `avr-gcc`, and `avr-objcopy` are on `PATH`, run `make` in the example directory and confirm `can_heartbeat.hex` is produced. Do not install packages. Do not flash unless a board is attached. Do not run the AVR binary on the host.
