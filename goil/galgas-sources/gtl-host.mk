# Build the standalone GTL interpreter for the machine running make.
# Linux uses makefile-unix. macOS uses makefile-macosx.
#
# GTL is the TrampolineRTOS/GTL submodule, so this file is tracked in the
# parent repository. The root Makefile copies it to
# goil/galgas-sources/GTL/Makefile before building.

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Linux)
PLATFORM_DIR := makefile-unix
endif
ifeq ($(UNAME_S),Darwin)
PLATFORM_DIR := makefile-macosx
endif

ifeq ($(PLATFORM_DIR),)
$(error GTL has no native build directory for $(UNAME_S). Use makefile-unix on Linux or makefile-macosx on macOS.)
endif

.PHONY: all clean

all:
	python3 $(PLATFORM_DIR)/build.py

clean:
	python3 $(PLATFORM_DIR)/clean.py
