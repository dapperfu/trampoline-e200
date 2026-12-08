# AVR Uno blink6 buttons and CAN

Revised: the example is `examples/avr/arduinoUno/Blink2_Buttons_CAN`. Digital 8 blinks at 32 Hz and digital 9 at 16 Hz. Digital 10 through 13 stay the MCP2515 SPI bus. SPI stays enabled after init.

Out of scope for the e200 / DEVKIT-MPC5744P item. No StrictDoc changes and no edits under `examples/ppc`, `reqs/`, `examples/avr/arduinoUno/blink6`, or `examples/avr/arduinoUno/can_heartbeat`.

## Execution status

- [x] Save this plan to plans/avr-uno-blink6-buttons-can.md and commit it.
- [x] Add blink6_buttons.oil: 625 us Timer1 counter, blink alarm, cyclic SETEVENT, portb resource, extended button task.
- [x] Add blink6_buttons.c: LED shadow at blink6 rates, D2 sink, D3-D6 pull-ups, bit-field pack, WaitEvent transmit of ID 0x210.
- [x] Add mcp2515.h and mcp2515.c: 500 kbit/s init, DLC 1 transmit, SPE cleared so D10-D13 return to GPIO.
- [x] Add button_status.dbc for ID 0x210 with four 1-bit signals and a 10 ms cycle time.
- [x] Add Makefile, CMakeLists.txt, and .gitignore, linking tpl_os_event_kernel.c.
- [x] Add the example README with pins, rates, glitch note, DBC, and build/flash.
- [x] Build blink6_buttons.hex when goil and avr-gcc are installed. Do not flash.

## Decisions

- Trampoline on the Uno, same target as `examples/avr/arduinoUno/blink6`, with a hand-written Makefile and CMakeLists.txt. goil still generates the OS configuration. It does not generate `make.py`, and `BUILD = FALSE` so it does not overwrite the hand-written build files.
- Buttons: D2 (PD2) is an output driven low, the common sink. D3-D6 (PD3-PD6) are inputs with the internal pull-ups on. Each button wires from its pin to D2. Pressed reads low. The internal pull-up limits the current into D2.
- CAN wiring: same MCP2515 hookup as can_heartbeat. CS D10 (PB2), MOSI D11 (PB3), MISO D12 (PB4), SCK D13 (PB5). Module crystal 8 MHz, classical CAN 2.0, 11-bit ID, 500 kbit/s, one-shot transmit on TXB0. Bit timing bytes stay `CNF1 = 0x00`, `CNF2 = 0x90`, `CNF3 = 0x02`.
- LEDs stay on D8-D13 with the blink6 toggle masks and the same on/off times (32, 16, 8, 4, 2, and 1 Hz, 50 percent, pins start low, first edge turns each LED on). D8 and D9 are GPIO the whole time. D10-D13 follow that schedule and leave it only while SPI is enabled for a transfer.
- One cyclic OSEK event. An autostart extended task waits on `button_status_event`. A cyclic alarm sets that event every 10 ms. The task clears the event, samples the four pins, and transmits.
- Payload is one byte, DLC 1, ID `0x210` (decimal 528). C bit-fields hold the sample. The transmitted byte is packed explicitly so the layout does not depend on how avr-gcc allocates bit-fields: bit 0 pin 3, bit 1 pin 4, bit 2 pin 5, bit 3 pin 6. Value 1 means pressed. Bits 4-7 are 0.
- No extra debounce. Each 10 ms sample is what goes on the bus. No `0x100` or `0x101` heartbeats.
- If the MCP2515 does not enter normal mode, Timer1 still runs and the LEDs still blink. The button task still waits on the event and skips the transmit.
- Application source is C89 style. Compile those files with `-std=gnu89` because `machines/avr/tpl_machine.h` uses `//` and is pulled in by the generated `tpl_os.h`.
- `make flash` and a CMake `flash` target use `avrdude -c arduino -p m328p -b 115200 -D`. Port comes from `make PORT=...`, else `AVRDUDE_PORT`, else `/dev/ttyACM0`.

## Timing

Timer0 `SystemCounter` is about 1.024 ms, which divides neither 10 ms nor 15.625 ms. Timer1 is the only counter source already wired for this board in `goil/templates/config/avr/arduino/uno/interruptSources.oil`.

One Timer1 CTC tick of 625 us divides both periods. Prescaler 8, `OCR1A = 1249`:

`(1249 + 1) * 8 / 16000000 = 625 us`

- `blink_alarm` cycle 25 ticks = 15.625 ms. Same half-period as `examples/avr/arduinoUno/blink6/blink6.c`. The task body keeps that file's mask logic (`tick & 1`, `& 3`, `& 7`, `& 15`, `& 31`).
- `button_alarm` cycle 16 ticks = 10 ms. `ACTION = SETEVENT` on `button_task` / `button_status_event`.

Both alarms autostart with `ALARMTIME` equal to `CYCLETIME`, so the first edge and the first frame are one period after the timer starts. The timer starts at the end of `setup()`, after the MCP2515 init attempt. Global interrupts stay off until `StartOS`.

## Pins during SPI

A shadow byte holds the six LED levels. `blink6_task` updates the shadow and writes it to PB0-PB5. Both that task and `button_task` take `RESOURCE portb`, so a transfer and a LED edge do not interleave.

`button_task` enables the SPI master only for the transfer, then clears `SPE` and writes the shadow back. With `SPE` set, the ATmega328P overrides MOSI and SCK, MISO is an input, and D10 is chip select. After `SPE` is cleared, D10-D13 are GPIO again. An edge that comes due during the transfer is applied when the resource is released, so the blink schedule does not drop a toggle. The notch is the SPI burst (on the order of 100 us, or up to about 1 ms if TXB0 stays busy).

`blink6_task` priority is 2. `button_task` priority is 1. The resource ceiling keeps the transfer from interleaving with a LED update.

## Check

If `goil`, `avr-gcc`, and `avr-objcopy` are on `PATH`, run `make` in the example directory and confirm `blink6_buttons.hex` is produced. Do not install packages. Do not flash unless a board is attached. Do not run the AVR binary on the host.
