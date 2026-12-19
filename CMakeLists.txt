cmake_minimum_required(VERSION 3.13.1)

if(NOT DEFINED BOARD)
    set(BOARD can_converter CACHE STRING "Zephyr target board")
    message(STATUS "BOARD not defined externally, using default: ${BOARD}")
endif()

if(NOT DEFINED BOARD_ROOT)
    set(BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/ CACHE PATH "Root directory for custom boards")
    message(STATUS "BOARD_ROOT not defined externally, using default: ${BOARD_ROOT}")
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(app LANGUAGES C)

include("${ZEPHYR_BASE}/modules/nanopb/nanopb.cmake")
zephyr_nanopb_sources(app proto/master.proto)

target_include_directories(app PRIVATE
        src
)

if(CONFIG_BOOTLOADER_MCUBOOT)
    add_custom_target(patch_elf_mcuboot_header ALL
        COMMAND "${PYTHON_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/patch_elf_mcuboot_header.py"
            "${CMAKE_BINARY_DIR}/zephyr/zephyr.elf"
            "${CMAKE_BINARY_DIR}/zephyr/zephyr.signed.bin"
            "${CONFIG_ROM_START_OFFSET}"
        COMMENT "Patching MCUboot image header into zephyr.elf for GDB"
        VERBATIM
    )
    add_dependencies(patch_elf_mcuboot_header zephyr_final)
endif()

target_sources(app PRIVATE
        src/main.c
        src/can_converter.c
        src/can_converter_can.c
        src/can_converter_frames.c
        src/can_converter_rs485.c
        src/can_converter_dfu.c
)
