# trampoline-e200 — [Requirements](../requirements_html/html/index.html)

This tree is Trampoline, a static operating system whose API follows OSEK/VDX OS and AUTOSAR OS. The work in this project puts that operating system on the [NXP DEVKIT-MPC5744P](https://www.nxp.com/design/design-center/development-boards-and-designs/DEVKIT-MPC5744P) and uses the kit as a development-board item: board support for the MPC5744P, plus two examples a developer loads, runs, and watches.

The developer builds an example, loads the ELF onto the kit, and observes the user RGB LED or the CAN frames on the kit’s CAN connector. Protective limits stay as specified. The requirements that define the item are published from `reqs/` at the link in the header. [SSS001](../requirements_html/html/trampoline-e200/reqs/sss/SSS001.html) names the item. The operational concept is [OCD001](../requirements_html/html/trampoline-e200/reqs/ocd/OCD001.html).

Board support is specified at `machines/ppc/mpc5744p` and uses the shared e200 port already in `machines/ppc`. The processor the operating system schedules is one Power Architecture e200z4 core, running VLE. The MPC5744P also has a delayed-lockstep checker; that checker stays a hardware property. The operating system schedules exactly one core ([SSS007](../requirements_html/html/trampoline-e200/reqs/sss/SSS007.html)).

[SSS002](../requirements_html/html/trampoline-e200/reqs/sss/SSS002.html) assigns ASIL D to the board support and to both examples. That assignment is for this development-board item. No vehicle hazard analysis exists for it. Meeting that classification is a confirmation-measure outcome. These pages describe the intended use of the kit.

The example directories named below are the locations the software occupies ([SRS014](../requirements_html/html/trampoline-e200/reqs/srs/SRS014.html)). Firmware for those directories is a later change. Each example is built with `powerpc-unknown-eabi-clang` through both a Makefile and a CMakeLists.txt, and the link product is an ELF.

Both examples share the same fault behavior. Until the periodic tasks start, the user RGB LED stays off and the kit does not transmit on CAN. A detected fault, including expiry of the on-chip software watchdog, commands the safe state within 100 ms: the user RGB LED extinguished, the CAN controller silent, and the operating system shut down. The protection path and the shutdown path leave the periodic tasks stopped. The watchdog is enabled before those tasks run. Its timeout is a named constant. Memory protection is enabled while an example runs. Operating-system objects, stacks, and buffers are allocated statically.

## DasBlinkenLichts

Location: `examples/ppc/devkit-mpc5744p/dasblinkenlichts`.

### What it does

DasBlinkenLichts blinks the kit’s user RGB LED for as long as the example runs. The three colors are independent and continuous ([SSS005](../requirements_html/html/trampoline-e200/reqs/sss/SSS005.html)):

| Channel | Rate | Duty | Lit | Dark |
| --- | --- | --- | --- | --- |
| Red | 1 Hz | 50 percent | 500 ms | 500 ms |
| Green | 2 Hz | 50 percent | 250 ms | 250 ms |
| Blue | 4 Hz | 50 percent | 125 ms | 125 ms |

A 1 Hz blink with a 50 percent duty is one full lit-and-dark cycle each second, lit for half of that second. Green completes two such cycles each second. Blue completes four. The requirements state this as a toggle of that channel at the stated rate with a 50 percent duty cycle ([SRS006](../requirements_html/html/trampoline-e200/reqs/srs/SRS006.html), [SRS007](../requirements_html/html/trampoline-e200/reqs/srs/SRS007.html), [SRS008](../requirements_html/html/trampoline-e200/reqs/srs/SRS008.html)). [STD001](../requirements_html/html/trampoline-e200/reqs/std/STD001.html) is the test description for those rates and that duty.

Each color keeps its own period. On the LED the three square waves overlap, so the mix on the package changes as they run.

### How it works on the board

The DEVKIT-MPC5744P has one user RGB LED, reference designator D7 in the [NXP quick start guide](https://www.nxp.com/docs/en/quick-reference-guide/MPC5744P-DEV-KIT-REVB-QSG.pdf): one red, one green, and one blue die in a single package. That guide lists D7 on port pins PC11, PC12, and PC13. Schematic SCH-29333, the DEVKIT-MPC5744P drawing, marks this LED active-low. A channel lights when its GPIO is driven low and goes dark when the pin is at the inactive level.

Which of those three pins is red, green, or blue is taken from that schematic and cited with the drawing ([IRS004](../requirements_html/html/trampoline-e200/reqs/irs/IRS004.html)).

On the kit, the example runs under Trampoline on the one scheduled e200z4 core. Periodic activations on that core drive the three GPIOs. Each activation changes one channel so the waveform above appears on D7. Because the LED is active-low, “off” is the inactive pin level, and the safe state and the quiet interval before the periodic tasks start both leave D7 dark.

From reset until those periodic activations start, all three channels stay off. While the example runs, the three waveforms continue together. If a fault is detected, including watchdog expiry, all three channels go dark within 100 ms and stay dark. The specified output of this example is D7. The CAN identifiers `0xFA` and `0xFB` belong to the CAN counter.

A developer looking at the board sees D7. Red flashes once a second, green twice, blue four times, each color lit half the time. The OpenSDA adapter and the JTAG connector on the kit are the debug paths used to load the ELF that produces that pattern.

## CAN counter

Location: `examples/ppc/devkit-mpc5744p/can_counter`.

### What it does

The CAN counter emits two classical CAN 2.0 frames and no others ([SSS006](../requirements_html/html/trampoline-e200/reqs/sss/SSS006.html)). Identifiers are 11-bit. The nominal bit rate is 500 kbit/s ([IRS001](../requirements_html/html/trampoline-e200/reqs/irs/IRS001.html)).

Two tasks run the counters. Each identifier has its own task.

| Task | Period | Counter | CAN ID | DLC | Payload |
| --- | --- | --- | --- | --- | --- |
| First | 250 ms | `uint8`, wraps at 8 bits | `0xFA` | 1 | Byte 0 is the counter |
| Second | 100 ms | `uint16`, wraps at 16 bits | `0xFB` | 2 | Counter in big-endian order |

The `uint8` sequence is 0, 1, …, 255, then 0. The `uint16` sequence is 0, 1, …, 65535, then 0. Both counters wrap through zero at their type width ([SRS009](../requirements_html/html/trampoline-e200/reqs/srs/SRS009.html), [SRS010](../requirements_html/html/trampoline-e200/reqs/srs/SRS010.html), [SRS011](../requirements_html/html/trampoline-e200/reqs/srs/SRS011.html)). A value such as `0x1234` on `0xFB` is sent as byte 0 = `0x12` and byte 1 = `0x34`, which matches the e200 big-endian byte order ([IRS002](../requirements_html/html/trampoline-e200/reqs/irs/IRS002.html), [IRS003](../requirements_html/html/trampoline-e200/reqs/irs/IRS003.html)).

The examples transmit no identifier other than `0xFA` and `0xFB` ([SRS012](../requirements_html/html/trampoline-e200/reqs/srs/SRS012.html)). [STD002](../requirements_html/html/trampoline-e200/reqs/std/STD002.html) is the test description for the identifiers, periods, widths, wrap, lengths, and byte order.

### How it works on the board

The MPC5744P CAN controller is wired on the kit to an onboard transceiver and then to connector P5. The quick start guide names that bus CAN_0, on port pins PB0 and PB1, and gives P5 as:

| P5 pin | Signal |
| --- | --- |
| 1 | CANH |
| 2 | CANL |
| 3 | No connect |
| 4 | GND |

The same guide states that 12 V is required for CAN communication. With the kit powered that way, a listener on P5 sees the frames. Revision B of the kit uses an MC33901 transceiver for CAN_0. Revision E uses the MC33FS6522LAE PowerSBC physical layer for CAN_0. In both cases the frames on P5 are classical CAN 2.0 at 500 kbit/s, and the only identifiers are `0xFA` and `0xFB`.

Each counter is its own AUTOSAR extended task, with its own alarm, on the single scheduled core. The 250 ms alarm activates the `0xFA` task. That task increments the `uint8`, wraps it at 8 bits, and transmits one frame whose data length is 1 and whose single byte is the new count. The 100 ms alarm activates the `0xFB` task. That task increments the `uint16`, wraps it at 16 bits, and transmits one frame whose data length is 2, high byte first. At 500 kbit/s each frame is short relative to those periods, so the bus shows a steady 4 Hz stream of `0xFA` and a steady 10 Hz stream of `0xFB`.

From reset until those tasks start, the controller stays silent and D7 stays dark. While the example runs, the transceiver emits `0xFA` and `0xFB` only. On a detected fault the controller stops transmitting, the LED is extinguished, and the operating system shuts down within 100 ms. The protection path and the shutdown path leave both periodic tasks stopped.

The output under test on the kit is connector P5. A CAN listener there sees the 250 ms `uint8` stream and the 100 ms `uint16` stream described above.
