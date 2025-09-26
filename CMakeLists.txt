cmake_minimum_required(VERSION 3.13)

# SDK Must be  pulled before project
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

# Pull in FreeRTOS
include($ENV{FREERTOS_PATH}/FreeRTOS/Source/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake)

# Pull in HX711
add_subdirectory($ENV{HX711_PATH} hx711_binary)

project(app C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(blink main.c)
target_include_directories(blink PRIVATE ${CMAKE_CURRENT_LIST_DIR} $ENV{HX711_PATH}/include)

# Pull in common dependencies
target_link_libraries(blink pico_stdlib FreeRTOS-Kernel FreeRTOS-Kernel-Heap4 hx711-pico-c pico_stdlib pico_stdio_usb)

pico_enable_stdio_usb(blink 1)
pico_enable_stdio_uart(blink 1)
pico_add_extra_outputs(blink)
