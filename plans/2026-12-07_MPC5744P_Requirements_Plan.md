# MPC5744P ASIL D requirements baseline

Requirements only. No C, assembly, OIL, linker scripts, or example Make/CMake files. Those builds are specified so a later implementation (Claude) can satisfy them. This baseline does not claim ISO 26262 compliance, certification, or an ASIL.

The existing PowerPC port lives in `machines/ppc` (shared e200 code plus `mpc5643l`, `mpc5510`, `mpc565`). Examples live in `examples/ppc`. New requirements name the same layout: `machines/ppc/mpc5744p` and `examples/ppc/devkit-mpc5744p/`.

Source directory is `reqs/` as requested (the repo rule’s default `requirements/` folder is not used). HTML, when generated, goes to `requirements_html/` and mirrors `reqs/`.

## Execution status

- [x] Before any requirement file, copy this plan to plans/2026-12-07_MPC5744P_Requirements_Plan.md and commit that file alone.
- [x] Add strictdoc.toml with sources in reqs/ and HTML in requirements_html/.
- [x] Write OCD001 and SSS001–SSS007.
- [ ] Write SRS001–SRS018 with SSS parents.
- [ ] Write IRS001–IRS005 with SRS or SSS parents.
- [ ] Write STP001 and STD001–STD004.
- [ ] Validate StrictDoc and generate HTML if strictdoc is installed. Do not add firmware or example build files.

## Assumptions fixed by this plan

Accepting the plan accepts these. They are written into the requirements, not left open.

1. ASIL D for the board support and both examples. No vehicle HARA exists; the item is this development-board software.
2. One OS core. Delayed lockstep stays a hardware property and is not a second scheduled core. `NUMBER_OF_CORES = 1` in the later OIL.
3. Safe state: user RGB LED off, FlexCAN not transmitting, AUTOSAR `ShutdownOS`.
4. Fault handling time interval is 100 ms from detection to safe state. This matches the fastest specified period. It is an allocation for this item, not a vehicle FTTI.
5. Red 1 Hz, green 2 Hz, blue 4 Hz, each 50 percent duty, continuous and independent, on the kit’s user RGB LED. Pin numbers are not invented; the IRS requires the later design to take them from the NXP DEVKIT-MPC5744P schematic and cite that drawing.
6. Two AUTOSAR extended tasks, each with its own alarm. 250 ms task: wrapping `uint8`, CAN ID `0xFA`. 100 ms task: wrapping `uint16`, CAN ID `0xFB`.
7. Classical CAN 2.0, 11-bit identifiers, nominal 500 kbit/s. `0xFA` DLC 1, payload byte 0 is the counter. `0xFB` DLC 2, uint16 big-endian (Motorola), matching the e200 byte order. No other IDs from these examples.
8. Memory protection on, stack monitoring on, SWT watchdog enabled. Watchdog expiry is a fault that enters the safe state. The timeout is a named constant checked against the range in the SRS; this plan does not pick a millisecond value.
9. Language constraints already in the repo rules, written as requirements: C89, MISRA C:2023 (2012 only where 2023 does not apply), no heap after initialization, no recursion, static OS objects only.
10. Example builds later use both Make and CMake and `powerpc-unknown-eabi-clang`, producing an ELF. This plan does not add those build files.

## Documents

One requirement per file. UID equals the file name. Sections follow the MIL-STD-498 contents for that data item; a section is not a requirement. Each requirement is one testable statement. `TITLE`, `STATEMENT`, and relations are immutable once committed. Parents:

- SRS parent is the SSS it allocates.
- IRS parent is the SRS or SSS it details.
- STD parent is the SRS or IRS it verifies.

OCD is operational concept text. It has no requirement UIDs.

### OCD — reqs/ocd/OCD001.sdoc

How a developer uses the kit: Trampoline on the DEVKIT-MPC5744P, DasBlinkenLichts, and the CAN counter. States that Cursor writes this baseline and implementation is a later change. Not a software requirement.

### SSS — system

- `SSS001` Item is Trampoline board support plus the two examples on the DEVKIT-MPC5744P.
- `SSS002` The item is assigned ASIL D, including both examples.
- `SSS003` Safe state is LED off, CAN silent, OS shut down.
- `SSS004` Detected faults reach the safe state within 100 ms.
- `SSS005` The user RGB LED blinks at 1 Hz, 2 Hz, and 4 Hz on red, green, and blue.
- `SSS006` The kit emits only CAN IDs `0xFA` and `0xFB` with the two counters.
- `SSS007` The OS schedules a single core.

### SRS — software

