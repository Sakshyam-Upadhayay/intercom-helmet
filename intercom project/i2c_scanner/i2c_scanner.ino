/*
 * ============================================================
 *  I2C Auto Address Finder with OLED Display
 *  ESP32-S3 Super Mini  |  0.91" OLED 128x32 (SSD1306)
 * ============================================================
 *
 *  This sketch:
 *    1. Scans the entire I2C bus to find all devices
 *    2. Auto-detects the OLED display address (0x3C or 0x3D)
 *    3. Initializes the OLED using the found address
 *    4. Displays ALL found devices ON the OLED itself
 *       — including the OLED's own I2C address!
 *    5. Shows pin wiring info on screen
 *    6. Re-scans every 5 seconds (hot-plug friendly)
 *
 *  Wiring:
 *    OLED SDA  -> GPIO12
 *    OLED SCL  -> GPIO13
 *    OLED VCC  -> 5V  (module has onboard 3.3V regulator)
 *    OLED GND  -> GND
 *    Neopixel  -> GPIO48 (onboard on S3 Super Mini)
 *
 *  Library Required:
 *    U8g2  (Install via Arduino Library Manager -> search "U8g2")
 *
 * ============================================================
 */

#include <Wire.h>
#include <U8g2lib.h>

// ═══════════════════════════════════════════════
//  Pin Definitions
// ═══════════════════════════════════════════════
#define I2C_SDA_PIN    10
#define I2C_SCL_PIN    8
#define NEOPIXEL_PIN   48

// ═══════════════════════════════════════════════
//  Scan Results Storage
// ═══════════════════════════════════════════════
#define MAX_DEVICES    20
uint8_t  foundAddr[MAX_DEVICES];
uint8_t  foundCount     = 0;
uint8_t  oledAddr       = 0;
bool     oledReady      = false;
uint32_t scanNumber     = 0;

// ═══════════════════════════════════════════════
//  U8g2 Display Object
//  0.91" OLED = 128x32 SSD1306
//  Using HW I2C — requires Wire.begin() first
// ═══════════════════════════════════════════════
U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C u8g2(
  U8G2_R0,              // rotation: no rotation
  /* reset=*/ U8X8_PIN_NONE  // no reset pin wired
);

// ═══════════════════════════════════════════════
//  Neopixel Helper
// ═══════════════════════════════════════════════
void led(uint8_t r, uint8_t g, uint8_t b) {
  neopixelWrite(NEOPIXEL_PIN, r, g, b);
}

// ═══════════════════════════════════════════════
//  I2C Bus Scanner
//  Returns number of devices found
// ═══════════════════════════════════════════════
uint8_t scanI2CBus() {
  foundCount = 0;

  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    uint8_t err = Wire.endTransmission();

    if (err == 0 && foundCount < MAX_DEVICES) {
      foundAddr[foundCount++] = addr;
    }
  }
  return foundCount;
}

// ═══════════════════════════════════════════════
//  Auto-detect OLED address
//  Tries common SSD1306 addresses: 0x3C, 0x3D
//  Returns the address or 0 if not found
// ═══════════════════════════════════════════════
uint8_t findOLEDAddress() {
  // Check if 0x3C is among found devices (most common)
  for (uint8_t i = 0; i < foundCount; i++) {
    if (foundAddr[i] == 0x3C) return 0x3C;
  }
  // Check alternate address 0x3D
  for (uint8_t i = 0; i < foundCount; i++) {
    if (foundAddr[i] == 0x3D) return 0x3D;
  }
  return 0;  // No OLED found
}

// ═══════════════════════════════════════════════
//  Identify known I2C device by address
// ═══════════════════════════════════════════════
const char* identifyDevice(uint8_t addr) {
  switch (addr) {
    case 0x3C: return "SSD1306 OLED";
    case 0x3D: return "SSD1306 OLED";
    case 0x27: return "PCF8574/LCD";
    case 0x20: return "PCF8574A";
    case 0x48: return "ADS1115/TMP102";
    case 0x50: return "EEPROM";
    case 0x57: return "EEPROM-Pg";
    case 0x68: return "RTC/MPU6050";
    case 0x76: return "BME/BMP280";
    case 0x77: return "BME/BMP280";
    case 0x29: return "VL53L0X";
    case 0x53: return "ADXL345";
    case 0x1E: return "HMC5883L";
    case 0x40: return "INA219";
    case 0x44: return "SHT30";
    default:   return "Unknown";
  }
}

// ═══════════════════════════════════════════════
//  Display: Startup / Scanning Animation
// ═══════════════════════════════════════════════
void displayScanning() {
  if (!oledReady) return;

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);

  // Centered title
  const char* title = "SCANNING I2C...";
  int tw = u8g2.getStrWidth(title);
  u8g2.drawStr((128 - tw) / 2, 10, title);

  // Animated dots based on time
  int dots = (millis() / 300) % 4;
  char dotStr[5] = "";
  for (int i = 0; i < dots; i++) dotStr[i] = '.';
  dotStr[dots] = '\0';
  u8g2.drawStr(56, 24, dotStr);

  // Pin info at bottom
  u8g2.setFont(u8g2_font_4x6_tr);
  u8g2.drawStr(0, 32, "SDA:GPIO12  SCL:GPIO13");

  u8g2.sendBuffer();
}

