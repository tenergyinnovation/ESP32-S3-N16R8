/*
 * ============================================================
 * ESP32-S3-N16R8 Development Guide
 * GPIO Usage & Best Practices
 * ============================================================
 */

// Import the pinout reference
#include "ESP32S3_Pinout.h"

// ============================================================
// CONFIGURATION RECOMMENDATIONS
// ============================================================

/*
 * 📋 QUICK REFERENCE: USB Port Selection
 * 
 * Default (PRIMARY):    USB-UART (CH343P)
 *   ✓ Location: /dev/cu.usbmodem1201
 *   ✓ Auto-upload (no button pressing)
 *   ✓ No special configuration needed
 *   ✓ RECOMMENDED for normal development
 * 
 * Alternative:          USB-OTG (Native USB)
 *   ⚠ Location: /dev/cu.usbmodem595B0518221
 *   ⚠ Manual boot: Press BOOT + RST to upload
 *   ⚠ Needs -DARDUINO_USB_CDC_ON_BOOT=1
 *   ⚠ Use only if USB-UART unavailable
 */

// ============================================================
// SAFE GPIO PINS FOR USER PROJECTS
// ============================================================

/*
 * Category 1: SAFE - No conflicts, no strapping effects
 * 
 * GPIO: 3, 4, 8, 9, 21, 33, 34, 35, 36, 37, 39, 45, 47, 48
 * 
 * Recommended usage:
 * - Digital I/O (input/output)
 * - PWM/Timer signals
 * - Sensor data lines
 * 
 * Example:
 *   #define MY_LED_PIN          GPIO_SAFE_37
 *   #define MY_BUTTON_PIN       GPIO_SAFE_39
 *   #define MY_SENSOR_PIN       GPIO_SAFE_47
 */

// ============================================================
// AVOID THESE PINS
// ============================================================

/*
 * ❌ RESERVED (Cannot use):
 *   GPIO5, 6, 7, 10      → Flash SPI (internal)
 *   GPIO19, 20           → USB D+/D- (USB-OTG)
 *   GPIO43, 44           → UART0 (USB-UART CH343P)
 * 
 * ⚠️ STRAPPING PINS (Safe after boot, but affects boot mode):
 *   GPIO0                → Download mode enable
 *   GPIO3                → JTAG functionality
 *   GPIO45               → Power domain selector
 *   → Use freely AFTER boot completes, but avoid toggling at startup
 * 
 * ⚠️ SHARED RESOURCES (May conflict if using specific peripherals):
 *   GPIO1, 2             → I2C0 (if using onboard I2C expander TCA9554)
 *   GPIO15, 16           → UART2 optional (can use for custom UART)
 *   GPIO17, 18           → UART1 (can be used for debugging or 3rd device)
 *   GPIO40, 41           → I2C1 (alternative I2C bus)
 */

// ============================================================
// SAFE PROJECTS: Example GPIO Allocations
// ============================================================

/*
 * PROJECT EXAMPLE: Environmental Sensor System
 * 
 * Sensors:
 *   - DHT22 (Temperature/Humidity)  → GPIO_SAFE_37 (GPIO37)
 *   - BMP280 (Pressure)             → GPIO1/2 (I2C0) + TCA9554
 *   - Air Quality (MQ135)           → ADC pin (GPIO4)
 * 
 * Outputs:
 *   - Status LED                    → GPIO_SAFE_39 (GPIO39)
 *   - Buzzer/Alert                  → GPIO_SAFE_47 (GPIO47) + PWM
 *   - Optional relay                → GPIO_SAFE_21 (GPIO21)
 * 
 * Communications:
 *   - Debug/Logging                 → Serial (USB-UART primary)
 *   - Data transmission (optional)  → GPIO17/18 (UART1)
 * 
 * #include "ESP32S3_Pinout.h"
 * 
 * #define DHT22_PIN           GPIO_SAFE_37
 * #define STATUS_LED_PIN      GPIO_SAFE_39
 * #define BUZZER_PIN          GPIO_SAFE_47
 * #define RELAY_PIN           GPIO_SAFE_21
 * 
 * void setup() {
 *   Serial.begin(115200);
 *   pinMode(DHT22_PIN, INPUT);
 *   pinMode(STATUS_LED_PIN, OUTPUT);
 *   pinMode(BUZZER_PIN, OUTPUT);
 *   pinMode(RELAY_PIN, OUTPUT);
 * }
 */

// ============================================================
// UART/SERIAL CONFIGURATIONS
// ============================================================