- `SRS001` Board support is added at `machines/ppc/mpc5744p` and uses the shared `machines/ppc` e200 port. Target is the MPC5744P e200z4 in VLE.
- `SRS002` OS objects, stacks, and buffers are allocated statically. No heap allocation after initialization.
- `SRS003` Application and board-support C is C89 and MISRA C:2023.
- `SRS004` Memory protection is enabled for the examples.
- `SRS005` A detected fault commands the safe state within the SSS004 interval.
- `SRS006` Red channel toggles at 1 Hz, 50 percent duty.
- `SRS007` Green channel toggles at 2 Hz, 50 percent duty.
- `SRS008` Blue channel toggles at 4 Hz, 50 percent duty.
- `SRS009` A dedicated task increments a wrapping uint8 every 250 ms and sends it as `0xFA`.
- `SRS010` A second task, not the `0xFA` task, increments a wrapping uint16 every 100 ms and sends it as `0xFB`.
- `SRS011` Both counters wrap at their type width without saturating.
- `SRS012` The examples do not transmit any CAN ID other than `0xFA` and `0xFB`.
- `SRS013` Each example has a Makefile and a CMakeLists.txt that build with `powerpc-unknown-eabi-clang`.
- `SRS014` Examples are `examples/ppc/devkit-mpc5744p/dasblinkenlichts` and `examples/ppc/devkit-mpc5744p/can_counter`.
- `SRS015` The software watchdog is enabled before the periodic tasks run. Expiry is a fault.
- `SRS016` Board support and examples use no recursion and no variable-length arrays.
- `SRS017` Protection and shutdown paths enter the safe state. They do not resume the periodic tasks.
- `SRS018` Until the periodic tasks start, the LED is off and CAN is not transmitting.

### IRS — interfaces

- `IRS001` Classical CAN, 11-bit IDs, 500 kbit/s nominal. Parent `SSS006`.
- `IRS002` `0xFA` is DLC 1 and byte 0 is the uint8 counter. Parent `SRS009`.
- `IRS003` `0xFB` is DLC 2 and the uint16 is big-endian. Parent `SRS010`.
- `IRS004` The three LED channels are the DEVKIT user RGB LED. The later design records the schematic pin assignment. Parent `SSS005`.
- `IRS005` The example link product is an ELF produced by `powerpc-unknown-eabi-clang`. Parent `SRS013`.

### STP and STD — verification, still documents, not test code

- `STP001` Verification of this item uses requirements-based tests, interface tests, and structural coverage with a 100 percent target for statement, branch, and MC/DC. Gaps need a test or a written justification. This document does not treat generated code as already verified.
- `STD001` Verifies `SRS006`, `SRS007`, `SRS008`: rates and duty.
- `STD002` Verifies `SRS009`, `SRS010`, `SRS011`, `SRS012`, `IRS002`, `IRS003`: IDs, periods, width, wrap, endianness.
- `STD003` Verifies `SRS005`, `SRS015`, `SRS017`: fault to safe state within 100 ms, including watchdog expiry.
- `STD004` Verifies `SRS013` and `IRS005`: both build systems invoke `powerpc-unknown-eabi-clang` and produce an ELF.

Each `.sdoc` carries title, version, and date. `STATEMENT` text is the whole requirement. Comments cite ISO 26262-6:2018 only as the process obligation. They do not say the software meets the standard.

`strictdoc.toml` points StrictDoc at `reqs/` and writes HTML under `requirements_html/`. After the sources exist, `strictdoc` validate and generate are run if the tool is installed. No hand edits to HTML.

## Tracking copy

This file is `plans/2026-12-07_MPC5744P_Requirements_Plan.md`. The date is the ISO 8601 calendar date of the plan (2026-12-07). `plans/` stays tracked. This copy is the traceability record. Do not start `reqs/` until this file is committed.

## Commits and regulatory trace

Follow `.cursor/rules/git/` on every commit. One new file per commit. Two exceptions:

- An `.sdoc` file and the HTML StrictDoc generates from that same file are committed together.
- When a TODO in this file is checked off, that checkoff is committed with the file that completes the TODO.

For each commit, in order:

1. If an `upstream` remote exists, fetch it and merge the upstream default branch before committing. If it does not exist, skip that step.
2. Set repository-local `user.name` to `"$(whoami) | Cursor.sh | Grok 4.7"` and `user.email` to `"$(whoami)@$(hostname).local"`.
3. Stage only the file for that commit, plus the paired HTML or the plan TODO checkoff when an exception above applies.
4. Message format: one-line summary, blank line, change lines prefixed with `- `, blank line, `Requirements:` section, blank line, `-----`, then the technical attribution.
5. Push if and only if a remote exists.

`Requirements:` lines use role `Specifies` and the UID of the requirement that commit adds. A file that specifies no requirement uses `Requirements:` then `- None`.

ISO 26262 change control: every commit’s `Justification` states the impact. These commits add the requirements baseline only. They do not change executable code, protective limits, or tests. The software is not described as compliant, certified, or as having met ASIL D.