// ═══════════════════════════════════════════════
//  Display: Scan Results on OLED
//  Shows all found devices + highlights OLED's
//  own address with a marker
// ═══════════════════════════════════════════════
void displayResults() {
  if (!oledReady) return;

  u8g2.clearBuffer();

  // ---- Line 1: Header with scan count ----
  u8g2.setFont(u8g2_font_5x8_tr);
  char header[28];
  snprintf(header, sizeof(header), "I2C SCAN #%lu  [%d found]",
           (unsigned long)scanNumber, foundCount);
  u8g2.drawStr(0, 7, header);

  // Thin separator line
  u8g2.drawHLine(0, 9, 128);

  // ---- Line 2: OLED's own address + wiring ----
  u8g2.setFont(u8g2_font_4x6_tr);
  char oledLine[32];
  snprintf(oledLine, sizeof(oledLine), "OLED@0x%02X  SDA:%d SCL:%d",
           oledAddr, I2C_SDA_PIN, I2C_SCL_PIN);
  u8g2.drawStr(0, 18, oledLine);

  // ---- Lines 3-4: All found addresses ----
  // Build address list string
  char addrList[64] = "";
  int pos = 0;
  for (uint8_t i = 0; i < foundCount && pos < 58; i++) {
    char tmp[8];
    // Mark the OLED's own address with an asterisk
    if (foundAddr[i] == oledAddr) {
      snprintf(tmp, sizeof(tmp), "*%02X ", foundAddr[i]);
    } else {
      snprintf(tmp, sizeof(tmp), "%02X ", foundAddr[i]);
    }
    int len = strlen(tmp);
    if (pos + len < 63) {
      strcat(addrList, tmp);
      pos += len;
    }
  }

  // Split into two lines if needed (max ~30 chars per line at 4x6 font)
  if (pos <= 30) {
    // Fits on one line
    u8g2.drawStr(0, 26, addrList);
    // Show device name for single device
    if (foundCount == 1) {
      u8g2.drawStr(0, 32, identifyDevice(foundAddr[0]));
    }
  } else {
    // Need two lines — split at a space near the middle
    char line3[33] = "";
    char line4[33] = "";
    strncpy(line3, addrList, 30);
    line3[30] = '\0';
    // Find last space to break cleanly
    int breakAt = 30;
    for (int j = 29; j > 15; j--) {
      if (line3[j] == ' ') { breakAt = j; break; }
    }
    line3[breakAt] = '\0';
    strncpy(line4, addrList + breakAt + 1, 30);
    line4[30] = '\0';

    u8g2.drawStr(0, 26, line3);
    u8g2.drawStr(0, 32, line4);
  }

  u8g2.sendBuffer();
}

// ═══════════════════════════════════════════════
//  Display: No Devices Found
// ═══════════════════════════════════════════════
void displayNoDevices() {
  if (!oledReady) return;

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_5x8_tr);

  u8g2.drawStr(10, 8,  "NO I2C DEVICES");
  u8g2.drawStr(28, 18, "FOUND!");

  u8g2.setFont(u8g2_font_4x6_tr);
  u8g2.drawStr(0, 28, "Check SDA:12 SCL:13 wiring");

  u8g2.sendBuffer();
}

// ═══════════════════════════════════════════════
//  Serial: Print detailed scan report
// ═══════════════════════════════════════════════
void serialPrintReport() {
  Serial.println();
  Serial.println("╔══════════════════════════════════════════╗");
  Serial.printf( "║  I2C SCAN #%lu                            \n", (unsigned long)scanNumber);
  Serial.println("╠══════════════════════════════════════════╣");
  Serial.printf( "║  SDA: GPIO%d   SCL: GPIO%d              \n", I2C_SDA_PIN, I2C_SCL_PIN);
  Serial.printf( "║  Devices Found: %d                       \n", foundCount);

  if (oledAddr != 0) {
    Serial.printf("║  OLED Auto-Detected: 0x%02X ★            \n", oledAddr);
  } else {
    Serial.println("║  OLED: NOT DETECTED                     ");
  }

  Serial.println("╠══════════════════════════════════════════╣");

  if (foundCount > 0) {
    Serial.println("║  ADDR   DEVICE                          ");
    Serial.println("║  ────   ──────────────────              ");
    for (uint8_t i = 0; i < foundCount; i++) {
      const char* name = identifyDevice(foundAddr[i]);
      char marker = (foundAddr[i] == oledAddr) ? '*' : ' ';
      Serial.printf("║  0x%02X %c %s\n", foundAddr[i], marker, name);
    }
  } else {
    Serial.println("║  (no devices found)                     ");
  }

  Serial.println("╚══════════════════════════════════════════╝");
  Serial.println();
}

