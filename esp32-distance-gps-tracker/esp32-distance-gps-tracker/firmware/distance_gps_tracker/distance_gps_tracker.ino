/*
  ESP32 Distance Meter + GPS Tracker
  - HC-SR04 ultrasonic sensor measures distance
  - 16x2 LCD (HD44780, 4-bit parallel) shows distance and object status
  - NEO-6M GPS module provides location (printed to Serial Monitor,
    optionally shown on the LCD)

  Library needed: TinyGPSPlus (Arduino Library Manager)
  Match the pin numbers below to your wiring.
*/

#include <LiquidCrystal.h>
#include <TinyGPSPlus.h>

// ---------- PIN CONFIG ----------
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;    // use a voltage divider (5V echo -> 3.3V)

const int GPS_RX_PIN = 16;  // ESP32 RX2  <- NEO-6M TX
const int GPS_TX_PIN = 17;  // ESP32 TX2  -> NEO-6M RX
const long GPS_BAUD  = 9600;

// LiquidCrystal(rs, enable, d4, d5, d6, d7)
LiquidCrystal lcd(14, 27, 26, 25, 33, 32);

// ---------- SETTINGS ----------
const int  DETECT_THRESHOLD_CM = 10;    // closer than this = object detected
const int  MAX_DISTANCE_CM     = 400;
const int  SAMPLES             = 3;
const unsigned long UPDATE_MS  = 200;   // LCD / distance refresh
const unsigned long SERIAL_MS  = 1000;  // serial report interval
const bool SHOW_GPS_ON_LCD     = false; // true = LCD alternates distance / GPS
const unsigned long PAGE_MS    = 3000;  // page switch time when above is true

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

// Feed the GPS parser; call often
void feedGPS() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());
}

// Returns distance in cm, or -1 if no echo
float readDistanceCm() {
  float total = 0;
  int valid = 0;

  for (int i = 0; i < SAMPLES; i++) {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30 ms timeout
    if (duration > 0) {
      float cm = duration * 0.0343f / 2.0f;
      if (cm <= MAX_DISTANCE_CM) {
        total += cm;
        valid++;
      }
    }
    feedGPS();
    delay(10);
  }
  return valid ? total / valid : -1;
}

void printLine(int row, const String &text) {
  String padded = text;
  while (padded.length() < 16) padded += ' ';
  lcd.setCursor(0, row);
  lcd.print(padded.substring(0, 16));
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  lcd.begin(16, 2);
  printLine(0, "Distance + GPS");
  printLine(1, "Starting...");
  delay(1000);
  lcd.clear();
}

void loop() {
  static unsigned long lastUpdate = 0, lastSerial = 0;
  static float distance = -1;

  feedGPS();
  unsigned long now = millis();

  if (now - lastUpdate >= UPDATE_MS) {
    lastUpdate = now;
    distance = readDistanceCm();

    bool showGpsPage = SHOW_GPS_ON_LCD && ((now / PAGE_MS) % 2 == 1);
    if (showGpsPage) {
      if (gps.location.isValid()) {
        printLine(0, "Lat: " + String(gps.location.lat(), 5));
        printLine(1, "Lon: " + String(gps.location.lng(), 5));
      } else {
        printLine(0, "GPS: searching");
        printLine(1, "Sats: " + String(gps.satellites.value()));
      }
    } else if (distance < 0) {
      printLine(0, "Dist: -- cm");
      printLine(1, "No echo");
    } else {
      printLine(0, "Dist: " + String((int)round(distance)) + " cm");
      printLine(1, distance < DETECT_THRESHOLD_CM ? "Object detected" : "No object");
    }
  }

  if (now - lastSerial >= SERIAL_MS) {
    lastSerial = now;
    if (distance < 0) Serial.print("Distance: no echo");
    else Serial.printf("Distance: %.1f cm", distance);

    if (gps.location.isValid()) {
      Serial.printf(" | Lat: %.6f Lon: %.6f | Sats: %d\n",
                    gps.location.lat(), gps.location.lng(),
                    gps.satellites.value());
    } else {
      Serial.printf(" | GPS: searching (Sats: %d)\n", gps.satellites.value());
    }
  }
}
