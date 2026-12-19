cmake_minimum_required(VERSION 3.28.0)
project(ccu_unit_tests LANGUAGES NONE)

find_package(Zephyr REQUIRED COMPONENTS unittest HINTS $ENV{ZEPHYR_BASE})

set(PERIPHERALS "${CMAKE_CURRENT_SOURCE_DIR}/../../lib-peripherals")

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

target_sources(testbinary PRIVATE ${TEST_SOURCES} "${PERIPHERALS}/src/cobs.c")
target_include_directories(testbinary PRIVATE
    "${PERIPHERALS}/include"
    "${PERIPHERALS}/include/hydrogreen/peripherals"
)
