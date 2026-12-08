# Host build and install of goil.
# make all configures build/host as a Release build for this machine.
# make install copies that binary to $(HOME)/.local/bin.

BUILD_DIR := build/host

.PHONY: all install clean

all:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_DIR)

install: all
ifeq ($(HOME),)
	$(error HOME is not set; make install needs it to locate ~/.local/bin)
else
	cmake --install $(BUILD_DIR) --prefix "$(HOME)/.local"
endif

clean:
	if [ -d $(BUILD_DIR) ]; then cmake --build $(BUILD_DIR) --target clean; fi
