# ESP32 Distance Meter and GPS Tracker

An ESP32 project that combines an HC-SR04 ultrasonic sensor, a 16x2 LCD and a NEO-6M GPS module. The LCD shows live distance and object status, while the GPS provides location tracking (latitude, longitude, satellites) over serial.

![Live demo](images/demo.gif)

[Watch the full demo video](media/demo.mp4)

## Features
- Real-time distance in centimetres on a 16x2 LCD
- Object / no-object status from an adjustable threshold
- GPS location tracking with a NEO-6M (latitude, longitude, satellite count)
- Averaged ultrasonic readings for stable output
- Optional GPS page on the LCD (set `SHOW_GPS_ON_LCD = true`)
- Serial monitor report combining distance and location

## Hardware
| Component | Details |
|---|---|
| Microcontroller | ESP32 DevKit |
| Distance sensor | HC-SR04 ultrasonic sensor |
| GPS | u-blox NEO-6M GPS module |
| Display | 16x2 LCD (HD44780, 4-bit parallel) |
| Extras | Breadboard, jumper wires, 10k potentiometer (LCD contrast), USB cable |

<p>
  <img src="images/hardware-setup.jpg" width="300" alt="Hardware setup">
  <img src="images/lcd-reading.jpg" width="300" alt="LCD showing distance">
</p>

## Wiring
| Part | Pin | ESP32 |
|---|---|---|
| HC-SR04 | VCC | 5V (VIN) |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | GPIO5 |
| HC-SR04 | ECHO | GPIO18 (through a voltage divider) |
| NEO-6M | VCC | 3.3V |
| NEO-6M | GND | GND |
| NEO-6M | TX | GPIO16 (RX2) |
| NEO-6M | RX | GPIO17 (TX2) |
| LCD | VSS, RW, K | GND |
| LCD | VDD, A | 5V (VIN) |
| LCD | V0 | Potentiometer middle pin (contrast) |
| LCD | RS | GPIO14 |
| LCD | E | GPIO27 |
| LCD | D4 / D5 / D6 / D7 | GPIO26 / GPIO25 / GPIO33 / GPIO32 |

> **Important:** the HC-SR04 ECHO pin outputs 5V but ESP32 pins are 3.3V. Use a voltage divider (for example 1k and 2k resistors) on ECHO.
>
> Edit the pin numbers at the top of `firmware/distance_gps_tracker/distance_gps_tracker.ino` if your wiring is different.

## Software
- Arduino IDE (with the ESP32 board package) or PlatformIO
- Libraries: `LiquidCrystal` (included) and **TinyGPSPlus** (install from Library Manager)

## Setup
1. Install the ESP32 board package in Arduino IDE (Boards Manager, search "esp32").
2. Install **TinyGPSPlus** from Sketch > Include Library > Manage Libraries.
3. Open `firmware/distance_gps_tracker/distance_gps_tracker.ino`.
4. Select **ESP32 Dev Module** and your port, then click **Upload**.
5. Open the Serial Monitor at 115200 baud.

Example output:
```
Distance: 12.4 cm | Lat: 6.524379 Lon: 3.379206 | Sats: 7
```

## How It Works
1. The ESP32 pulses TRIG; the HC-SR04 returns an echo whose duration gives the distance: `distance = time x 0.0343 / 2` (cm).
2. Three readings are averaged and shown on the LCD, with "Object detected" below `DETECT_THRESHOLD_CM`.
3. The NEO-6M streams NMEA data over UART2, which TinyGPSPlus decodes into coordinates and satellite count.
4. Distance and location are reported together on the serial monitor every second.

## Configuration
| Setting | Default | Purpose |
|---|---|---|
| `DETECT_THRESHOLD_CM` | 10 | Distance that counts as an object |
| `SAMPLES` | 3 | Readings averaged per update |
| `SHOW_GPS_ON_LCD` | false | Alternate the LCD between distance and GPS |
| `GPS_BAUD` | 9600 | NEO-6M default baud rate |

## Troubleshooting
- **GPS never gets a fix:** take the module outdoors or near a window with a clear sky view. A first fix can take several minutes (cold start).
- **No GPS data at all:** check that GPS TX goes to GPIO16 and GPS RX to GPIO17, and that the baud rate is 9600.
- **LCD is blank or shows boxes:** adjust the contrast potentiometer on V0.
- **Always shows "No echo":** check TRIG/ECHO wiring and that the sensor has 5V.

## Future Improvements
- Log GPS coordinates to an SD card
- Show the location on a map through a web dashboard over Wi-Fi
- Geofence alerts by SMS or email
- Buzzer alert when an object is close

## Author
**Yusuff Abdulazeez**
[LinkedIn](https://linkedin.com/in/yusuff-abdulazeez) | abdulazeezyusuf299@gmail.com

## License
MIT
