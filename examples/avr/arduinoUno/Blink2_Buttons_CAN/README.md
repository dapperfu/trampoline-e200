# Blink2_Buttons_CAN

Two LEDs, four buttons, and one CAN status frame on an Arduino Uno (ATmega328P, 16 MHz) through an MCP2515 shield. This example is a Trampoline application. It is not part of the e200 / DEVKIT-MPC5744P item.

## LEDs

One task runs every 15.625 ms from a Timer1 compare-match alarm. That period is the half-cycle of a 32 Hz waveform. Each pin is a 50 percent duty square wave. The pins start low, and the first edge of each rate turns that LED on.

| Pin | Port | Rate | On | Off |
| --- | --- | --- | --- | --- |
| Digital 8 | PB0 | 32 Hz | 15.625 ms | 15.625 ms |
| Digital 9 | PB1 | 16 Hz | 31.25 ms | 31.25 ms |

Digital 8 and 9 need an external LED: pin, series resistor, cathode to ground. The pin sources the LED.

Digital 10 through 13 are the CAN shield SPI bus. They are not LED outputs. The onboard LED on digital 13 follows SCK while the shield is in use.

## Buttons

Digital 2 is an output driven low. It is the common sink for the four buttons. Digital 3 through 6 are inputs with the internal pull-ups on. Wire each button between its pin and digital 2. Pressed reads low. The internal pull-up limits the current into digital 2.

There is no extra debounce. Each 10 ms sample is the value on the bus.

## CAN

The Uno has no CAN controller. The module is a 5 V MCP2515 with a TJA1050-style transceiver and its own 8 MHz crystal. Chip select is digital 10. SPI is mode 0 at 4 MHz and stays enabled. The MCP2515 INT pin is not used.

| Module pin | Uno pin | Port |
| --- | --- | --- |
| VCC | 5 V |  |
| GND | GND |  |
| CS | Digital 10 | PB2 |
| MOSI | Digital 11 | PB3 |
| MISO | Digital 12 | PB4 |
| SCK | Digital 13 | PB5 |

CANH and CANL go to the bus. Put 120 ohm termination at the two ends of the bus. This example does not configure termination.

Classical CAN 2.0, 11-bit identifier, 500 kbit/s, one data frame. No other identifier is sent.

| Item | Value |
| --- | --- |
| Period | 10 ms |
| CAN ID | 0x210 (decimal 528) |
| DLC | 1 |
| Name | BUTTON_STATUS |

Byte 0, least significant bit first:

| Bit | Signal | 1 means |
| --- | --- | --- |
| 0 | ButtonD3 | Pin 3 pressed (pin reads low) |
| 1 | ButtonD4 | Pin 4 pressed (pin reads low) |
| 2 | ButtonD5 | Pin 5 pressed (pin reads low) |
| 3 | ButtonD6 | Pin 6 pressed (pin reads low) |
| 4-7 | unused | 0 |

`button_status.dbc` is the database for that frame, including `GenMsgCycleTime` of 10.

The transmit task is extended. It waits on `button_status_event`. An alarm sets that event every 10 ms. The task samples the pins, packs the bit fields, and sends. If the MCP2515 does not enter normal mode, the timer still runs, the LEDs still blink, and the task skips the transmit.

Timer1 compare-match A ticks every 625 us. The blink alarm is every 25 ticks. The button alarm is every 16 ticks. The first edge and the first frame are one period after the timer starts.

The Uno Arduino port still keeps its Timer0 `SystemCounter` for `millis`. These alarms do not use that counter. Timer0 overflows about every 1.024 ms, which does not divide 10 ms or 15.625 ms.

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
avrdude -c arduino -p m328p -b 115200 -D -P /dev/ttyACM0 -U flash:w:Blink2_Buttons_CAN.hex:i
```

The port is `make PORT=/dev/ttyUSB0 flash`, or the `AVRDUDE_PORT` environment variable, or `/dev/ttyACM0`.

`make clean` removes the generated OS sources, the objects, and `Blink2_Buttons_CAN.elf` / `Blink2_Buttons_CAN.hex`.

## CMake

```sh
cmake -S . -B build
cmake --build build
cmake --build build --target flash
```

The hex file is `build/Blink2_Buttons_CAN.hex`. Pass the port at configure time with `-DPORT=/dev/ttyUSB0`. With the Unix Makefiles generator, `make flash` inside `build` is the same target.

`make` writes `Blink2_Buttons_CAN.hex` in this directory and keeps its objects in `build/obj`. CMake writes `build/Blink2_Buttons_CAN.hex`. The two trees can share `build/`.