// ═══════════════════════════════════════════════
//  SETUP
// ═══════════════════════════════════════════════
void setup() {
  Serial.begin(115200);

  // Wait for USB-CDC serial on S3
  unsigned long t0 = millis();
  while (!Serial && (millis() - t0 < 3000)) delay(10);
  delay(300);

  pinMode(NEOPIXEL_PIN, OUTPUT);
  led(0, 0, 40);  // Blue = starting

  Serial.println();
  Serial.println("════════════════════════════════════════════");
  Serial.println("  I2C Auto Address Finder + OLED Display");
  Serial.println("  ESP32-S3 Super Mini | 0.91\" OLED 128x32");
  Serial.println("════════════════════════════════════════════");
  Serial.printf( "  SDA: GPIO%d  |  SCL: GPIO%d\n", I2C_SDA_PIN, I2C_SCL_PIN);
  Serial.println("════════════════════════════════════════════");

  // Initialize I2C bus with custom pins
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);  // 100kHz for reliable scanning

  // ---- Initial scan to find the OLED ----
  Serial.println("\n[1/3] Scanning I2C bus...");
  led(0, 0, 80);  // Bright blue = scanning
  delay(100);      // Let bus settle

  scanI2CBus();
  scanNumber = 1;

  Serial.printf("[2/3] Found %d device(s)\n", foundCount);

  // ---- Auto-detect OLED address ----
  oledAddr = findOLEDAddress();

  if (oledAddr != 0) {
    Serial.printf("[3/3] OLED detected at 0x%02X — initializing display...\n", oledAddr);
    led(0, 60, 30);  // Teal = OLED found, initializing

    // Set the auto-detected address on U8g2
    // U8g2 expects 8-bit I2C address (7-bit shifted left by 1)
    u8g2.setI2CAddress(oledAddr << 1);
    u8g2.begin();
    u8g2.setContrast(200);  // Bright display

    oledReady = true;
    Serial.println("     ✓ OLED initialized successfully!");

    // Show brief splash
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_5x8_tr);
    u8g2.drawStr(16, 8,  "I2C AUTO FINDER");
    u8g2.drawStr(16, 18, "ESP32-S3 Mini");
    u8g2.setFont(u8g2_font_4x6_tr);
    char splash[32];
    snprintf(splash, sizeof(splash), "OLED found @ 0x%02X", oledAddr);
    u8g2.drawStr(16, 28, splash);
    // Draw a small frame
    u8g2.drawFrame(0, 0, 128, 32);
    u8g2.sendBuffer();
    delay(2000);

    led(0, 80, 0);  // Green = all good

  } else {
    Serial.println("[3/3] ✗ No OLED found at 0x3C or 0x3D");
    Serial.println("     Continuing with Serial output only...");
    oledReady = false;
    led(80, 30, 0);  // Orange = no OLED
  }

  // Print initial scan report
  serialPrintReport();

  // Show initial results on OLED
  if (oledReady) {
    displayResults();
  }
}

// ═══════════════════════════════════════════════
//  LOOP — Re-scan every 5 seconds
// ═══════════════════════════════════════════════
void loop() {
  delay(5000);

  // Show scanning animation
  led(0, 0, 60);  // Blue = scanning
  if (oledReady) {
    displayScanning();
    delay(800);  // Show animation briefly
  }

  // Re-scan the bus
  uint8_t prevCount = foundCount;
  scanI2CBus();
  scanNumber++;

  // Check if OLED is still there
  uint8_t newOledAddr = findOLEDAddress();

  if (newOledAddr != 0 && !oledReady) {
    // OLED just appeared! (hot-plugged)
    oledAddr = newOledAddr;
    u8g2.setI2CAddress(oledAddr << 1);
    u8g2.begin();
    u8g2.setContrast(200);
    oledReady = true;
    Serial.printf("★ OLED hot-detected at 0x%02X!\n", oledAddr);
  }
  else if (newOledAddr == 0 && oledReady) {
    // OLED disappeared
    oledReady = false;
    Serial.println("✗ OLED disconnected!");
  }

  // Print to Serial
  serialPrintReport();

  // Update OLED display
  if (oledReady && foundCount > 0) {
    displayResults();
    led(0, 80, 0);  // Green
  }
  else if (oledReady && foundCount == 0) {
    displayNoDevices();
    led(80, 0, 0);  // Red
  }
  else {
    // No OLED — indicate via Neopixel only
    if (foundCount > 0) {
      led(0, 80, 0);    // Green = devices found (no display)
    } else {
      led(80, 0, 0);    // Red = nothing
    }
  }

  // Flash if device count changed (hot-plug detection)
  if (foundCount != prevCount) {
    Serial.printf("★ Device count changed: %d -> %d\n", prevCount, foundCount);
    for (int i = 0; i < 3; i++) {
      led(80, 80, 0);  // Yellow flash
      delay(150);
      led(0, 0, 0);
      delay(150);
    }
  }
}
