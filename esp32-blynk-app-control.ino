/*
 * ESP32 Blynk App Control
 * -----------------------
 * Drives an output and reads a sensor straight from the Blynk mobile app -- no
 * custom app development at all. Tap a Button widget on your phone to toggle the
 * onboard LED, and watch a live sensor value (here a potentiometer on an ADC
 * pin) update on a Gauge/Value widget. Blynk handles the cloud, the phone app,
 * and the device link; you just wire virtual pins to hardware. This is the
 * classic first-IoT project in a lot of PH school labs because it turns a bare
 * ESP32 into an app-controlled device in minutes.
 *
 * Required library (install via Library Manager):
 *   - "Blynk" by Volodymyr Shymanskyy
 *
 * Board: any ESP32 dev board (ESP32 core for Arduino installed via Boards Mgr)
 *
 * Virtual pins (set these up as widgets in the Blynk app):
 *   V0  Button  -> toggles the onboard LED (GPIO2)
 *   V1  Gauge   <- shows a potentiometer reading (GPIO34), pushed every 2 s
 *
 * Wiring (the LED is already onboard; the pot is optional):
 *   Potentiometer middle wiper -> ESP32 GPIO34 (ADC1, input-only -- safe w/ WiFi)
 *   Potentiometer outer legs    -> 3V3 and GND
 *
 * Setup:
 *   1. Create a Template + Device in the Blynk.Console (https://blynk.cloud) and
 *      add a Button datastream on V0 and a Gauge datastream on V1.
 *   2. Copy config.h.example to config.h; paste in the Template ID, Template
 *      Name, and Auth Token from the device's Device Info tab, plus your WiFi.
 *   3. Flash. Open Serial Monitor at 115200, then open the Blynk app.
 *
 * (c) 2026 Fluidwire. Released under the MIT License.
 * https://github.com/fluidwire
 */

// config.h defines BLYNK_TEMPLATE_ID / _NAME / AUTH_TOKEN, which must exist
// BEFORE the Blynk header is pulled in -- so it is included first.
#include "config.h"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#define LED_PIN 2    // onboard LED on most ESP32 dev boards
#define POT_PIN 34   // ADC1, input-only pin -- reads fine while WiFi is on

BlynkTimer timer;

// The app writes to virtual pin V0 (a Button widget) -> drive the LED.
BLYNK_WRITE(V0) {
  int on = param.asInt();
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  Serial.printf("App -> LED %s\n", on ? "ON" : "OFF");
}

// On (re)connect, ask the server for the current widget states so the LED
// matches whatever the app last showed.
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0);
}

// Push a fresh sensor reading up to the app on V1 every 2 seconds.
void pushSensor() {
  int raw = analogRead(POT_PIN);
  Blynk.virtualWrite(V1, raw);
  Serial.printf("Sensor -> V1 = %d\n", raw);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.printf("Connecting to Blynk over WiFi '%s'...\n", WIFI_SSID);
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);

  timer.setInterval(2000L, pushSensor);
  Serial.println("Ready. Open the Blynk app to control this device.");
}

void loop() {
  Blynk.run();   // keeps the cloud connection alive + dispatches V0 writes
  timer.run();   // fires pushSensor() on schedule
}
