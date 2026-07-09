/*
 * ============================================================
 * ESP32-S3-N16R8 Complete Pinout Reference
 * Board: Waveshare ESP32-S3-POE-ETH-8DI-8DO (N16R8 Core)
 * ============================================================
 * 
 * Microcontroller: ESP32-S3 (Dual-core, 240 MHz)
 * Flash: 16 MB (OPI PSRAM)
 * PSRAM: 8 MB
 * 
 * Reference: Espressif ESP32-S3 Datasheet
 *            Waveshare ESP32-S3-N16R8 Schematics
 * ============================================================
 */

#ifndef ESP32S3_PINOUT_H
#define ESP32S3_PINOUT_H

// ============================================================
// USB Interface Mapping
// ============================================================
#define GPIO_USB_UART_RX    43    // UART0 RX (CH343P interface)
#define GPIO_USB_UART_TX    44    // UART0 TX (CH343P interface)

#define GPIO_USB_OTG_DM     19    // USB D- (Native USB)
#define GPIO_USB_OTG_DP     20    // USB D+ (Native USB)

// ============================================================
// UART Interfaces (Available for User)
// ============================================================
#define GPIO_UART1_TX       17    // UART1 TX (GPIO17)
#define GPIO_UART1_RX       18    // UART1 RX (GPIO18)

#define GPIO_UART2_TX       16    // UART2 TX (GPIO16) - Optional
#define GPIO_UART2_RX       15    // UART2 RX (GPIO15) - Optional

// ============================================================
// SPI Interfaces
// ============================================================
// SPI0 (Main SPI for Flash) - RESERVED by system
#define GPIO_SPI0_CLK       6     // CLK (Reserved - Flash)
#define GPIO_SPI0_MOSI      7     // MOSI (Reserved - Flash)
#define GPIO_SPI0_MISO      5     // MISO (Reserved - Flash)
#define GPIO_SPI0_CS        10    // CS0 (Reserved - Flash)

// SPI1 (Available for user devices)
#define GPIO_SPI1_CLK       12    // SPI1 CLK
#define GPIO_SPI1_MOSI      11    // SPI1 MOSI
#define GPIO_SPI1_MISO      13    // SPI1 MISO
#define GPIO_SPI1_CS0       9     // SPI1 CS0

// ============================================================
// I2C Interfaces
// ============================================================
#define GPIO_I2C0_SCL       2     // I2C0 SCL (GPIO2)
#define GPIO_I2C0_SDA       1     // I2C0 SDA (GPIO1)

#define GPIO_I2C1_SCL       40    // I2C1 SCL (GPIO40)
#define GPIO_I2C1_SDA       41    // I2C1 SDA (GPIO41)

// ============================================================
// CAN Interface
// ============================================================
#define GPIO_CAN_TX         42    // CAN TX
#define GPIO_CAN_RX         2     // CAN RX (Shared with I2C0 SCL)

// ============================================================
// Onboard Peripherals
// ============================================================
#define GPIO_LED_RGB        38    // WS2812B NeoPixel (GPIO38)
#define GPIO_BUZZER         46    // PWM Buzzer (GPIO46, LEDC Channel 0)

// ============================================================
// Digital Input/Output (Onboard TCA9554 I2C Expander)
// ============================================================
// I2C Address: 0x20
// These are controlled through I2C, not direct GPIO
#define TCA9554_I2C_ADDR    0x20
#define DI_1                0     // Digital Input 1 (via TCA9554)
#define DI_2                1     // Digital Input 2
#define DI_3                2     // Digital Input 3
#define DI_4                3     // Digital Input 4
#define DI_5                4     // Digital Input 5
#define DI_6                5     // Digital Input 6
#define DI_7                6     // Digital Input 7
#define DI_8                7     // Digital Input 8

// DO are on separate GPIO or Relay outputs
#define GPIO_DO_1           38    // Digital Output 1 (or relay control)
// ... (mapped through relay module)

