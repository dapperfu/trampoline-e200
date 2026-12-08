# Build the host tools, install goil, and build examples that already have a makefile.

.PHONY: all install clean all-examples

all:
	cp goil/galgas-sources/gtl-host.mk goil/galgas-sources/GTL/Makefile
	$(MAKE) -C goil/galgas-sources/GTL all
	$(MAKE) -C goil all
	$(MAKE) -C viper all

install:
	$(MAKE) -C goil install

clean:
	cp goil/galgas-sources/gtl-host.mk goil/galgas-sources/GTL/Makefile
	$(MAKE) -C goil/galgas-sources/GTL clean
	$(MAKE) -C goil clean
	$(MAKE) -C viper clean

# Walk examples/ for an existing Makefile or make.py. Do not run goil.
all-examples:
	MAKE="$(MAKE)" python3 make/build-existing-examples.py
