# blink6

Six LEDs on an Arduino Uno (ATmega328P, 16 MHz). This example is a Trampoline application. It is not part of the e200 / DEVKIT-MPC5744P item.

One task runs every 15.625 ms from Timer1 compare-match A. That period is the half-cycle of a 32 Hz waveform. Each pin is a 50 percent duty square wave. The pins start low, and the first edge of each rate turns that LED on.

| Pin | Port | Rate | On | Off |
| --- | --- | --- | --- | --- |
| Digital 8 | PB0 | 32 Hz | 15.625 ms | 15.625 ms |
| Digital 9 | PB1 | 16 Hz | 31.25 ms | 31.25 ms |
| Digital 10 | PB2 | 8 Hz | 62.5 ms | 62.5 ms |
| Digital 11 | PB3 | 4 Hz | 125 ms | 125 ms |
| Digital 12 | PB4 | 2 Hz | 250 ms | 250 ms |
| Digital 13 | PB5 | 1 Hz | 500 ms | 500 ms |

Digital 13 is the Uno onboard LED. Digital 8 through 12 need an external LED: pin, series resistor, cathode to ground. The pin sources the LED.

The Uno Arduino port still keeps its Timer0 `SystemCounter` for `millis`. The blink alarm does not use that counter. Timer0 overflows about every 1.024 ms, which does not divide 15.625 ms.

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
avrdude -c arduino -p m328p -b 115200 -D -P /dev/ttyACM0 -U flash:w:blink6.hex:i
```

The port is `make PORT=/dev/ttyUSB0 flash`, or the `AVRDUDE_PORT` environment variable, or `/dev/ttyACM0`.

`make clean` removes the generated OS sources, the objects, and `blink6.elf` / `blink6.hex`.

## CMake

```sh
cmake -S . -B build
cmake --build build
cmake --build build --target flash
```

The hex file is `build/blink6.hex`. Pass the port at configure time with `-DPORT=/dev/ttyUSB0`. With the Unix Makefiles generator, `make flash` inside `build` is the same target.

`make` writes `blink6.hex` in this directory and keeps its objects in `build/obj`. CMake writes `build/blink6.hex`. The two trees can share `build/`.
