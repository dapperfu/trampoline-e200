cmake_minimum_required(VERSION 3.16)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR avr)
set(CMAKE_C_COMPILER avr-gcc)
set(CMAKE_CXX_COMPILER avr-g++)
set(CMAKE_ASM_COMPILER avr-gcc)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(Blink2_Buttons_CAN C CXX ASM)

set(CMAKE_OBJCOPY avr-objcopy)
set(AVRDUDE avrdude)

set(MCU atmega328p)
set(F_CPU 16000000UL)

get_filename_component(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
set(CORE "${REPO_ROOT}/machines/avr/arduino/cores/arduino")
set(GEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Blink2_Buttons_CAN")
set(OIL "${CMAKE_CURRENT_SOURCE_DIR}/Blink2_Buttons_CAN.oil")
set(TEMPLATES "${REPO_ROOT}/goil/templates")

set(COMMON_FLAGS
    "-mmcu=${MCU} -DF_CPU=${F_CPU} -Os -Wall -ffunction-sections -fdata-sections -DARDUINO=10809 -Wno-unused-but-set-variable")
set(CMAKE_C_FLAGS "${COMMON_FLAGS}")
set(CMAKE_CXX_FLAGS "${COMMON_FLAGS} -std=c++11 -fno-exceptions -fno-rtti")
set(CMAKE_ASM_FLAGS "-mmcu=${MCU} -DF_CPU=${F_CPU} -x assembler-with-cpp")

if(NOT PORT)
    if(DEFINED ENV{AVRDUDE_PORT} AND NOT "$ENV{AVRDUDE_PORT}" STREQUAL "")
        set(_Blink2_Buttons_CAN_port "$ENV{AVRDUDE_PORT}")
    else()
        set(_Blink2_Buttons_CAN_port "/dev/ttyACM0")
    endif()
    set(PORT "${_Blink2_Buttons_CAN_port}" CACHE STRING "Serial port for avrdude")
endif()

find_program(GOIL_PROGRAM goil)
if(GOIL_PROGRAM)
    set(GOIL "${GOIL_PROGRAM}")
else()
    set(GOIL "${REPO_ROOT}/goil/build/host/goil")
endif()

set(GEN_SRCS
    "${GEN_DIR}/tpl_app_config.c"
    "${GEN_DIR}/tpl_dispatch_table.c"
    "${GEN_DIR}/tpl_interrupts.c"
    "${GEN_DIR}/tpl_invoque.S")

add_custom_command(
    OUTPUT ${GEN_SRCS} "${GEN_DIR}/.goil-stamp"
    COMMAND "${GOIL}" --target=avr/arduino/uno --templates=${TEMPLATES} "${OIL}"
    COMMAND "${CMAKE_COMMAND}" -E touch "${GEN_DIR}/.goil-stamp"
    DEPENDS "${OIL}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "goil Blink2_Buttons_CAN.oil"
    VERBATIM)

set(C_SRCS
    "${REPO_ROOT}/os/tpl_os_kernel.c"
    "${REPO_ROOT}/os/tpl_os_timeobj_kernel.c"
    "${REPO_ROOT}/os/tpl_os_action.c"
    "${REPO_ROOT}/os/tpl_os_error.c"
    "${REPO_ROOT}/os/tpl_os_os_kernel.c"
    "${REPO_ROOT}/os/tpl_os_os.c"
    "${REPO_ROOT}/os/tpl_os_interrupt_kernel.c"
    "${REPO_ROOT}/os/tpl_os_task_kernel.c"
    "${REPO_ROOT}/os/tpl_os_alarm_kernel.c"
    "${REPO_ROOT}/os/tpl_os_event_kernel.c"
    "${REPO_ROOT}/os/tpl_os_resource_kernel.c"
    "${REPO_ROOT}/machines/avr/tpl_machine.c"
    "${CORE}/wiring.c"
    "${CORE}/hooks.c"
    "${CORE}/wiring_digital.c"
    "${CORE}/wiring_analog.c")

set(CPP_SRCS
    "${CORE}/main.cpp"
    "${CORE}/WMath.cpp"
    "${CORE}/WString.cpp"
    "${CORE}/abi.cpp"
    "${CORE}/new.cpp"
    "${CORE}/WInterrupts.c")

set(ASM_SRCS
    "${REPO_ROOT}/machines/avr/avr_switch_context.s"
    "${REPO_ROOT}/machines/avr/tpl_dispatch.S")

add_executable(Blink2_Buttons_CAN
    Blink2_Buttons_CAN.c
    mcp2515.c
    ${C_SRCS}
    ${CPP_SRCS}
    ${ASM_SRCS}
    ${GEN_SRCS})

set_source_files_properties(Blink2_Buttons_CAN.c mcp2515.c PROPERTIES
    COMPILE_OPTIONS "-std=gnu89;-Wextra;-Werror")
set_source_files_properties("${CORE}/WInterrupts.c" PROPERTIES LANGUAGE CXX)

target_include_directories(Blink2_Buttons_CAN PRIVATE
    "${GEN_DIR}"
    "${REPO_ROOT}/os"
    "${REPO_ROOT}/com"
    "${REPO_ROOT}/ioc"
    "${REPO_ROOT}/debug"
    "${REPO_ROOT}/machines/avr"
    "${CORE}"
    "${REPO_ROOT}/machines/avr/arduino/variants/standard")

target_link_options(Blink2_Buttons_CAN PRIVATE
    "-mmcu=${MCU}"
    "-Wl,--gc-sections"
    "-Wl,-Map=${CMAKE_BINARY_DIR}/Blink2_Buttons_CAN.map")
target_link_libraries(Blink2_Buttons_CAN PRIVATE m)

set_target_properties(Blink2_Buttons_CAN PROPERTIES
    OUTPUT_NAME Blink2_Buttons_CAN
    SUFFIX ".elf")

add_custom_command(
    OUTPUT "${CMAKE_BINARY_DIR}/Blink2_Buttons_CAN.hex"
    COMMAND "${CMAKE_OBJCOPY}" -O ihex -R .eeprom "$<TARGET_FILE:Blink2_Buttons_CAN>" "${CMAKE_BINARY_DIR}/Blink2_Buttons_CAN.hex"
    DEPENDS Blink2_Buttons_CAN
    COMMENT "Blink2_Buttons_CAN.hex"
    VERBATIM)

add_custom_target(hex ALL DEPENDS "${CMAKE_BINARY_DIR}/Blink2_Buttons_CAN.hex")

add_custom_target(flash
    COMMAND "${AVRDUDE}" -c arduino -p m328p -b 115200 -D -P "${PORT}"
            -U "flash:w:${CMAKE_BINARY_DIR}/Blink2_Buttons_CAN.hex:i"
    DEPENDS "${CMAKE_BINARY_DIR}/Blink2_Buttons_CAN.hex"
    USES_TERMINAL
    COMMENT "avrdude flash Blink2_Buttons_CAN.hex"
    VERBATIM)