// ============================================================
// SAFE GPIO Pins for User Development
// ============================================================
// These pins are SAFE to use without conflicts:
#define GPIO_SAFE_0         0     // ⚠️ STRAPPING PIN - Safe after boot
#define GPIO_SAFE_3         3     // ✅ Safe (JTAG data, usually safe)
#define GPIO_SAFE_4         4     // ✅ Safe
#define GPIO_SAFE_8         8     // ✅ Safe
#define GPIO_SAFE_9         9     // ⚠️ SPI1 CS (shared resource)
#define GPIO_SAFE_10        10    // ⚠️ Reserved Flash CS
#define GPIO_SAFE_21        21    // ✅ Safe
#define GPIO_SAFE_33        33    // ✅ Safe
#define GPIO_SAFE_34        34    // ✅ Safe
#define GPIO_SAFE_35        35    // ✅ Safe
#define GPIO_SAFE_36        36    // ✅ Safe
#define GPIO_SAFE_37        37    // ✅ Safe
#define GPIO_SAFE_39        39    // ✅ Safe
#define GPIO_SAFE_45        45    // ✅ Safe
#define GPIO_SAFE_47        47    // ✅ Safe
#define GPIO_SAFE_48        48    // ✅ Safe

// ============================================================
// STRAPPING PINS (Caution - affect boot behavior)
// ============================================================
// 
// GPIO0  - Download mode enable (hold LOW at boot for prog mode)
// GPIO3  - JTAG functionality
// GPIO19 - USB device enable (D-)
// GPIO20 - USB device enable (D+)
// GPIO45 - Power domain selector
// 
// ⚠️ CAUTION: Avoid toggling these during boot!
// ⚠️ After power-up, these pins CAN be used freely
//

// ============================================================
// RESERVED/UNAVAILABLE PINS
// ============================================================
// The following pins are NOT available or permanently reserved:
//
// GPIO5, GPIO6, GPIO7, GPIO10  - Flash SPI (Cannot use)
// GPIO19, GPIO20               - USB D+/D- (Cannot modify)
// GPIO43, GPIO44               - UART0 for USB-UART (DO NOT use)
// 
// Total available GPIO for user: ~28 pins (varies with board config)

// ============================================================
// ADC Channels (Available)
// ============================================================
#define GPIO_ADC0           0     // GPIO0 → ADC1_CH0
#define GPIO_ADC1           1     // GPIO1 → ADC1_CH1
#define GPIO_ADC2           2     // GPIO2 → ADC1_CH2
#define GPIO_ADC3           3     // GPIO3 → ADC1_CH3
#define GPIO_ADC4           4     // GPIO4 → ADC1_CH4
#define GPIO_ADC_TEMP       -1    // Internal Temperature Sensor

// ============================================================
// PWM Channels (LEDC - LED PWM Controller)
// ============================================================
#define PWM_TIMER_0         0     // Timer 0
#define PWM_TIMER_1         1     // Timer 1
#define PWM_TIMER_2         2     // Timer 2
#define PWM_TIMER_3         3     // Timer 3

#define PWM_CHANNEL_0       0     // Channel 0 (used: Buzzer on GPIO46)
#define PWM_CHANNEL_1       1     // Channel 1
#define PWM_CHANNEL_2       2     // Channel 2
#define PWM_CHANNEL_3       3     // Channel 3
// ... up to PWM_CHANNEL_7

// ============================================================
// Recommended Development Pins
// ============================================================
// For NEW projects, prioritize these for safety:
//
// Digital I/O:     GPIO4, GPIO8, GPIO21, GPIO33-39, GPIO45, GPIO47, GPIO48
// I2C:             GPIO1/2 (I2C0) or GPIO40/41 (I2C1)
// SPI:             GPIO11-13 (MOSI/MISO/CLK) + GPIO9 (CS)
// UART:            GPIO17/18 (UART1)
// PWM/Timer:       GPIO3, GPIO4, GPIO8, GPIO21, GPIO33-37, GPIO39, GPIO45, GPIO47, GPIO48
// ADC:             GPIO1-4
//

#endif // ESP32S3_PINOUT_H
