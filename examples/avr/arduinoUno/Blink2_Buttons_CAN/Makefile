# Arduino Uno Blink2_Buttons_CAN. goil generates the OS configuration.
# BUILD is false in Blink2_Buttons_CAN.oil, so goil does not replace this file.

EXAMPLE_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
REPO_ROOT := $(abspath $(EXAMPLE_DIR)/../../../..)

CC := avr-gcc
CXX := avr-g++
LD := avr-g++
OBJCOPY := avr-objcopy
AVRDUDE := avrdude

MCU := atmega328p
F_CPU := 16000000UL
TARGET_OIL := avr/arduino/uno
TEMPLATES := $(REPO_ROOT)/goil/templates

ifeq ($(GOIL),)
GOIL := $(shell command -v goil 2>/dev/null)
endif
ifeq ($(GOIL),)
GOIL := $(REPO_ROOT)/goil/build/host/goil
endif

ifeq ($(PORT),)
ifneq ($(AVRDUDE_PORT),)
PORT := $(AVRDUDE_PORT)
else
PORT := /dev/ttyACM0
endif
endif

CORE := $(REPO_ROOT)/machines/avr/arduino/cores/arduino
GEN_DIR := $(EXAMPLE_DIR)Blink2_Buttons_CAN
OBJ_DIR := $(EXAMPLE_DIR)build/obj
GEN_STAMP := $(GEN_DIR)/.goil-stamp

INCLUDES := \
	-I$(GEN_DIR) \
	-I$(REPO_ROOT)/os \
	-I$(REPO_ROOT)/com \
	-I$(REPO_ROOT)/ioc \
	-I$(REPO_ROOT)/debug \
	-I$(REPO_ROOT)/machines/avr \
	-I$(CORE) \
	-I$(REPO_ROOT)/machines/avr/arduino/variants/standard

CFLAGS := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -ffunction-sections -fdata-sections -DARDUINO=10809 -Wno-unused-but-set-variable
CXXFLAGS := $(CFLAGS) -std=c++11 -fno-exceptions -fno-rtti
ASFLAGS := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -x assembler-with-cpp
APP_CFLAGS := $(CFLAGS) -std=gnu89 -Wextra -Werror
LDFLAGS := -mmcu=$(MCU) -Wl,--gc-sections -Wl,-Map,$(EXAMPLE_DIR)Blink2_Buttons_CAN.map

C_SRCS := \
	$(REPO_ROOT)/os/tpl_os_kernel.c \
	$(REPO_ROOT)/os/tpl_os_timeobj_kernel.c \
	$(REPO_ROOT)/os/tpl_os_action.c \
	$(REPO_ROOT)/os/tpl_os_error.c \
	$(REPO_ROOT)/os/tpl_os_os_kernel.c \
	$(REPO_ROOT)/os/tpl_os_os.c \
	$(REPO_ROOT)/os/tpl_os_interrupt_kernel.c \
	$(REPO_ROOT)/os/tpl_os_task_kernel.c \
	$(REPO_ROOT)/os/tpl_os_alarm_kernel.c \
	$(REPO_ROOT)/os/tpl_os_event_kernel.c \
	$(REPO_ROOT)/os/tpl_os_resource_kernel.c \
	$(REPO_ROOT)/machines/avr/tpl_machine.c \
	$(GEN_DIR)/tpl_app_config.c \
	$(GEN_DIR)/tpl_dispatch_table.c \
	$(GEN_DIR)/tpl_interrupts.c \
	$(CORE)/wiring.c \
	$(CORE)/hooks.c \
	$(CORE)/wiring_digital.c \
	$(CORE)/wiring_analog.c

CPP_SRCS := \
	$(CORE)/main.cpp \
	$(CORE)/WMath.cpp \
	$(CORE)/WString.cpp \
	$(CORE)/abi.cpp \
	$(CORE)/new.cpp \
	$(CORE)/WInterrupts.c

ASM_SRCS := \
	$(REPO_ROOT)/machines/avr/avr_switch_context.s \
	$(REPO_ROOT)/machines/avr/tpl_dispatch.S \
	$(GEN_DIR)/tpl_invoque.S

APP_SRCS := \
	$(EXAMPLE_DIR)Blink2_Buttons_CAN.c \
	$(EXAMPLE_DIR)mcp2515.c

APP_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(notdir $(APP_SRCS)))
C_OBJS := $(patsubst %.c,$(OBJ_DIR)/%.o,$(notdir $(C_SRCS)))
CPP_OBJS := $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(notdir $(CPP_SRCS:.c=.cpp)))
ASM_OBJS := $(patsubst %.S,$(OBJ_DIR)/%.o,$(notdir $(ASM_SRCS:.s=.S)))
OBJS := $(APP_OBJS) $(C_OBJS) $(CPP_OBJS) $(ASM_OBJS)

.PHONY: all flash clean

all: $(EXAMPLE_DIR)Blink2_Buttons_CAN.hex

$(EXAMPLE_DIR)Blink2_Buttons_CAN.hex: $(EXAMPLE_DIR)Blink2_Buttons_CAN.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

$(EXAMPLE_DIR)Blink2_Buttons_CAN.elf: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS) -lm

$(GEN_STAMP): $(EXAMPLE_DIR)Blink2_Buttons_CAN.oil
	cd $(EXAMPLE_DIR) && $(GOIL) --target=$(TARGET_OIL) --templates=$(TEMPLATES) Blink2_Buttons_CAN.oil
	touch $@

define compile_app
$(OBJ_DIR)/$(notdir $(basename $(1))).o: $(1) $(GEN_STAMP)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(INCLUDES) $(APP_CFLAGS) -MMD -MP -c $$< -o $$@
endef

$(foreach src,$(APP_SRCS),$(eval $(call compile_app,$(src))))

define compile_c
$(OBJ_DIR)/$(notdir $(basename $(1))).o: $(1) $(GEN_STAMP)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(INCLUDES) $(CFLAGS) -MMD -MP -c $$< -o $$@
endef

$(foreach src,$(C_SRCS),$(eval $(call compile_c,$(src))))

define compile_cpp
$(OBJ_DIR)/$(notdir $(basename $(1:.c=.cpp))).o: $(1) $(GEN_STAMP)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(INCLUDES) $(CXXFLAGS) -MMD -MP -c $$< -o $$@
endef

$(foreach src,$(CPP_SRCS),$(eval $(call compile_cpp,$(src))))

define compile_asm
$(OBJ_DIR)/$(notdir $(basename $(1:.s=.S))).o: $(1) $(GEN_STAMP)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(INCLUDES) $(ASFLAGS) -MMD -MP -c $$< -o $$@
endef

$(foreach src,$(ASM_SRCS),$(eval $(call compile_asm,$(src))))

flash: $(EXAMPLE_DIR)Blink2_Buttons_CAN.hex
	$(AVRDUDE) -c arduino -p m328p -b 115200 -D -P $(PORT) -U flash:w:$(EXAMPLE_DIR)Blink2_Buttons_CAN.hex:i

clean:
	rm -rf $(EXAMPLE_DIR)build $(GEN_DIR) $(EXAMPLE_DIR)Blink2_Buttons_CAN.elf $(EXAMPLE_DIR)Blink2_Buttons_CAN.hex $(EXAMPLE_DIR)Blink2_Buttons_CAN.map

-include $(OBJ_DIR)/*.d
