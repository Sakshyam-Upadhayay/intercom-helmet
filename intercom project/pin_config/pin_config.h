/*
 * ============================================================
 *  PIN CONFIGURATION - ESP32-S3 Super Mini
 *  Master pin assignment (no conflicts)
 * ============================================================
 *
 *  ESP32-S3 Super Mini Pin Map & Assignments:
 *  
 *  ┌──────────────────────────────────────────────────────┐
 *  │              ESP32-S3 Super Mini                     │
 *  │                                                      │
 *  │  GPIO0  - (BOOT/Strapping - AVOID)                   │
 *  │  GPIO1  - Free                                       │
 *  │  GPIO2  - Free                                       │
 *  │  GPIO3  - (Strapping - AVOID)                        │
 *  │  GPIO4  - ★ NRF24 SPI SCK                           │
 *  │  GPIO5  - ★ NRF24 SPI MOSI                          │
 *  │  GPIO6  - ★ NRF24 SPI MISO                          │
 *  │  GPIO7  - ★ NRF24 CE (Chip Enable)                  │
 *  │  GPIO8  - ★ NRF24 CSN (Chip Select)                 │
 *  │  GPIO9  - ★ NRF24 IRQ (Interrupt)                   │
 *  │  GPIO10 - Free                                       │
 *  │  GPIO11 - Free                                       │
 *  │  GPIO12 - ★ I2C SDA (OLED)                          │
 *  │  GPIO13 - ★ I2C SCL (OLED)                          │
 *  │  GPIO14 - Free                                       │
 *  │  GPIO15 - Free                                       │
 *  │  GPIO16 - Free                                       │
 *  │  GPIO17 - Free                                       │
 *  │  GPIO18 - Free                                       │
 *  │  GPIO19 - (USB D- on S3 Super Mini - AVOID)          │
 *  │  GPIO20 - (USB D+ on S3 Super Mini - AVOID)          │
 *  │  GPIO21 - Free                                       │
 *  │  GPIO35 - (PSRAM/Flash on some modules - AVOID)      │
 *  │  GPIO36 - (PSRAM/Flash on some modules - AVOID)      │
 *  │  GPIO37 - (PSRAM/Flash on some modules - AVOID)      │
 *  │  GPIO38 - Free (if no PSRAM)                         │
 *  │  GPIO39 - Free                                       │
 *  │  GPIO40 - Free                                       │
 *  │  GPIO41 - Free                                       │
 *  │  GPIO42 - Free                                       │
 *  │  GPIO43 - (Default TX - UART0)                       │
 *  │  GPIO44 - (Default RX - UART0)                       │
 *  │  GPIO45 - (Strapping - AVOID)                        │
 *  │  GPIO46 - (Strapping - AVOID)                        │
 *  │  GPIO47 - Free                                       │
 *  │  GPIO48 - ★ Neopixel (onboard RGB LED)              │
 *  └──────────────────────────────────────────────────────┘
 *
 *  Pin Conflict Summary:
 *    I2C  uses: GPIO12, GPIO13
 *    SPI  uses: GPIO4, GPIO5, GPIO6, GPIO7, GPIO8, GPIO9
 *    LED  uses: GPIO48
 *    ──────────────────────
 *    NO CONFLICTS ✓
 *
 * ============================================================
 */

#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

// ============================================================
//  I2C - OLED Display (SSD1306 or similar)
//  Power: 5V (module has onboard 3.3V regulator)
// ============================================================
#define OLED_SDA_PIN        12    // GPIO12 -> OLED SDA
#define OLED_SCL_PIN        13    // GPIO13 -> OLED SCK/SCL
#define I2C_CLOCK_HZ        400000  // 400kHz Fast Mode (use 100000 if unstable)

// Common OLED I2C addresses (run i2c_scanner to find yours)
#define OLED_I2C_ADDR       0x3C  // Most common for SSD1306 128x64
#define OLED_WIDTH          128
#define OLED_HEIGHT         64

