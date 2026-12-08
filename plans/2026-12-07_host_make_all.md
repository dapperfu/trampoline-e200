# Host `make all` and goil install

Add a repository Makefile whose `all` target builds the host tools (goil, GTL, and viper), whose `all-examples` target builds only example directories that already have a Makefile or make.py, and a goil CMake build that installs the host binary to ~/.local/bin.

## Execution status

- [x] Save this plan to plans/2026-12-07_host_make_all.md
- [x] Add goil/CMakeLists.txt that builds the host release binary from file-list.json
- [x] Add goil/Makefile all, install to ~/.local/bin, and clean; ignore build/host and update goil/README.md
- [x] Add the GTL host makefile (tracked as goil/galgas-sources/gtl-host.mk; GTL is a submodule)
- [x] Add an all target to viper/Makefile that builds the existing ALL goal
- [x] Add the root Makefile with all, install, clean, and all-examples
- [x] Build goil, viper, and GTL, install goil to ~/.local/bin, and run all-examples

## What is already there

There is no Makefile at the repository root. Goil and GTL are generated C++ programs. Each one is compiled today by a per-platform Python builder: `goil/makefile-unix/build.py` on Linux and `goil/makefile-macosx/build.py` on macOS. Those scripts install to `/usr/local/bin` with sudo. The source list and include paths live in `goil/build/output/file-list.json`. Paths in that file are relative to `goil/makefile-unix`.

Viper already builds from `viper/Makefile`. Its goal is named `ALL`, so `make all` in that directory does nothing useful.

Checked-in example builds are only these four Makefiles. No `make.py` is checked in.

- `examples/arm/nxt/simple/Makefile`, plus `demo_car` and `bluetooth2_trampoline` (default goal is `hex`, base path is `/trampoline`, compiler is `arm-none-eabi-gcc`)
- `examples/cortex-a-r/armv7/bcm2836/rpi2/lonely/Makefile` (goal `all`, compiler is `arm-none-eabi-as`)

The per-platform Python builders stay as they are.

## Root Makefile

Add `Makefile` at the repository root. Default goal is `all`. It runs, in order:

1. `make -C goil/galgas-sources/GTL all`
2. `make -C goil all`
3. `make -C viper all`

`install` delegates to `make -C goil install`. `clean` delegates to the `clean` target in those three directories.

`all-examples` walks only `examples/`. The walk is `make/build-existing-examples.py`, run by the root target. It skips directories named `build` or `.obj`. In a directory that contains `make.py`, it runs `python3 make.py` (that script's default goal is already `all`) and does not also run `make`. In a directory that contains only `Makefile`, `makefile`, or `GNUmakefile`, it runs `$(MAKE) -C` that directory with no goal, so both `all` and `ALL`/`hex` default goals run. It enters every match. If any build returns non-zero, it prints those directories and the root target fails. It does not run goil and does not generate a build.

On this tree that enters the four Makefiles above. They need an ARM cross compiler, and the NXT files still point at `/trampoline`. A missing toolchain is a failed example build, not a bug in the walker.

## Goil CMake and install

Add `goil/CMakeLists.txt`. It reads `build/output/file-list.json`, resolves each `SOURCES_DIR` entry from `makefile-unix`, and compiles the listed sources for the machine running CMake.

- Linux: the release flags from `goil/build/libpm/python-makefiles/unix_gcc_tools.py` and `goil/build/libpm/python-makefiles/default_build_options.py`, including `-O2`, `-std=c++17`, and `-Werror`.
- macOS: the same warnings, `-O1`, and the host architecture (`arm64` or `x86_64`).
- Windows with gcc/g++ (MinGW or MSYS): `.exe` comes from CMake. Cygwin and native Windows link `Comdlg32`, matching the Python builder. MSVC is rejected, because these generated sources are built with gcc/g++.

`goil/Makefile` configures `goil/build/host` as `Release` and builds it. `install` depends on `all` and runs `cmake --install` with prefix `$(HOME)/.local`, so the binary lands in `~/.local/bin/goil` without sudo. If `HOME` is empty, `install` stops. `clean` cleans that build directory when it exists.

The installed program is the release `goil` only. Templates are not copied. Goil still needs `--templates` or `GOIL_TEMPLATES`, as described in `goil/goil.1`. Viper and GTL are not installed.

Ignore `goil/build/host/` in `goil/.gitignore`. The generated sources under `goil/build/output` and `goil/build/libpm` stay tracked. Add a short "build on this machine" section at the top of `goil/README.md` for `make`, `make install`, and the CMake file. Leave the existing per-platform instructions below that.

If `-Werror` fails on this compiler, keep the warning set and add only the specific `-Wno-` flag the compiler requires. Do not edit the generated C++ to silence it.

## GTL and viper

GTL is the `goil/galgas-sources/GTL` submodule of https://github.com/TrampolineRTOS/GTL.git. A Makefile committed inside that submodule would move the gitlink to a commit that is not on that remote. The host makefile is tracked as `goil/galgas-sources/gtl-host.mk`. The root `all` and `clean` targets copy it to `goil/galgas-sources/GTL/Makefile` and then run `make` there.

`all` runs `python3 makefile-unix/build.py` on Linux and `python3 makefile-macosx/build.py` on macOS. Those scripts already `chdir` to their own directory and build the `gtl` binary. Any other `uname` stops with an error that names the system. `clean` runs the matching `clean.py`. GTL does not get a second CMake file.

`.gitmodules` sets `ignore = untracked` for that submodule so the copied Makefile is not reported as a submodule change.

In `viper/Makefile`, add `all: ALL` after the existing `ALL` rule so the default `make` behavior stays the same and `make all` builds viper.

## Check

- `make -C goil all` produces the release `goil` binary, and `make -C goil install` copies it to `~/.local/bin/goil`.
- `make -C viper all` produces `viper/viper`.
- `make -C goil/galgas-sources/GTL all` produces the `gtl` binary in the platform directory.
- `make all-examples` prints the four example directories and runs their default goals. Missing ARM tools fail those builds and fail the target after the others have been attempted.
