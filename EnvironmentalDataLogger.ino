/*
 * ============================================================
 *  ENVIRONMENTAL DATA LOGGER
 *  Author  : Utkarsh
 *  Hardware: Arduino Uno + DHT11 Sensor
 *  Version : 1.0.0
 * ============================================================
 *
 *  DESCRIPTION:
 *  Continuously reads temperature and humidity from a DHT11
 *  sensor and logs timestamped readings to the Serial Monitor.
 *  Triggers threshold alerts when values exceed safe limits —
 *  mirroring real-world remote field monitoring systems used
 *  in oilfield, environmental, and industrial survey operations.
 *
 *  WIRING:
 *  DHT11 VCC  -> Arduino 5V
 *  DHT11 GND  -> Arduino GND
 *  DHT11 DATA -> Arduino Pin 2
 *
 *  LIBRARIES REQUIRED:
 *  - DHT sensor library by Adafruit
 *  - Adafruit Unified Sensor
 *  Install via: Sketch -> Include Library -> Manage Libraries
 * ============================================================
 */

#include <DHT.h>

// ── Pin Configuration ────────────────────────────────────────
#define DHT_PIN        2        // Data pin connected to DHT11
#define DHT_TYPE       DHT11   // Sensor type

// ── Alert Thresholds ─────────────────────────────────────────
#define TEMP_HIGH      40.0    // °C — high temperature alert
#define TEMP_LOW       5.0     // °C — low temperature alert
#define HUMIDITY_HIGH  80.0    // %  — high humidity alert
#define HUMIDITY_LOW   20.0    // %  — low humidity alert

// ── Logging Interval ─────────────────────────────────────────
#define LOG_INTERVAL_MS  2000  // Log every 2 seconds

// ── Global Objects ───────────────────────────────────────────
DHT dht(DHT_PIN, DHT_TYPE);

// ── State ────────────────────────────────────────────────────
unsigned long lastLogTime    = 0;
unsigned long sessionStart   = 0;
uint32_t      readingCount   = 0;
float         maxTemp        = -999.0;
float         minTemp        =  999.0;
float         maxHumidity    = -999.0;
float         minHumidity    =  999.0;

// ─────────────────────────────────────────────────────────────
//  SETUP
// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  while (!Serial) { ; }   // Wait for Serial on boards that need it

  dht.begin();
  sessionStart = millis();

  printBanner();
  printHeader();
}

// ─────────────────────────────────────────────────────────────
//  MAIN LOOP
// ─────────────────────────────────────────────────────────────
void loop() {
  unsigned long now = millis();

  if (now - lastLogTime >= LOG_INTERVAL_MS) {
    lastLogTime = now;

    float humidity    = dht.readHumidity();
    float temperature = dht.readTemperature();   // Celsius

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println(F("[ERROR] Failed to read from DHT11 sensor. Check wiring."));
      return;
    }

    readingCount++;
    updateStats(temperature, humidity);

    float heatIndex = dht.computeHeatIndex(temperature, humidity, false);
    unsigned long elapsed = (now - sessionStart) / 1000UL;  // seconds

    printReading(elapsed, temperature, humidity, heatIndex);
    checkAlerts(temperature, humidity);

    // Print session summary every 10 readings
    if (readingCount % 10 == 0) {
      printSummary();
    }
  }
}

// ─────────────────────────────────────────────────────────────
//  FUNCTIONS
// ─────────────────────────────────────────────────────────────

/*
 * Prints a formatted data row to Serial Monitor.
 * Format: [timestamp] | Temp | Humidity | Heat Index | Status
 */
void printReading(unsigned long elapsedSec,
                  float temp, float hum, float heatIndex) {

  // Build timestamp string  HH:MM:SS
  unsigned long h = elapsedSec / 3600;
  unsigned long m = (elapsedSec % 3600) / 60;
  unsigned long s = elapsedSec % 60;

  char timestamp[12];
  snprintf(timestamp, sizeof(timestamp), "%02lu:%02lu:%02lu", h, m, s);

  // Determine status
  const char* status = "NORMAL";
  if (temp >= TEMP_HIGH || temp <= TEMP_LOW ||
      hum  >= HUMIDITY_HIGH || hum <= HUMIDITY_LOW) {
    status = "** ALERT **";
  }

  // Print formatted row
  Serial.print(F("["));
  Serial.print(timestamp);
  Serial.print(F("] "));

  Serial.print(F("Temp: "));
  Serial.print(temp, 1);
  Serial.print(F(" C  |  Humidity: "));
  Serial.print(hum, 1);
  Serial.print(F(" %  |  HeatIdx: "));
  Serial.print(heatIndex, 1);
  Serial.print(F(" C  |  "));
  Serial.print(status);
  Serial.print(F("  |  Reading #"));
  Serial.println(readingCount);
}

