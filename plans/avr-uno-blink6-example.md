# AVR Uno blink6

Out of scope for the e200 / DEVKIT-MPC5744P item. No StrictDoc changes and no edits under `examples/ppc` or `reqs/`.

## Execution status

- [x] Save this plan to plans/avr-uno-blink6-example.md and commit it.
- [x] Add TIMER1_COMPA to the Uno interrupt source enum.
- [x] Add blink6.oil and C89-style blink6.c (Timer1 CTC, one task, PORTB masks).
- [x] Add the hand-written Makefile: goil, avr-gcc, hex, make flash via avrdude.
- [x] Add CMakeLists.txt with the same sources, hex output, and flash target.
- [ ] Add the example README and .gitignore.
- [ ] Build blink6.hex when goil and avr-gcc are installed.

## Decisions

- Trampoline on the Uno, same target as `examples/avr/arduinoUno/blink`, with a hand-written Makefile and CMakeLists.txt. goil still generates the OS configuration. It does not generate `make.py`, and `BUILD = FALSE` so it does not overwrite the hand-written build files.
- Full cycles at 50 percent duty. 1 Hz is 500 ms on and 500 ms off.
- Pins, fast to slow: D8 = 32 Hz, D9 = 16 Hz, D10 = 8 Hz, D11 = 4 Hz, D12 = 2 Hz, D13 = 1 Hz. D13 is the onboard LED.
- Active high. D8-D13 start low. Each LED's first edge turns it on, at the end of its own first dark half.
- `make flash` and a CMake `flash` target use `avrdude -c arduino -p m328p -b 115200 -D`. Port comes from `make PORT=...`, else `AVRDUDE_PORT`, else `/dev/ttyACM0`.
- Application source is C89 style in `blink6.c`. Compile that file with `-std=gnu89` because `machines/avr/tpl_machine.h` uses `//` and is pulled in by the generated `tpl_os.h`. `-std=c89` rejects those headers. The application file itself stays free of C99 syntax.
- Location: `examples/avr/arduinoUno/blink6`. This change is only blink6.

## Timing

The Arduino `SystemCounter` ticks about every 1.024 ms (`machines/avr/arduino/cores/arduino/wiring.c`). 15.625 ms is not an integer number of those ticks, so the blink alarm does not use `SystemCounter`.

Timer1 CTC, prescaler 8, `OCR1A = 31249`:

`(31249 + 1) * 8 / 16000000 = 15.625 ms`

That is the 32 Hz half-period. One autostart alarm with `ALARMTIME = 1` and `CYCLETIME = 1` activates one basic task on every tick. The task toggles PORTB bits:

- PB0 (D8, 32 Hz) every tick
- PB1 (D9, 16 Hz) every 2 ticks
- PB2 (D10, 8 Hz) every 4
- PB3 (D11, 4 Hz) every 8
- PB4 (D12, 2 Hz) every 16
- PB5 (D13, 1 Hz) every 32

One task, stack 256 bytes. Six stacks do not fit comfortably in the 2048-byte SRAM.

`setup()` runs from `machines/avr/arduino/cores/arduino/main.cpp` before `StartOS`, with C linkage. It drives PB0-PB5 as outputs, leaves them low, and takes Timer1 off the PWM mode that `init()` sets. Compare-match interrupts stay masked until `StartOS` enables interrupts. The Uno target always includes `SystemCounter`. goil generates `trampolineSystemCounter()` for the Timer0 overflow in `wiring.c`. The LED alarm uses `blink_counter` on `TIMER1_COMPA`, not `SystemCounter`.

## Files

- `goil/templates/config/avr/arduino/uno/interruptSources.oil`: add `TIMER1_COMPA` next to `TIMER1_OVF`. The Arduino counter template already emits `ISR(SOURCE_vect)` for a non-system counter, which becomes `ISR(TIMER1_COMPA_vect)`.
- `examples/avr/arduinoUno/blink6/blink6.oil`: `STATUS = STANDARD`, `SYSTEM_CALL = TRUE`, `BUILD = FALSE`, one app mode, counter `blink_counter` with `SOURCE = TIMER1_COMPA`, one alarm, one task `blink6_task`.
- `examples/avr/arduinoUno/blink6/blink6.c`: `setup()` and `TASK(blink6_task)`. Block comments only. Declarations at the top of each block.
- `examples/avr/arduinoUno/blink6/Makefile` and `CMakeLists.txt`: both run `goil --target=avr/arduino/uno --templates=../../../../goil/templates/ blink6.oil`, then compile with `avr-gcc` / `avr-g++` (`-mmcu=atmega328p -DF_CPU=16000000UL`). Link product `blink6.elf`. `avr-objcopy -O ihex` writes `blink6.hex`. `flash` depends on the hex file and runs the avrdude line above.
- Sources linked, matching the Uno Arduino port: generated files under `blink6/` (`tpl_app_config.c`, `tpl_dispatch_table.c`, `tpl_invoque.S`, `tpl_interrupts.c`), the OSEK kernel and task/alarm/interrupt/resource services (`tpl_os_resource_kernel.c` is required by the generated dispatch table), `machines/avr/tpl_machine.c`, `avr_switch_context.s`, `tpl_dispatch.S`, and the Arduino core files that port already builds (`main.cpp`, `wiring.c`, `hooks.c`, `wiring_digital.c`, `wiring_analog.c`, `WInterrupts.c`, `WMath.cpp`, `WString.cpp`, `abi.cpp`, `new.cpp`).
- `blink6.c` flags: `-std=gnu89 -Wall -Wextra -Werror`. Kernel and Arduino files keep the port's existing flags (`-Os -Wall -ffunction-sections -fdata-sections`, C++ as the core already uses). Link with `-Wl,--gc-sections`.
- `examples/avr/arduinoUno/blink6/README.md`: pin table, external LED wiring for D8-D12 (pin high, resistor, cathode to ground), D13 onboard, `make` / `cmake -S . -B build && cmake --build build`, and `make flash`. Tools: `avr-gcc`, `avr-libc`, `avrdude`, and `goil`. State that this example is not part of the e200 item.
- `examples/avr/arduinoUno/blink6/.gitignore`: generated `blink6/` directory, `build/`, `*.elf`, `*.hex`, `*.map`, CMake cache files.

## Check

If `goil`, `avr-gcc`, and `avr-objcopy` are on `PATH`, run `make` in the example directory and confirm `blink6.hex` is produced. Do not install packages with sudo. Flash only if a board is attached. No host execution of the AVR binary.
