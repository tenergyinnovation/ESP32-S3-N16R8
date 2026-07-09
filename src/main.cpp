/***********************************************************************
 * Project      : ESP32-S3 Dual USB Serial Output (Simultaneous)
 * Description  : Single firmware outputs to both USB-UART & USB-OTG ports
 *                Simultaneous monitoring on two serial interfaces
 *
 * Hardware     : ESP32-S3-N16R8 (Waveshare POE variant)
 *                - Dual-core Xtensa LX7 @ 240MHz
 *                - 16MB Flash OPI PSRAM + 8MB PSRAM
 *
 * Author       : Uten Boonliam (Tenergy Innovation Co., Ltd.)
 * Date         : 09/07/2026
 * Revision     : 1.1.0
 *
 ════════════════════════════════════════════════════════════════════════
 * HARDWARE MAPPING (USB Port Configuration)
 ════════════════════════════════════════════════════════════════════════
 *
 *  Port 1 - USB-UART (PRIMARY for upload):
 *    • Device: /dev/cu.usbmodem1201
 *    • Hardware: CH343P UART-to-USB Converter
 *    • GPIO: GPIO43 (TX) / GPIO44 (RX)
 *    • Code: Serial object
 *    • Speed: 115200 baud (UART)
 *    • Auto-Boot: ✅ Yes (DTR/RTS controlled by IDE)
 *    • Use: Firmware upload + primary debug output
 *
 *  Port 2 - USB-OTG (SECONDARY for monitoring):
 *    • Device: /dev/cu.usbmodemXXXXXXXX (check after flash)
 *    • Hardware: Native ESP32-S3 USB Controller
 *    • GPIO: GPIO19 (D-) / GPIO20 (D+)
 *    • Code: USBSerial object
 *    • Speed: USB 2.0 Full Speed (12 Mbps)
 *    • Auto-Boot: ❌ No (manual BOOT+RST button press needed)
 *    • Use: Secondary debug output, future USB device emulation
 *
 ════════════════════════════════════════════════════════════════════════
 * BUILD CONFIGURATION (Arduino-ESP32 Core Auto-Init)
 ════════════════════════════════════════════════════════════════════════
 *
 *  Required flags (defined in platformio.ini):
 *    -DARDUINO_USB_MODE=1       : Enable both USB interfaces
 *    -DARDUINO_USB_CDC_ON_BOOT=0 : Create Serial + USBSerial objects
 *
 *  Effect:
 *    • Arduino framework auto-initializes Serial + USBSerial
 *    • NO manual .begin() calls required for basic functionality
 *    • Both ready immediately without explicit initialization
 *    • Single firmware works on both ports simultaneously
 *    • No environment switching or conditional compilation needed
 *
 ════════════════════════════════════════════════════════════════════════
 * WORKFLOW (One-Time Setup)
 ════════════════════════════════════════════════════════════════════════
 *
 *  Step 1 - Compile & Upload:
 *    $ platformio run --target upload
 *    → Auto-uploads via USB-UART (/dev/cu.usbmodem1201)
 *    → No manual BOOT/RST button press needed
 *    → Takes ~5-10 seconds
 *
 *  Step 2a - Monitor USB-UART (Terminal 1):
 *    $ pio device monitor --port /dev/cu.usbmodem1201 --baud 115200
 *    → Shows output from Serial.println() calls
 *
 *  Step 2b - Monitor USB-OTG (Terminal 2 - separate shell):
 *    $ pio device list                      (Find USB-OTG device path)
 *    $ pio device monitor --port /dev/cu.usbmodemXXXXXXXX --baud 115200
 *    → Shows output from USBSerial.println() calls
 *
 *  Result: Both terminals show identical output simultaneously ✓
 *
 ***********************************************************************/

#include <Arduino.h>

// ════════════════════════════════════════════════════════════════════
// Setup Function - Initialize Dual USB Serial
// ════════════════════════════════════════════════════════════════════
// Purpose: Initialize both USB ports and wait for enumeration
// Note: Both Serial & USBSerial auto-initialized by Arduino-ESP32 core
//       Explicit .begin() is optional but recommended for clarity
//
void setup()
{
  // Initialize primary serial (USB-UART via CH343P converter)
  Serial.begin(115200);

  // Initialize secondary serial (USB-OTG native USB interface)
  USBSerial.begin(115200);

  // Wait for USB ports to enumerate and stabilize
  // Prevents loss of early startup messages
  delay(1000);
  
  // Print startup messages to both ports
  Serial.println("[INFO] ESP32-S3 Dual USB Ready\n");
  USBSerial.println("[INFO] ESP32-S3 Dual USB Ready\n");
}

// ════════════════════════════════════════════════════════════════════
// Main Loop - Dual USB Port Throughput Test
// ════════════════════════════════════════════════════════════════════
// Purpose: Test & measure data transmission speed on both USB ports
// Method: Send 1000 lines to each port and measure elapsed time
//
void loop()
{
  // ────────────────────────────────────────────────────────────────────
  // TEST 1: USB-UART Port (CH343P UART Converter)
  // ────────────────────────────────────────────────────────────────────
  // Characteristics:
  //   • UART-based, limited by baud rate
  //   • More reliable, lower latency
  //   • Standard for embedded systems
  //
  Serial.println("\n[TEST] USB-UART: Sending 1000 lines...");
  long uartStart = millis();
  
  for (int i = 0; i < 1000; i++)
  {
    Serial.println("Line_" + String(i));
  }
  
  long uartEnd = millis();
  long uartTime = uartEnd - uartStart;
  Serial.println("[DONE] USB-UART: " + String(uartTime) + " ms");
  Serial.flush();  // Ensure transmission complete


  // ────────────────────────────────────────────────────────────────────
  // TEST 2: USB-OTG Port (Native USB-Serial/JTAG)
  // ────────────────────────────────────────────────────────────────────
  // Characteristics:
  //   • Pure USB 2.0 protocol
  //   • Higher theoretical speed (12 Mbps)
  //   • Better for bulk data transfer
  //
  USBSerial.println("\n[TEST] USB-OTG: Sending 1000 lines...");
  long otgStart = millis();
  
  for (int i = 0; i < 1000; i++)
  {
    USBSerial.println("Line_" + String(i));
  }
  
  long otgEnd = millis();
  long otgTime = otgEnd - otgStart;
  USBSerial.println("[DONE] USB-OTG: " + String(otgTime) + " ms");
  USBSerial.flush();  // Ensure transmission complete


  // ────────────────────────────────────────────────────────────────────
  // Separator & Delay
  // ────────────────────────────────────────────────────────────────────
  Serial.println("════════════════════════════════════════════════════");
  USBSerial.println("════════════════════════════════════════════════════");
  
  // Wait before next cycle
  delay(2000);
}