/*
 * Checks sensor values against thresholds and prints
 * specific alert messages when limits are exceeded.
 */
void checkAlerts(float temp, float hum) {
  if (temp >= TEMP_HIGH) {
    Serial.print(F("  [ALERT] High temperature: "));
    Serial.print(temp, 1);
    Serial.println(F(" C — exceeds safe limit!"));
  }
  if (temp <= TEMP_LOW) {
    Serial.print(F("  [ALERT] Low temperature: "));
    Serial.print(temp, 1);
    Serial.println(F(" C — below safe limit!"));
  }
  if (hum >= HUMIDITY_HIGH) {
    Serial.print(F("  [ALERT] High humidity: "));
    Serial.print(hum, 1);
    Serial.println(F(" % — condensation risk!"));
  }
  if (hum <= HUMIDITY_LOW) {
    Serial.print(F("  [ALERT] Low humidity: "));
    Serial.print(hum, 1);
    Serial.println(F(" % — dry conditions!"));
  }
}

/*
 * Updates session min/max statistics.
 */
void updateStats(float temp, float hum) {
  if (temp > maxTemp)    maxTemp    = temp;
  if (temp < minTemp)    minTemp    = temp;
  if (hum  > maxHumidity) maxHumidity = hum;
  if (hum  < minHumidity) minHumidity = hum;
}

/*
 * Prints a session statistics summary.
 */
void printSummary() {
  Serial.println(F(""));
  Serial.println(F("  ┌─────────────────────────────────────┐"));
  Serial.println(F("  │         SESSION SUMMARY              │"));
  Serial.print  (F("  │  Readings taken : "));
  Serial.println(readingCount);
  Serial.print  (F("  │  Temp  max/min  : "));
  Serial.print(maxTemp, 1);
  Serial.print(F(" C / "));
  Serial.print(minTemp, 1);
  Serial.println(F(" C"));
  Serial.print  (F("  │  Humid max/min  : "));
  Serial.print(maxHumidity, 1);
  Serial.print(F(" % / "));
  Serial.print(minHumidity, 1);
  Serial.println(F(" %"));
  Serial.println(F("  └─────────────────────────────────────┘"));
  Serial.println(F(""));
}

/*
 * Prints column header for the data table.
 */
void printHeader() {
  Serial.println(F(""));
  Serial.println(F("  [TIME]     Temp        Humidity    HeatIndex   Status          Reading"));
  Serial.println(F("  ─────────────────────────────────────────────────────────────────────"));
}

/*
 * Prints startup banner with config details.
 */
void printBanner() {
  Serial.println(F(""));
  Serial.println(F("  ╔══════════════════════════════════════╗"));
  Serial.println(F("  ║    ENVIRONMENTAL DATA LOGGER v1.0    ║"));
  Serial.println(F("  ║    Arduino Uno + DHT11 Sensor        ║"));
  Serial.println(F("  ╚══════════════════════════════════════╝"));
  Serial.print  (F("  Log interval   : "));
  Serial.print  (LOG_INTERVAL_MS / 1000);
  Serial.println(F(" seconds"));
  Serial.print  (F("  Temp  thresholds: "));
  Serial.print  (TEMP_LOW, 1);
  Serial.print  (F(" C  /  "));
  Serial.print  (TEMP_HIGH, 1);
  Serial.println(F(" C"));
  Serial.print  (F("  Humid thresholds: "));
  Serial.print  (HUMIDITY_LOW, 1);
  Serial.print  (F(" %  /  "));
  Serial.print  (HUMIDITY_HIGH, 1);
  Serial.println(F(" %"));
  Serial.println(F("  ──────────────────────────────────────"));
  Serial.println(F("  Initialising sensor..."));
  delay(2000);
  Serial.println(F("  Sensor ready. Logging started."));
}
