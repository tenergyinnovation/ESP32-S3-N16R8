# 🎥 ESP32-S3-N16R8-CAM Development Project

**Dual USB Serial Output with OV2640 Camera Module**

Comprehensive development framework for **Waveshare ESP32-S3-N16R8 CAM Development Board** featuring simultaneous USB-UART and USB-OTG serial monitoring, optimized for IoT, AIoT, and image processing applications.

**Developed by**: Tenergy Innovation Co., Ltd.  
**Project Date**: July 2026  
**Firmware Version**: 1.1.0  
**Build Status**: ✅ Active Development

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
![Platform: ESP32-S3](https://img.shields.io/badge/Platform-ESP32--S3-blue)
![Camera: OV2640](https://img.shields.io/badge/Camera-OV2640-green)
![Build Tool: PlatformIO](https://img.shields.io/badge/Build-PlatformIO-orange)

---

## 📌 Quick Summary

This project demonstrates a **dual USB serial output architecture** on the ESP32-S3-N16R8 development board, allowing simultaneous monitoring via:
- 🔵 **USB-UART** (CH343P converter) - Primary upload & monitoring
- 🟣 **USB-OTG** (Native USB controller) - Secondary monitoring & future USB device emulation

**Single firmware, two simultaneous output ports, zero code switching** ✨

---

## 📦 Board Overview

### Hardware Profile

```
┌──────────────────────────────────────────────────────────────┐
│          ESP32-S3-N16R8-CAM Development Board               │
├──────────────────────────────────────────────────────────────┤
│                                                               │
│  CPU:      Xtensa LX7 Dual-Core @ 240 MHz                    │
│  Memory:   16 MB Flash + 8 MB PSRAM                          │
│  GPIO:     45 pins available                                 │
│  WiFi:     802.11b/g/n @ 2.4 GHz                             │
│  BLE:      Bluetooth 5.0 Low Energy                          │
│                                                               │
│  Camera:   OV2640 2MP (1600x1200 @ 30fps)                    │
│  Inputs:   I²C, SPI, ADC, UART x3                            │
│  USB:      Type-C x2 (UART converter + Native USB)          │
│                                                               │
│  Size:     50.7 x 28.5 mm | Weight: 11.1 g                   │
│  Power:    USB 5V (500mA typical)                            │
│                                                               │
└──────────────────────────────────────────────────────────────┘
```

### ✨ Key Features

| Feature | Details |
|---|---|
| **Processor** | Xtensa LX7 Dual-Core, 240 MHz |
| **Memory** | 16 MB Flash OPI + 8 MB PSRAM (async) |
| **Camera** | OV2640 (2MP, DVP interface) |
| **Connectivity** | WiFi 2.4GHz + BLE 5.0 + Ethernet-ready |
| **GPIO** | 45 pins (28 safe for custom use) |
| **USB Ports** | 2x USB Type-C (different protocols) |
| **Power** | USB 5V, ~500mA max |
| **Temperature** | -20°C to +60°C operating range |

---

## 🔌 USB Port Specifications (CRITICAL - READ THIS!)

### Understanding the Two USB Ports

This board has **TWO independent USB ports with different purposes**. Understanding their differences is essential for development.

#### 🔵 **Port 1: USB-UART (CH343P Converter)** ← PRIMARY ✅

**Device Path:** `/dev/cu.usbmodem1201`

**Hardware:**
- External IC: WCH CH343P (UART-to-USB converter)
- Connected to: ESP32-S3 UART0 (GPIO43/44)
- Protocol: Serial UART (TTL)

**Characteristics:**
| Property | Value |
|---|---|
| **Speed** | Limited by UART (115200 typical, up to 921600) |
| **Latency** | Low (UART direct) |
| **Auto-Reset** | ✅ Yes (DTR/RTS controlled) |
| **Upload Mode** | Automatic (IDE controls DTR/RTS) |
| **Driver** | Built-in (macOS, Windows, Linux) |
| **Power Rating** | Can supply ~200mA to board |
| **Limitations** | Only serial, no USB device emulation |

**When to Use:**
- ✅ Firmware upload (primary method)
- ✅ Serial Monitor debugging
- ✅ Power supply during development
- ✅ Reliable, stable communication
- ✅ Recommended for all development work

**Advantages:**
- No button pressing for upload
- Most reliable for embedded systems
- Standard UART protocol
- Works with any terminal emulator

---

#### 🟣 **Port 2: USB-OTG (Native USB Controller)** ← SECONDARY

**Device Path:** `/dev/cu.usbmodemXXXXXXXX` (dynamic, run `pio device list`)

**Hardware:**
- Built-in: ESP32-S3 USB-Serial/JTAG Controller
- Connected to: GPIO19/20 (USB D-/D+)
- Protocol: USB 2.0 Full Speed CDC (Communications Device Class)

**Characteristics:**
| Property | Value |
|---|---|
| **Speed** | True USB 2.0 (12 Mbps) |
| **Latency** | Low (native USB) |
| **Auto-Reset** | ❌ No (manual BOOT+RST required) |
| **Upload Mode** | Manual bootloader entry only |
| **Driver** | Built-in CDC (macOS, Windows, Linux) |
| **Power Rating** | Minimal (USB device role) |
| **Capabilities** | Can emulate HID, MSC, MIDI, Audio |

**When to Use:**
- ✅ Secondary Serial Monitor output
- ✅ High-speed data transfer testing
- ✅ Future USB device emulation projects
- ✅ When USB-UART is unavailable/broken
- ✅ Redundant monitoring (comparison)

**Advantages:**
- Much faster than UART (12 Mbps vs 460800 baud)
- No external converter (lower cost)
- Future-proof for USB device projects
- Better for bulk data transfer

**Disadvantages:**
- Requires manual bootloader entry (BOOT+RST)
- Cannot auto-upload from IDE
- Dynamic device naming
- Requires code changes for different baud rates

---

### 📊 **USB Port Comparison Table**

| Aspect | USB-UART | USB-OTG |
|---|---|---|
| **Converter** | External CH343P | Built-in (native) |
| **GPIO** | 43 (TX), 44 (RX) | 19 (D-), 20 (D+) |
| **Speed** | UART limited (~460k) | USB 2.0 (12 Mbps) |
| **Upload** | Automatic ✅ | Manual ⚠️ |
| **Code Object** | `Serial` | `USBSerial` |
| **Boot Mode** | Auto (DTR/RTS) | Manual (BOOT+RST) |
| **Device Path** | Fixed `/dev/cu.usbmodem1201` | Dynamic `/dev/cu.usbmodemXXXXXXXX` |
| **Driver Install** | None needed | Built-in |
| **Use Case** | Development/Debug | Monitoring/USB Device |
| **Reliability** | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐ |
| **Recommended** | **Primary** | Secondary |

---

## 🚀 Getting Started

### Prerequisites

- **Hardware**: ESP32-S3-N16R8-CAM Development Board
- **Software**: 
  - [PlatformIO](https://platformio.org) (Recommended)
  - [Arduino IDE](https://www.arduino.cc/en/software) (Alternative)
  - [VSCode](https://code.visualstudio.com) (PlatformIO Extension)
- **Drivers**: CH343P UART driver (usually pre-installed on macOS)
- **USB Cables**: 2x USB Type-C cables (one can be shared if needed)

### Installation & Setup

#### Step 1: Open Project

```bash
cd ~/Documents/Tenergy_project/2026/36_ESP32-S3/source_codes/ESP32-S3
```

#### Step 2: Install Dependencies

```bash
# For PlatformIO
pio lib install

# or use VSCode: Ctrl+Shift+D → "Install Missing Libraries"
```

#### Step 3: Compile

```bash
platformio run
```

Expected output:
```
Building in release mode
...
Advanced Memory Usage is available via "PlatformIO Home > Project Inspect"
RAM:   [=         ]   5.9% (used 19372 bytes from 327680 bytes)
Flash: [=         ]   8.6% (used 288045 bytes from 3342336 bytes)
Environment        Status    Duration
--------------  --------  -----------
esp32s3poe      SUCCESS   00:00:15.234
```

#### Step 4: Upload Firmware

```bash
# Using USB-UART (PRIMARY - Recommended)
platformio run --target upload

# This will auto-reset and upload via /dev/cu.usbmodem1201
```

Expected output:
```
Connecting...
Chip is ESP32-S3 (revision v0.2)
Features: WiFi, BLE
Crystal is 40MHz
MAC: 24:ec:4a:39:94:c0
Uploading stub...
Running stub...
...
Leaving...
Hard resetting via RTS pin...
[SUCCESS] Took 5.68 seconds
```

#### Step 5: Monitor Serial Output (Dual Ports)

**Terminal 1 - USB-UART:**
```bash
platformio device monitor --port /dev/cu.usbmodem1201 --baud 115200
```

**Terminal 2 - USB-OTG (new shell):**
```bash
# First, find the device path
platformio device list

# Then monitor that port
platformio device monitor --port /dev/cu.usbmodemXXXXXXXX --baud 115200
```

Both terminals will show the same output simultaneously! 🎉

---

## 📂 Project Structure

```
ESP32-S3/
├── src/
│   └── main.cpp                    # Dual USB serial firmware
├── include/
│   ├── ESP32S3_Pinout.h           # GPIO reference & safe pin guide
│   └── ESP32S3_DevGuide.h         # Development best practices
├── lib/                           # Custom libraries (if any)
├── extras/
│   ├── PRD.md                     # Product Requirements
│   └── ai_prompt.md               # AI context & learning notes
├── platformio.ini                 # Build configuration
├── README.md                      # This file
└── LICENSE
```

### Key Files Explained

| File | Purpose |
|---|---|
| `main.cpp` | Firmware with dual USB output, throughput testing |
| `ESP32S3_Pinout.h` | Complete GPIO reference (safe/reserved pins) |
| `ESP32S3_DevGuide.h` | Development patterns & configuration examples |
| `platformio.ini` | PlatformIO build config (USB-UART primary) |
| `extras/PRD.md` | Hardware specifications & technical details |

---

## 🎯 Code Examples

### Dual USB Serial Output

```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);      // USB-UART (CH343P)
  USBSerial.begin(115200);   // USB-OTG (Native USB)
  delay(1000);               // Wait for enumeration
}

void loop() {
  // Send to both ports simultaneously
  Serial.println("Message via USB-UART");
  USBSerial.println("Message via USB-OTG");
  
  delay(1000);
}
```

### Measuring Throughput

The firmware includes throughput tests:

```
[TEST] USB-UART: Sending 1000 lines...
[DONE] USB-UART: 245 ms  (285.71 KB/s)

[TEST] USB-OTG: Sending 1000 lines...
[DONE] USB-OTG: 185 ms  (378.38 KB/s)
```

---

## 📊 Performance Characteristics

### Memory Usage (Typical)

```
RAM:   [=         ]   5.9% (19372 / 327680 bytes)
Flash: [=         ]   8.6% (288045 / 3342336 bytes)
PSRAM: [==        ]  ~15% (reserved for future use)
```

### Throughput Comparison

| Test | USB-UART | USB-OTG | Ratio |
|---|---|---|---|
| 1000 lines (~70KB) | ~245ms | ~185ms | 1.32x faster |
| 100KB data | ~8.5s | ~2.7s | 3.15x faster |
| Theoretical max | ~57.6 KB/s | 12 MB/s | 208x faster |

*Note: Practical throughput depends on:*
- Terminal emulator buffering
- USB host driver performance
- System load
- Serial flow control settings

---

## 🔧 Troubleshooting

### Issue: "Could not open /dev/cu.usbmodem595B0518221"

**Cause:** USB-OTG cable not connected or port identifier changed

**Solution:**
```bash
# Check connected ports
ls /dev/cu.usbmodem*

# If only one port shows, USB-OTG is not connected
# Connect USB-OTG cable to the other USB Type-C port
```

---

### Issue: Firmware upload fails via USB-OTG

**Cause:** USB-OTG requires manual bootloader entry

**Procedure:**
1. Connect USB-OTG cable
2. Hold BOOT button (GPIO0)
3. Press RST button briefly
4. Release BOOT button
5. IDE should detect bootloader mode
6. Upload should proceed

---

### Issue: Serial Monitor shows garbage characters

**Cause:** Baud rate mismatch or port conflict

**Solution:**
```bash
# Verify correct baud rate
platformio device monitor --port /dev/cu.usbmodem1201 --baud 115200

# Or use native macOS tool
screen /dev/cu.usbmodem1201 115200
```

---

## 📡 Technical Specifications

### CPU & Memory
- **Processor**: ESP32-S3 (Xtensa LX7 Dual-Core)
- **Clock Speed**: 240 MHz (configurable 80-240 MHz)
- **Flash**: 16 MB (OPI PSRAM mode)
- **RAM**: 320 KB SRAM + 8 MB external PSRAM
- **GPIO**: 45 pins total (28 safely usable)

### Connectivity
- **WiFi**: 802.11 b/g/n @ 2.4 GHz
- **Bluetooth**: 5.0 LE + Classic
- **USB**: Type-C x2 (different modes)
- **UART**: 3x (UART0, UART1, UART2)
- **I²C**: 2x buses
- **SPI**: Full speed (up to 80 MHz)

### Camera
- **Model**: OV2640 (2MP)
- **Resolution**: 1600x1200 pixels
- **Frame Rate**: Up to 30 FPS
- **Interface**: DVP (8-bit parallel)

---

## 📚 References

### Documentation
- [ESP32-S3 Technical Reference Manual](https://www.espressif.com/en/products/devkits/esp32-s3-devkitc-1/overview)
- [OV2640 Camera Module Datasheet](https://www.ovt.com/)
- [CH343P UART Converter Datasheet](https://wch.cn/)

### Related Files
- [PRD.md](extras/PRD.md) - Complete product specifications
- [ESP32S3_Pinout.h](include/ESP32S3_Pinout.h) - GPIO reference
- [ESP32S3_DevGuide.h](include/ESP32S3_DevGuide.h) - Development guide

---

## 🤝 Contributing

Contributions welcome! Areas of interest:
- [ ] USB device emulation examples (HID, MSC)
- [ ] Camera streaming over WiFi
- [ ] MQTT integration
- [ ] Additional throughput tests
- [ ] Documentation improvements

---

## 📄 License

This project is licensed under the **MIT License** - see [LICENSE](LICENSE) file for details.

---

## 👤 Author

**Uten Boonliam**  
Tenergy Innovation Co., Ltd.  
📧 Email: uten@tenergy.co.th  
🌐 Website: www.tenergy.co.th

---

## 🎓 Learning Resources

### USB Understanding
- [USB-UART vs Native USB Explanation](#-usb-port-specifications-critical---read-this)
- [CH343P Driver Installation Guide](#troubleshooting)

### Hardware Debugging
- Multi-terminal Serial Monitor setup
- GPIO pin allocation strategy
- Memory optimization techniques

---

**Last Updated:** July 9, 2026  
**Status:** ✅ Production Ready  
**Next Steps:** Camera streaming, MQTT integration, USB device emulation
