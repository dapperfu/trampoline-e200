cmake_minimum_required(VERSION 3.19)

# Host build of goil. Picks gcc/g++ for the machine running CMake.
# Source list matches goil/build/output/file-list.json, the same list the
# per-platform Python builders compile. Paths in that file are relative to
# goil/makefile-unix.

if(NOT CMAKE_C_COMPILER AND NOT DEFINED ENV{CC})
  set(CMAKE_C_COMPILER gcc)
endif()
if(NOT CMAKE_CXX_COMPILER AND NOT DEFINED ENV{CXX})
  set(CMAKE_CXX_COMPILER g++)
endif()

if(APPLE AND NOT CMAKE_OSX_ARCHITECTURES)
  set(CMAKE_OSX_ARCHITECTURES "${CMAKE_HOST_SYSTEM_PROCESSOR}" CACHE STRING
      "Architecture of the machine running CMake" FORCE)
endif()

project(goil LANGUAGES C CXX)

if(MSVC)
  message(FATAL_ERROR
    "goil is built with gcc or g++. On Windows use MinGW or MSYS.")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(GOIL_LIST "${CMAKE_CURRENT_SOURCE_DIR}/build/output/file-list.json")
set(GOIL_PLATFORM_DIR "${CMAKE_CURRENT_SOURCE_DIR}/makefile-unix")
file(READ "${GOIL_LIST}" GOIL_JSON)

string(JSON GOIL_DIR_COUNT LENGTH "${GOIL_JSON}" SOURCES_DIR)
math(EXPR GOIL_DIR_LAST "${GOIL_DIR_COUNT} - 1")
set(GOIL_INCLUDE_DIRS "")
foreach(index RANGE ${GOIL_DIR_LAST})
  string(JSON rel_dir GET "${GOIL_JSON}" SOURCES_DIR ${index})
  get_filename_component(abs_dir "${GOIL_PLATFORM_DIR}/${rel_dir}" ABSOLUTE)
  if(IS_DIRECTORY "${abs_dir}")
    list(APPEND GOIL_INCLUDE_DIRS "${abs_dir}")
  endif()
endforeach()

string(JSON GOIL_SOURCE_COUNT LENGTH "${GOIL_JSON}" SOURCES)
math(EXPR GOIL_SOURCE_LAST "${GOIL_SOURCE_COUNT} - 1")
set(GOIL_SOURCES "")
foreach(index RANGE ${GOIL_SOURCE_LAST})
  string(JSON source_name GET "${GOIL_JSON}" SOURCES ${index})
  set(found_source "")
  foreach(include_dir IN LISTS GOIL_INCLUDE_DIRS)
    if(EXISTS "${include_dir}/${source_name}")
      set(found_source "${include_dir}/${source_name}")
      break()
    endif()
  endforeach()
  if(found_source STREQUAL "")
    message(FATAL_ERROR "goil source not found: ${source_name}")
  endif()
  list(APPEND GOIL_SOURCES "${found_source}")
endforeach()

add_executable(goil ${GOIL_SOURCES})
target_include_directories(goil PRIVATE ${GOIL_INCLUDE_DIRS})

if(APPLE)
  set(GOIL_RELEASE_OPT -O1)
else()
  set(GOIL_RELEASE_OPT -O2)
endif()

# Same order as generic_galgas_makefile.py: release, then common, then language.
target_compile_options(goil PRIVATE
  $<$<CONFIG:Release>:${GOIL_RELEASE_OPT}>
  $<$<CONFIG:Release>:-DDO_NOT_GENERATE_CHECKINGS>
  $<$<CONFIG:Release>:-Wunused-variable>
  $<$<CONFIG:Debug>:-g>
  -Wconversion
  -Wall
  -Werror
  -Wno-trigraphs
  -Wreturn-type
  -Wformat
  -Wsign-compare
  -Wpointer-arith
  -ansi
  -W
  -Wshadow
  -Wwrite-strings
  -ffunction-sections
  -fdata-sections
  $<$<COMPILE_LANGUAGE:CXX>:-std=c++17>
  $<$<COMPILE_LANGUAGE:CXX>:-Woverloaded-virtual>
  $<$<COMPILE_LANGUAGE:CXX>:-Weffc++>
  $<$<COMPILE_LANGUAGE:CXX>:-Wsign-promo>
  $<$<COMPILE_LANGUAGE:C>:-std=c99>
)

if(CYGWIN OR WIN32)
  target_link_libraries(goil PRIVATE Comdlg32)
endif()

string(JSON GOIL_LINK_COUNT LENGTH "${GOIL_JSON}" USER_LINK_OPTIONS)
if(GOIL_LINK_COUNT GREATER 0)
  math(EXPR GOIL_LINK_LAST "${GOIL_LINK_COUNT} - 1")
  foreach(index RANGE ${GOIL_LINK_LAST})
    string(JSON link_opt GET "${GOIL_JSON}" USER_LINK_OPTIONS ${index})
    target_link_options(goil PRIVATE "${link_opt}")
  endforeach()
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Release")
  add_custom_command(TARGET goil POST_BUILD
    COMMAND strip "$<TARGET_FILE:goil>"
    COMMENT "Stripping goil")
endif()

include(GNUInstallDirs)
install(TARGETS goil RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
