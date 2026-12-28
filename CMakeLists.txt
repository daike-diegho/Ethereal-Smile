cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(EtherealSmile C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(EtherealSmile
    src/main.c
    src/led.c
    src/sensor.c
    src/audio.c
    src/utils.c

    vl53l0x/api/vl53l0x_api.c
    vl53l0x/api/vl53l0x_api_calibration.c
    vl53l0x/api/vl53l0x_api_core.c
    vl53l0x/api/vl53l0x_api_ranging.c
    vl53l0x/api/vl53l0x_api_strings.c

    vl53l0x/platform/vl53l0x_platform.c

    # NÃO adicionar:
    # vl53l0x/platform/vl53l0x_i2c_platform.c
    #
    # Causa multiple definitions com a implementação
    # atualmente presente em vl53l0x_platform.c.
)

target_include_directories(EtherealSmile PRIVATE
    src
    vl53l0x/api
    vl53l0x/platform
)

target_link_libraries(EtherealSmile
    pico_stdlib
    hardware_pwm
    hardware_gpio
    hardware_i2c
)

pico_enable_stdio_usb(EtherealSmile 1)
pico_enable_stdio_uart(EtherealSmile 0)

pico_add_extra_outputs(EtherealSmile)
