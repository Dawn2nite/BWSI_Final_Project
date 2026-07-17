# Kitchen Safety Monitor

This project is an ESP32 Arduino sketch that monitors a stove area with:

- A PIR motion sensor
- An Adafruit MLX90614 infrared temperature sensor
- An LED and buzzer alarm
- Blynk notifications and dashboard updates
- A physical arm/disarm pushbutton

The main sketch is `BWSIFinalprojectmain.ino`.

## Files

- `BWSIFinalprojectmain.ino` - main Arduino sketch with setup, loop, WiFi, Blynk, and system control.
- `BlynkConfig.h` - Blynk template ID, template name, and auth token.
- `Sensors.h` / `Senors.cpp` - PIR and MLX90614 temperature sensor classes.
- `Alarms.h` / `Alarms.cpp` - alarm logic for LED, buzzer, and Blynk event notification.

## Before Uploading

In `BlynkConfig.h`, replace the placeholder values:

```cpp
#define BLYNK_TEMPLATE_ID "PUT YOUR BLYNK TEMPLATE ID"
#define BLYNK_TEMPLATE_NAME "PUT YOUR BLYNK TEMPLATE NAME"
#define BLYNK_AUTH_TOKEN "PUT YOUR BLYNK AUTH TOKEN"
```

In `BWSIFinalprojectmain.ino`, replace the WiFi placeholders:

```cpp
const char* ssid = "PUT WIFI NAME";
const char* password = "PUT WIFI PASSWORD";
```

Install the needed Arduino libraries:

- Blynk
- Adafruit MLX90614
- Adafruit BusIO

Use an ESP32 board in the Arduino IDE.

## Pin Setup

The current pin setup in `BWSIFinalprojectmain.ino` is:

```cpp
const int PIR_PIN = 27;
const int LED_PIN = 2;
const int BUZZER_PIN = 26;
const int BUTTON_PIN = 4;
const int SDA_PIN = 21;
const int SCL_PIN = 22;
```

Connect the MLX90614 sensor to the ESP32 I2C pins:

- SDA to GPIO 21
- SCL to GPIO 22
- VIN to 3.3V or 5V, depending on your breakout board
- GND to GND

The pushbutton uses `INPUT_PULLUP`, so connect one side of the button to `BUTTON_PIN` and the other side to GND.

## Blynk Setup

Create these datastreams in Blynk:

| Virtual Pin | Purpose |
| --- | --- |
| `V0` | PIR motion state |
| `V1` | Stove temperature in Fahrenheit |
| `V2` | Arm/disarm switch |
| `V3` | Text status: `ARMED` or `DISARMED` |
| `V4` | Alarm active state |
| `V5` | Stove temperature in Celsius |

Create a Blynk event with this event code:

```text
stove_alert
```

That event is used when the stove is hot and no motion has been detected for the timeout period.

## How The Main Sketch Works

In `setup()`:

1. Serial output starts.
2. The PIR sensor, temperature sensor, alarm, and pushbutton are initialized.
3. The ESP32 connects to WiFi and Blynk.
4. The PIR sensor gets a 10 second calibration delay.
5. The system starts armed by default.

In `loop()`:

1. `Blynk.run()` keeps the Blynk connection active.
2. `checkPushbutton()` checks whether the physical button was pressed.
3. `pir.update()` reads motion.
4. `stoveTemperature.update()` reads the MLX90614 every 5 seconds.
5. If the system is disarmed or the temperature sensor is not ready, the alarm stays off.
6. If the system is armed and the stove is hot, `stoveAlarm.update()` checks whether the stove has been unattended too long.
7. Blynk virtual pins are updated every second, and also after new temperature readings.

## Alarm Behavior

The alarm only activates when all of these are true:

- The system is armed.
- The temperature sensor is working.
- The stove temperature is at least `STOVE_ON_THRESHOLD_F`.
- No motion has been detected for `NO_MOTION_TIMEOUT`.

Current values:

```cpp
const float STOVE_ON_THRESHOLD_F = 100.0;
const unsigned long NO_MOTION_TIMEOUT = 20000;
```

So by default, the alarm activates if the stove is at least 100 F and no motion is detected for 20 seconds.

When the alarm activates:

- The LED blinks.
- The buzzer sounds.
- Blynk sends the `stove_alert` event.

Motion near the stove stops the alarm and resets the unattended timer.

## Arm And Disarm

The system can be armed or disarmed in two ways:

- Press the physical button on `BUTTON_PIN`.
- Use the Blynk switch connected to `V2`.

When disarmed, the alarm stays off and the unattended timer is reset.

## Upload Steps

1. Open `BWSIFinalprojectmain.ino` in the Arduino IDE.
2. Make sure the other `.h` and `.cpp` files are in the same sketch folder.
3. Fill in `BlynkConfig.h`.
4. Fill in the WiFi name and password in the main sketch.
5. Select the correct ESP32 board and port.
6. Upload the sketch.
7. Open Serial Monitor at `115200` baud.

After upload, watch Serial Monitor for temperature readings, Blynk connection messages, and alarm state messages.
