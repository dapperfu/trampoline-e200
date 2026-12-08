# can_heartbeat

Two CAN heartbeats on an Arduino Uno (ATmega328P, 16 MHz) through an MCP2515. This example is a Trampoline application. It is not part of the e200 / DEVKIT-MPC5744P item.

The Uno has no CAN controller. The module is a 5 V MCP2515 with a TJA1050-style transceiver and its own 8 MHz crystal. Chip select is digital 10. SPI is mode 0 at 4 MHz. The MCP2515 INT pin is not used.

| Module pin | Uno pin | Port |
| --- | --- | --- |
| VCC | 5 V |  |
| GND | GND |  |
| CS | Digital 10 | PB2 |
| MOSI | Digital 11 | PB3 |
| MISO | Digital 12 | PB4 |
| SCK | Digital 13 | PB5 |
| INT | not connected |  |

Digital 13 is also the onboard LED, so that LED flickers while SPI runs. CANH and CANL go to the bus. Put 120 ohm termination at the two ends of the bus. This example does not configure termination.

Classical CAN 2.0, 11-bit identifiers, 500 kbit/s, data frames only. No other identifier is sent.

| Task | Period | CAN ID | DLC | Payload |
| --- | --- | --- | --- | --- |
| can_uint8_task | 500 ms (2 Hz) | 0x100 | 8 | Byte 0 is an 8-bit counter. Bytes 1-7 are 0. |
| can_uint16_task | 100 ms (10 Hz) | 0x101 | 8 | Bytes 0-1 are a 16-bit counter, high byte first. Bytes 2-7 are 0. |

Both counters start at 0. Each activation sends the current value, then adds 1. The 8-bit counter wraps after 255. The 16-bit counter wraps after 65535. The counter advances even when the transmit does not complete.

A listener checks loss by the counter, not by the arrival time alone. The next `0x100` byte 0 is one greater than the previous, modulo 256. The next `0x101` value is one greater than the previous, modulo 65536. A skipped number is a lost frame.

Timer1 compare-match A ticks every 10 ms. The 16-bit alarm is every 10 ticks. The 8-bit alarm is every 50 ticks. The first frame of each stream is one period after the timer starts. If the MCP2515 does not enter normal mode, the timer stays stopped and the example sends nothing.

The Uno Arduino port still keeps its Timer0 `SystemCounter` for `millis`. These alarms do not use that counter. Timer0 overflows about every 1.024 ms, which does not divide 100 ms.

## Tools

`avr-gcc`, `avr-libc`, `avrdude`, and `goil`. On Debian or Ubuntu the compiler and programmer packages are `gcc-avr`, `avr-libc`, and `avrdude`. Build `goil` from `goil/makefile-unix`, or put the `goil` binary on `PATH`. If `goil` is not on `PATH`, the build uses `goil/build/host/goil`.

## Make

From this directory:

```sh
make
make flash
```

`make flash` runs:

```sh
avrdude -c arduino -p m328p -b 115200 -D -P /dev/ttyACM0 -U flash:w:can_heartbeat.hex:i
```

The port is `make PORT=/dev/ttyUSB0 flash`, or the `AVRDUDE_PORT` environment variable, or `/dev/ttyACM0`.

`make clean` removes the generated OS sources, the objects, and `can_heartbeat.elf` / `can_heartbeat.hex`.

## CMake

```sh
cmake -S . -B build
cmake --build build
cmake --build build --target flash
```

The hex file is `build/can_heartbeat.hex`. Pass the port at configure time with `-DPORT=/dev/ttyUSB0`. With the Unix Makefiles generator, `make flash` inside `build` is the same target.

`make` writes `can_heartbeat.hex` in this directory and keeps its objects in `build/obj`. CMake writes `build/can_heartbeat.hex`. The two trees can share `build/`.