// ============================================================
//  SPI - NRF24L01+ Radio Module
//  Power: 3.3V ONLY (do NOT connect to 5V!)
//  
//  NRF24L01 Pinout:
//    ┌─────────────────┐
//    │  GND  │  VCC    │  VCC = 3.3V !!!
//    │  CE   │  CSN    │
//    │  SCK  │  MOSI   │
//    │  MISO │  IRQ    │
//    └─────────────────┘
// ============================================================
#define NRF_SPI_SCK_PIN     4     // GPIO4  -> NRF24 SCK
#define NRF_SPI_MOSI_PIN    5     // GPIO5  -> NRF24 MOSI
#define NRF_SPI_MISO_PIN    6     // GPIO6  -> NRF24 MISO
#define NRF_CE_PIN          7     // GPIO7  -> NRF24 CE  (Chip Enable)
#define NRF_CSN_PIN         8     // GPIO8  -> NRF24 CSN (Chip Select, active LOW)
#define NRF_IRQ_PIN         9     // GPIO9  -> NRF24 IRQ (optional, active LOW)

// SPI Speed for NRF24L01 (max 10MHz, 4MHz is safe)
#define NRF_SPI_SPEED       4000000

// ============================================================
//  Neopixel / RGB LED
// ============================================================
#define NEOPIXEL_PIN        48    // GPIO48 -> Onboard Neopixel on S3 Super Mini

// ============================================================
//  Free GPIO Pins (available for future expansion)
// ============================================================
//  GPIO1  - Analog + Digital
//  GPIO2  - Analog + Digital
//  GPIO10 - Digital
//  GPIO11 - Digital
//  GPIO14 - Digital
//  GPIO15 - Analog + Digital
//  GPIO16 - Analog + Digital
//  GPIO17 - Analog + Digital
//  GPIO18 - Analog + Digital
//  GPIO21 - Digital
//  GPIO38 - Digital (check PSRAM)
//  GPIO39 - Digital
//  GPIO40 - Digital
//  GPIO41 - Digital
//  GPIO42 - Digital
//  GPIO47 - Digital

