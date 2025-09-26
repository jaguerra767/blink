# FreeRTOS Raspberry Pi Pico Blink with HX711 Scale

A FreeRTOS-based application for the Raspberry Pi Pico that demonstrates LED blinking and HX711 load cell reading using two concurrent tasks.

## Features

- **Dual Task Architecture**: Utilizes FreeRTOS for concurrent task execution
- **LED Blinking**: Blinks the onboard LED every 500ms
- **HX711 Load Cell Interface**: Reads weight data from HX711 ADC
- **USB Serial Communication**: Outputs scale readings via USB CDC

## Hardware Requirements

- Raspberry Pi Pico (RP2040)
- HX711 Load Cell Amplifier
- Load Cell/Weight Sensor
- USB cable for programming and serial communication

## Pin Configuration

- **LED**: Uses `PICO_DEFAULT_LED_PIN` (GPIO 25)
- **HX711 Clock Pin**: GPIO 14
- **HX711 Data Pin**: GPIO 15

## Dependencies & Environment Setup

### Required Environment Variables

Set these environment variables before building:

```bash
# Raspberry Pi Pico SDK
export PICO_SDK_PATH=/path/to/pico-sdk

# FreeRTOS Kernel
export FREERTOS_PATH=/path/to/FreeRTOS

# HX711 Pico C Library
export HX711_PATH=/path/to/hx711-pico-c
```

### Third-Party Libraries

1. **Raspberry Pi Pico SDK**
   - Repository: https://github.com/raspberrypi/pico-sdk
   - Provides hardware abstraction layer for RP2040
   - Required libraries: `pico_stdlib`, `pico_stdio_usb`

2. **FreeRTOS Kernel**
   - Repository: https://github.com/FreeRTOS/FreeRTOS-Kernel
   - Real-time operating system for microcontrollers
   - RP2040 port with SMP support (dual-core)
   - Required components: `FreeRTOS-Kernel`, `FreeRTOS-Kernel-Heap4`

3. **HX711 Pico C Library**
   - Repository: https://github.com/endail/hx711-pico-c
   - C library for interfacing with HX711 load cell amplifier
   - Required library: `hx711-pico-c`

## Build Instructions

1. **Clone Dependencies**:
   ```bash
   # Clone Pico SDK
   git clone https://github.com/raspberrypi/pico-sdk.git
   cd pico-sdk
   git submodule update --init
   cd ..

   # Clone FreeRTOS
   git clone https://github.com/FreeRTOS/FreeRTOS.git

   # Clone HX711 library
   git clone https://github.com/endail/hx711-pico-c.git
   ```

2. **Set Environment Variables**:
   ```bash
   export PICO_SDK_PATH=$(pwd)/pico-sdk
   export FREERTOS_PATH=$(pwd)/FreeRTOS
   export HX711_PATH=$(pwd)/hx711-pico-c
   ```

3. **Build Project**:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

4. **Flash to Pico**:
   - Hold BOOTSEL button while connecting Pico to USB
   - Copy `blink.uf2` to the mounted RPI-RP2 drive

## FreeRTOS Configuration

The project uses the following FreeRTOS configuration (`FreeRTOSConfig.h`):

- **Tick Rate**: 1000 Hz (1ms tick)
- **Max Priorities**: 32
- **Heap Size**: 128KB
- **SMP Support**: Dual-core enabled
- **Stack Overflow Detection**: Disabled (configurable)
- **Memory Management**: Heap 4 algorithm

## Task Details

### Blink Task
- **Priority**: 1
- **Stack Size**: 1024 bytes
- **Function**: Toggles onboard LED every 250ms

### Scale Task
- **Priority**: 2 (higher priority)
- **Stack Size**: 2048 bytes
- **Function**: Reads HX711 sensor and prints values via USB serial
- **Wait Condition**: Waits for USB connection before starting readings

## Serial Output

Connect to the Pico's USB CDC interface to view scale readings:

```bash
# On macOS/Linux
screen /dev/ttyACM0 115200

# On Windows
# Use PuTTY or similar terminal emulator
```

Output format:
```
no block value: 12345
no block value: 12367
no block value: 12401
```

## Troubleshooting

1. **Build Errors**: Ensure all environment variables are set correctly
2. **No Serial Output**: Check USB connection and verify USB CDC drivers
3. **HX711 Not Responding**: Verify wiring and pin connections (GPIO 14/15)
4. **Task Stack Overflow**: Increase stack sizes in `xTaskCreate()` calls

## License

This project uses components with various licenses:
- FreeRTOS: MIT License
- Raspberry Pi Pico SDK: BSD 3-Clause License
- HX711 Pico C Library: Check repository for specific license

## Additional Resources

- [Raspberry Pi Pico Documentation](https://www.raspberrypi.org/documentation/microcontrollers/)
- [FreeRTOS Documentation](https://www.freertos.org/Documentation/RTOS_book.html)
- [HX711 Datasheet](https://cdn.sparkfun.com/datasheets/Sensors/ForceFlex/hx711_english.pdf)# blink
