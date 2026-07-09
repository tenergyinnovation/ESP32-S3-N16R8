# Product Requirements Document (PRD)
## ESP32-S3-N16R8 CAM Development Board with OV2640 Camera

**Document Version:** 1.0  
**Last Updated:** 2026-07-09  
**Project:** Tenergy IoT Systems  
**Author:** Uten Boonliam (Tenergy Innovation Co., Ltd.)

---

## 📋 Table of Contents
1. [Executive Summary](#executive-summary)
2. [Hardware Specifications](#hardware-specifications)
3. [Hardware Mapping & Pinout](#hardware-mapping--pinout)
4. [USB Port Configuration](#usb-port-configuration)
5. [Development Environment](#development-environment)
6. [Software Features](#software-features)
7. [Use Cases](#use-cases)
8. [Limitations & Constraints](#limitations--constraints)
9. [References & Resources](#references--resources)

---

## Executive Summary

The **ESP32-S3-N16R8 CAM** is a high-performance, compact development board featuring the ESP32-S3 microcontroller with integrated OV2640 camera module. It is designed for IoT, AIoT, image processing, and edge AI applications where WiFi/Bluetooth connectivity and camera functionality are required.

### Key Highlights:
- ✅ **Dual-core processor** (Xtensa LX7 @ 240MHz)
- ✅ **Large memory** (16MB Flash + 8MB PSRAM)
- ✅ **Integrated camera** (OV2640 - 2MP resolution)
- ✅ **Dual USB Type-C ports** (USB-UART + USB-OTG for development flexibility)
- ✅ **Wireless connectivity** (WiFi 2.4GHz + Bluetooth 5.0 LE)
- ✅ **AI acceleration** support for ML inference on edge

---

## Hardware Specifications

### Processor
| Parameter | Value |
|---|---|
| **Chip** | ESP32-S3 (N16R8 variant) |
| **CPU Cores** | 2 (Dual-core Xtensa LX7) |
| **CPU Frequency** | 240 MHz (configurable down to 160MHz) |
| **Architecture** | 32-bit RISC |
| **Instruction Set** | Xtensa ISA |

### Memory
| Parameter | Value |
|---|---|
| **Flash Storage** | 16 MB (OPI PSRAM mode) |
| **SRAM** | 320 KB (internal) |
| **PSRAM** | 8 MB (external) |
| **Total RAM Available** | ~328 KB SRAM + 8 MB PSRAM |

### Connectivity
| Interface | Specification |
|---|---|
| **WiFi** | 802.11b/g/n @ 2.4 GHz |
| **Bluetooth** | 5.0 LE (BLE) |
| **USB** | 2x USB Type-C ports (USB 2.0 High Speed) |
| **UART** | 3x UART interfaces (UART0, UART1, UART2) |
| **I²C** | 2x I²C buses |
| **SPI** | Multiple SPI peripherals |
| **I²S** | 2x I²S (for audio) |
| **CAN** | 1x CAN 2.0B |

### Camera
| Parameter | Value |
|---|---|
| **Model** | OV2640 |
| **Resolution** | 2 MP (1600x1200) |
| **Interface** | DVP (Digital Video Port) |
| **GPIO Pins** | D0-D7 (8-bit), HSYNC, VSYNC, PCLK, XCLK |

### GPIO & Pinout
| Category | Details |
|---|---|
| **Total GPIO Pins** | 45 available |
| **Strapping Pins** | GPIO0, GPIO3, GPIO19, GPIO20, GPIO45 (safe after boot) |
| **Reserved Pins** | GPIO5-10 (Flash SPI - do not use) |
| **Safe GPIO** | GPIO1-4, GPIO8-9, GPIO21, GPIO33-39, GPIO46-48 |
| **ADC Channels** | 12 channels (GPIO1-4 for external, others for internal) |
| **PWM/LEDC** | 4 timers x 8 channels |

### Physical Dimensions
| Specification | Value |
|---|---|
| **Board Size** | 50.7 mm × 28.5 mm |
| **Weight** | 11.1 grams (board 8.7g + pins 2g + camera 0.4g) |
| **Form Factor** | Compact, breadboard-friendly |
| **Mounting** | Pin headers (2.54mm pitch) |

### Power Specifications
| Parameter | Value |
|---|---|
| **Input Voltage** | 5V (via USB) |
| **Operating Voltage** | 3.3V (core logic) |
| **Max Current** | ~500mA (typical, USB-powered) |
| **Deep Sleep Current** | ~10µA |

---

## Hardware Mapping & Pinout

### Primary UART (Serial - USB-UART via CH343P)
```
GPIO43 (TX) ──→ CH343P Converter ──→ /dev/cu.usbmodem1201
GPIO44 (RX) ──→ CH343P Converter ──→ /dev/cu.usbmodem1201
```
- **Baud Rate:** 115200 (default, configurable up to 921600)
- **Purpose:** Main firmware upload, Serial Monitor, debugging

### Secondary UART (External UART1)
```
GPIO17 (TX) ──→ External Device
GPIO18 (RX) ──→ External Device
```
- **Use:** Redundant output, external device communication

### USB-OTG (Native USB - GPIO19/20)
```
GPIO19 (D-)  ──→ USB 2.0 Host/Device
GPIO20 (D+)  ──→ USB 2.0 Host/Device
```
- **Port:** /dev/cu.usbmodemXXXXXXXX (dynamic)
- **Mode:** CDC (Serial), HID, MSC, MIDI (configurable)
- **Speed:** USB 2.0 Full Speed (12 Mbps theoretical)

### Camera Interface (OV2640)
```
GPIO5-12     → Camera Data Pins (D0-D7)
GPIO40       → Camera HSYNC
GPIO41       → Camera VSYNC
GPIO42       → Camera PCLK (Pixel Clock)
GPIO46       → Camera XCLK (Reference Clock)
```

### I²C Buses
```
I²C0: GPIO1 (SDA) / GPIO2 (SCL)   - Camera sensor control
I²C1: GPIO40 (SDA) / GPIO41 (SCL) - General purpose
```

### SPI (SD Card Interface)
```
GPIO36 (MOSI) / GPIO37 (MISO) / GPIO35 (CLK) / GPIO34 (CS)
```

---

## USB Port Configuration

### Port 1: USB-UART (CH343P Converter) - PRIMARY ✅

**Purpose:**
- Firmware upload (automatic boot mode)
- Serial Monitor for debugging
- Power supply

**Characteristics:**
- Hardware: CH343P UART-to-USB Converter
- Device Path: `/dev/cu.usbmodem1201` (fixed)
- Speed: Limited by UART baud rate (max 921600)
- Auto-Reset: ✅ Yes (DTR/RTS controlled by IDE)
- Driver: Built-in on macOS (no installation needed)

**Code Object:** `Serial` (HardwareSerial UART0)

**Advantages:**
- Most reliable for embedded systems
- Automatic bootloader entry (no button press needed)
- Standard UART protocol (no special setup)
- Lower power consumption compared to native USB

**Disadvantages:**
- Limited by UART baud rate (~115200 typical)
- Cannot emulate other USB device types
- Requires external converter chip

---

### Port 2: USB-OTG (Native USB Controller) - SECONDARY

**Purpose:**
- Secondary Serial Monitor output
- Future: USB device emulation (HID, MSC, MIDI, etc.)
- High-speed data transfer

**Characteristics:**
- Hardware: Native ESP32-S3 USB-Serial/JTAG Controller
- Device Path: `/dev/cu.usbmodemXXXXXXXX` (dynamic, use `pio device list`)
- Speed: USB 2.0 Full Speed (12 Mbps)
- Auto-Reset: ❌ No (manual BOOT+RST required for upload)
- Driver: Built-in (CDC Serial)

**Code Object:** `USBSerial` (USB-CDC)

**Advantages:**
- True USB 2.0 speed (much faster than UART)
- Can emulate multiple USB device types
- No external converter chip (lower cost/power)
- Better for bulk data transfer

**Disadvantages:**
- Requires manual bootloader entry (BOOT + RST buttons)
- Cannot auto-reset from IDE (only manual mode)
- Requires build flag configuration
- Not suitable for production automated flashing

---

## Development Environment

### PlatformIO Configuration

**Default Environment:** `esp32s3poe` (USB-UART)

**Build Flags:**
```ini
build_flags =
    -DBOARD_HAS_PSRAM
    -DARDUINO_USB_MODE=1
    -DARDUINO_USB_CDC_ON_BOOT=0
```

**Explanation:**
- `-DBOARD_HAS_PSRAM`: Enable PSRAM support
- `-DARDUINO_USB_MODE=1`: Enable both USB interfaces
- `-DARDUINO_USB_CDC_ON_BOOT=0`: Keep Serial on UART0, enable USBSerial separately

### Upload & Monitor

**Upload (USB-UART only):**
```bash
platformio run --target upload
# Automatically uses /dev/cu.usbmodem1201
```

**Monitor USB-UART (Terminal 1):**
```bash
platformio device monitor --port /dev/cu.usbmodem1201 --baud 115200
```

**Monitor USB-OTG (Terminal 2):**
```bash
platformio device list  # Find USB-OTG device path
platformio device monitor --port /dev/cu.usbmodemXXXXXXXX --baud 115200
```

---

## Software Features

### Dual USB Serial Output

The current firmware (`main.cpp`) implements simultaneous output to both USB ports:

```cpp
// Upload & build: USB-UART only (automatic)
Serial.println("Data to USB-UART");      // /dev/cu.usbmodem1201
USBSerial.println("Data to USB-OTG");    // /dev/cu.usbmodemXXXXXXXX
```

**Benefits:**
- Single firmware on both ports
- Simultaneous monitoring
- Performance comparison (UART vs Native USB)
- Redundant output (one port acts as backup)

### Performance Testing

The firmware includes throughput tests comparing:
1. USB-UART transmission speed (KB/s)
2. USB-OTG transmission speed (KB/s)
3. Execution time measurements

### System Information

At startup, the board prints:
- System information (CPU frequency, Flash size, PSRAM size)
- Build configuration
- USB port status
- Uptime tracking

---

## Use Cases

### ✅ Ideal For:

1. **Smart Surveillance Systems**
   - Real-time video capture
   - WiFi/Ethernet streaming

2. **AIoT (AI on Edge)**
   - Object detection
   - Face recognition
   - Image classification

3. **IoT Data Collection**
   - Environmental monitoring
   - Industrial automation
   - Remote sensing

4. **Development & Research**
   - Machine Learning prototype
   - Computer Vision testing
   - WiFi/Bluetooth experimentation

5. **Smart Home Integration**
   - Motion detection
   - Intruder alerts
   - Home automation

### ❌ Not Suitable For:

- Real-time operating systems (RTOS) demanding <1ms latency
- Applications requiring >100 GPIO pins
- Power-critical battery applications (>5 mA idle current expected)
- Industrial-grade reliability requirements

---

## Limitations & Constraints

| Limitation | Impact | Mitigation |
|---|---|---|
| **USB-OTG manual boot** | Requires manual BOOT+RST for upload | Use USB-UART for development |
| **Limited GPIO** | 45 total, some reserved | Plan GPIO allocation early |
| **PSRAM latency** | Slightly slower than SRAM | Cache-critical code in SRAM |
| **WiFi range** | 2.4 GHz only, ~50m typical | Use external antenna if needed |
| **Camera FPS** | Max ~30fps @ 1600x1200 | Reduce resolution for higher frame rates |
| **Thermal design** | No heatsink, passive cooling | Monitor temperature under high load |

---

## References & Resources

### Official Documentation
- [ESP32-S3 Technical Reference Manual](https://www.espressif.com/sites/default/files/documentation/esp32-s3_technical_reference_manual_en.pdf)
- [ESP32-S3-DevKitC-1 Datasheet](https://www.espressif.com/en/products/devkits/esp32-s3-devkitc-1/overview)

### Development Tools
- [PlatformIO ESP32 Platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)
- [Arduino-ESP32 GitHub](https://github.com/espressif/arduino-esp32)

### Related Projects
- Dual USB Serial implementation (this project)
- ESP32-S3 GPIO Pinout Reference
- ESP32-S3 Development Guide

### Datasheets
- OV2640 Camera Module Datasheet
- CH343P UART Converter Datasheet
- ESP32-S3 Datasheet

---

## Hardware Pin Summary

| Pin | Function | Type | Notes |
|---|---|---|---|
| GPIO0 | Strapping (BOOT) | Input | Hold LOW to enter bootloader |
| GPIO1-4 | Safe GPIO / ADC | I/O | Recommended for custom use |
| GPIO5-10 | Reserved | ❌ | Flash SPI - do not use |
| GPIO17-18 | UART1 (External) | UART | Optional redundant output |
| GPIO19-20 | USB-OTG | USB | Native USB interface |
| GPIO40-41 | I²C1 (General) | I²C | Flexible interface |
| GPIO43-44 | UART0 (USB-UART) | UART | CH343P converter |
| GPIO46 | Camera XCLK | Output | Reference clock |

---

## Document History

| Version | Date | Author | Changes |
|---|---|---|---|
| 1.0 | 2026-07-09 | Uten Boonliam | Initial document creation |

---

**Last Updated:** July 9, 2026  
**Status:** ✅ Active  
**License:** Internal Use - Tenergy Innovation Co., Ltd.