/*
 * UART0 (USB-UART via CH343P) - PRIMARY
 *   Pins: GPIO43 (TX), GPIO44 (RX) - RESERVED
 *   Speed: 115200 baud (fixed, controlled by CH343P)
 *   Use: Serial.begin(115200)
 *   Output: /dev/cu.usbmodem1201
 * 
 * UART1 (User available)
 *   Pins: GPIO17 (TX), GPIO18 (RX)
 *   Speed: User configurable
 *   Use: Serial1.begin(115200, SERIAL_8N1, 18, 17)
 *   Purpose: 2nd serial device, LoRa modules, external gateway
 * 
 * UART2 (Optional)
 *   Pins: GPIO16 (TX), GPIO15 (RX)
 *   Speed: User configurable
 *   Use: Serial2.begin(9600, SERIAL_8N1, 15, 16)
 *   Purpose: Additional serial interface (rarely used)
 */

// ============================================================
// I2C CONFIGURATIONS
// ============================================================

/*
 * I2C Bus 0 (Onboard)
 *   SDA: GPIO1
 *   SCL: GPIO2
 *   Address: I2C devices (TCA9554 expander at 0x20)
 *   Use for: Onboard peripherals (DI/DO expander, RTC)
 * 
 * I2C Bus 1 (Available for user)
 *   SDA: GPIO41
 *   SCL: GPIO40
 *   Use for: External sensors (BME280, HTU21D, etc.)
 * 
 * Typical setup:
 *   TwoWire I2C1 = TwoWire(1);
 *   I2C1.begin(41, 40);  // SDA=GPIO41, SCL=GPIO40
 */

// ============================================================
// ADC / ANALOG INPUT
// ============================================================

/*
 * ADC1 Channels available:
 *   GPIO1 → ADC1_CH0
 *   GPIO2 → ADC1_CH1
 *   GPIO3 → ADC1_CH2
 *   GPIO4 → ADC1_CH3
 *   ... up to GPIO17
 * 
 * Usage example:
 *   #define SENSOR_PIN   4
 *   
 *   void setup() {
 *     analogSetAttenuation(ADC_11db);  // Full range 0-3.3V
 *     pinMode(SENSOR_PIN, ANALOG);
 *   }
 *   
 *   void loop() {
 *     int raw = analogRead(SENSOR_PIN);
 *     float voltage = raw * (3.3 / 4095);
 *   }
 */

// ============================================================
// PWM / TIMER OUTPUTS (LEDC)
// ============================================================

/*
 * LEDC (LED PWM Controller) features:
 *   - 4 timers (0-3)
 *   - 8 channels (0-7)
 *   - Up to 80MHz frequency
 * 
 * Current onboard usage:
 *   GPIO46 (LEDC Channel 0) → Buzzer control
 *   GPIO38 (GPIO)          → RGB LED (WS2812B NeoPixel)
 * 
 * User project example (PWM fan control):
 *   #define FAN_PIN            GPIO_SAFE_47
 *   #define PWM_FREQUENCY      5000   // 5kHz
 *   #define PWM_RESOLUTION     8      // 256 levels
 * 
 *   ledcSetup(0, PWM_FREQUENCY, PWM_RESOLUTION);
 *   ledcAttachPin(FAN_PIN, 0);
 *   ledcWrite(0, 200);  // ~78% duty cycle
 */

// ============================================================
// BOOT SEQUENCE & STRAPPING PINS
// ============================================================

/*
 * During ESP32-S3 boot (first 100ms after power-up):
 * 
 * GPIO0 is sampled:
 *   - HIGH (floating/pulled-up)   → Normal boot
 *   - LOW (grounded)              → Download/Flash mode
 * 
 * Important:
 *   ✓ After boot completes, GPIO0 is FREE to use normally
 *   ✓ USB-UART (CH343P) handles DTR/RTS automatically
 *   ✓ USB-OTG requires manual button press (BOOT + RST)
 * 
 * Recommendation:
 *   - Avoid connecting GPIO0 to devices that permanently ground it
 *   - Use GPIO0 for non-critical inputs only
 *   - Prefer GPIO3, 4, 8, 21, 33-37, 39, 45, 47, 48 instead
 */

// ============================================================
// PROJECT LAYOUT TEMPLATE
// ============================================================

#include <Arduino.h>
#include "ESP32S3_Pinout.h"

// ─── Define your project GPIO here ───
#define USER_LED_PIN          GPIO_SAFE_39
#define USER_BUTTON_PIN       GPIO_SAFE_37
#define USER_SENSOR_PIN       GPIO_SAFE_21
// #define USER_PWM_PIN        GPIO_SAFE_47

void setup() {
  Serial.begin(115200);
  
  // Configure GPIO
  pinMode(USER_LED_PIN, OUTPUT);
  pinMode(USER_BUTTON_PIN, INPUT_PULLUP);
  pinMode(USER_SENSOR_PIN, INPUT);
  
  Serial.println("✓ ESP32-S3 initialized with safe GPIO configuration");
}

void loop() {
  // Your code here
  digitalWrite(USER_LED_PIN, HIGH);
  delay(500);
  digitalWrite(USER_LED_PIN, LOW);
  delay(500);
}

// ============================================================
// END OF DEVELOPMENT GUIDE
// ============================================================