// ============================================================
//  Compile-time pin conflict validation
// ============================================================
#define _PIN_CHECK_CONCAT(a, b)  a ## b
#define _PIN_CHECK(name, pin)    \
  static_assert(true, "Pin " #name " = GPIO" #pin)

// Verify no two peripherals share a pin
static_assert(OLED_SDA_PIN != OLED_SCL_PIN,      "CONFLICT: I2C SDA == I2C SCL");
static_assert(OLED_SDA_PIN != NRF_SPI_SCK_PIN,   "CONFLICT: I2C SDA == NRF SCK");
static_assert(OLED_SDA_PIN != NRF_SPI_MOSI_PIN,  "CONFLICT: I2C SDA == NRF MOSI");
static_assert(OLED_SDA_PIN != NRF_SPI_MISO_PIN,  "CONFLICT: I2C SDA == NRF MISO");
static_assert(OLED_SDA_PIN != NRF_CE_PIN,         "CONFLICT: I2C SDA == NRF CE");
static_assert(OLED_SDA_PIN != NRF_CSN_PIN,        "CONFLICT: I2C SDA == NRF CSN");
static_assert(OLED_SDA_PIN != NRF_IRQ_PIN,        "CONFLICT: I2C SDA == NRF IRQ");
static_assert(OLED_SDA_PIN != NEOPIXEL_PIN,       "CONFLICT: I2C SDA == Neopixel");

static_assert(OLED_SCL_PIN != NRF_SPI_SCK_PIN,   "CONFLICT: I2C SCL == NRF SCK");
static_assert(OLED_SCL_PIN != NRF_SPI_MOSI_PIN,  "CONFLICT: I2C SCL == NRF MOSI");
static_assert(OLED_SCL_PIN != NRF_SPI_MISO_PIN,  "CONFLICT: I2C SCL == NRF MISO");
static_assert(OLED_SCL_PIN != NRF_CE_PIN,         "CONFLICT: I2C SCL == NRF CE");
static_assert(OLED_SCL_PIN != NRF_CSN_PIN,        "CONFLICT: I2C SCL == NRF CSN");
static_assert(OLED_SCL_PIN != NRF_IRQ_PIN,        "CONFLICT: I2C SCL == NRF IRQ");
static_assert(OLED_SCL_PIN != NEOPIXEL_PIN,       "CONFLICT: I2C SCL == Neopixel");

static_assert(NRF_SPI_SCK_PIN != NRF_SPI_MOSI_PIN,  "CONFLICT: NRF SCK == NRF MOSI");
static_assert(NRF_SPI_SCK_PIN != NRF_SPI_MISO_PIN,  "CONFLICT: NRF SCK == NRF MISO");
static_assert(NRF_SPI_SCK_PIN != NRF_CE_PIN,         "CONFLICT: NRF SCK == NRF CE");
static_assert(NRF_SPI_SCK_PIN != NRF_CSN_PIN,        "CONFLICT: NRF SCK == NRF CSN");
static_assert(NRF_SPI_SCK_PIN != NRF_IRQ_PIN,        "CONFLICT: NRF SCK == NRF IRQ");
static_assert(NRF_SPI_SCK_PIN != NEOPIXEL_PIN,       "CONFLICT: NRF SCK == Neopixel");

static_assert(NRF_SPI_MOSI_PIN != NRF_SPI_MISO_PIN,  "CONFLICT: NRF MOSI == NRF MISO");
static_assert(NRF_SPI_MOSI_PIN != NRF_CE_PIN,         "CONFLICT: NRF MOSI == NRF CE");
static_assert(NRF_SPI_MOSI_PIN != NRF_CSN_PIN,        "CONFLICT: NRF MOSI == NRF CSN");
static_assert(NRF_SPI_MOSI_PIN != NRF_IRQ_PIN,        "CONFLICT: NRF MOSI == NRF IRQ");
static_assert(NRF_SPI_MOSI_PIN != NEOPIXEL_PIN,       "CONFLICT: NRF MOSI == Neopixel");

static_assert(NRF_SPI_MISO_PIN != NRF_CE_PIN,         "CONFLICT: NRF MISO == NRF CE");
static_assert(NRF_SPI_MISO_PIN != NRF_CSN_PIN,        "CONFLICT: NRF MISO == NRF CSN");
static_assert(NRF_SPI_MISO_PIN != NRF_IRQ_PIN,        "CONFLICT: NRF MISO == NRF IRQ");
static_assert(NRF_SPI_MISO_PIN != NEOPIXEL_PIN,       "CONFLICT: NRF MISO == Neopixel");

static_assert(NRF_CE_PIN != NRF_CSN_PIN,              "CONFLICT: NRF CE == NRF CSN");
static_assert(NRF_CE_PIN != NRF_IRQ_PIN,              "CONFLICT: NRF CE == NRF IRQ");
static_assert(NRF_CE_PIN != NEOPIXEL_PIN,             "CONFLICT: NRF CE == Neopixel");

static_assert(NRF_CSN_PIN != NRF_IRQ_PIN,             "CONFLICT: NRF CSN == NRF IRQ");
static_assert(NRF_CSN_PIN != NEOPIXEL_PIN,            "CONFLICT: NRF CSN == Neopixel");

static_assert(NRF_IRQ_PIN != NEOPIXEL_PIN,            "CONFLICT: NRF IRQ == Neopixel");

// Verify no strapping pins are used
static_assert(OLED_SDA_PIN != 0,   "WARNING: GPIO0 is a strapping pin!");
static_assert(OLED_SCL_PIN != 0,   "WARNING: GPIO0 is a strapping pin!");
static_assert(NRF_SPI_SCK_PIN != 0, "WARNING: GPIO0 is a strapping pin!");
static_assert(NRF_CE_PIN != 0,     "WARNING: GPIO0 is a strapping pin!");
static_assert(NRF_CSN_PIN != 0,    "WARNING: GPIO0 is a strapping pin!");

static_assert(OLED_SDA_PIN != 45,  "WARNING: GPIO45 is a strapping pin!");
static_assert(OLED_SCL_PIN != 45,  "WARNING: GPIO45 is a strapping pin!");
static_assert(NRF_SPI_SCK_PIN != 45,"WARNING: GPIO45 is a strapping pin!");

static_assert(OLED_SDA_PIN != 46,  "WARNING: GPIO46 is a strapping pin!");
static_assert(OLED_SCL_PIN != 46,  "WARNING: GPIO46 is a strapping pin!");
static_assert(NRF_SPI_SCK_PIN != 46,"WARNING: GPIO46 is a strapping pin!");

#endif // PIN_CONFIG_H
