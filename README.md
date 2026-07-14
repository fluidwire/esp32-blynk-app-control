# ESP32-BLYNK-APP-CONTROL — drive outputs and read sensors from the Blynk mobile app

IoT example by [Fluidwire](https://fluidwire.com/).

## What it does

Turns a bare ESP32 into an app-controlled device with essentially no app
development. Using the free [Blynk](https://blynk.io/) platform, you tap a Button
widget on your phone to toggle the board's onboard LED, and a Gauge widget shows
a live sensor value (a potentiometer here) that the device pushes up every two
seconds. Blynk provides the mobile app, the cloud link, and the device library;
your firmware just maps *virtual pins* to real hardware. It's the classic
first-IoT project — the fastest way to see a phone control a microcontroller —
and a common starting point in Philippine school and hobby labs.

## Required hardware

- An ESP32 dev board (any variant with WiFi; most have an onboard LED on GPIO2)
- A potentiometer (optional — just for the live sensor demo)
- Jumper wires
- The **Blynk IoT** app on Android or iOS, and a free Blynk.Console account

## Required libraries

Install via the Arduino IDE Library Manager:

- **Blynk** by Volodymyr Shymanskyy

`WiFi.h` ships with the ESP32 Arduino core, so no extra install is needed for it.

## Wiring / setup

The LED is already on the board, so no wiring is needed to see the app control
something. To feed the Gauge with a real reading, add a potentiometer:

| Potentiometer | ESP32              |
|---------------|--------------------|
| Wiper (middle)| GPIO34 (ADC1, input-only) |
| One outer leg | 3V3                |
| Other outer leg | GND              |

GPIO34 is input-only and lives on ADC1, so it reads cleanly while WiFi is
active (ADC2 pins do not).

Then:

1. In the [Blynk.Console](https://blynk.cloud), create a **Template**, add a
   **Datastream** on virtual pin **V0** (a switch/integer) and another on **V1**
   (an integer, range 0–4095), and add a **Device** from that template.
2. Open the device's **Device Info** tab and copy the **Template ID**, **Template
   Name**, and **Auth Token**.
3. Copy `config.h.example` to `config.h` and paste in those three values plus
   your WiFi credentials.
4. In the mobile app, add a **Button** widget bound to V0 and a **Gauge** (or
   Value) widget bound to V1.
5. Flash the board and open the Serial Monitor at **115200** baud.

## Expected serial output

```
Connecting to Blynk over WiFi 'your-wifi-ssid'...
[45] Connecting to your-wifi-ssid
[2648] Connected to WiFi
[2648] IP: 192.168.1.42
[3010] Ready (ping: 24ms).
Ready. Open the Blynk app to control this device.
Sensor -> V1 = 1873
App -> LED ON
Sensor -> V1 = 1902
App -> LED OFF
```

## Troubleshooting

- **`Invalid auth token` in the serial log.** The `BLYNK_AUTH_TOKEN` in
  `config.h` doesn't match the device in the console. Copy it again from the
  Device Info tab — it's per-device, not per-account.
- **Compiler warns about a missing Template ID.** `BLYNK_TEMPLATE_ID` and
  `BLYNK_TEMPLATE_NAME` must be defined *before* the Blynk header. They live in
  `config.h`, which the sketch includes first — don't reorder those includes.
- **Connects to WiFi but never to Blynk.** Some networks block the Blynk cloud
  port (TCP 80/443). Try a phone hotspot to confirm, and check your region's
  server in the console.
- **Gauge stays at 0.** With no potentiometer wired, GPIO34 floats. That's
  expected — wire the pot, or point V1 at any other sensor value you like.
- **LED logic looks inverted.** A few boards wire the onboard LED active-low.
  If ON/OFF are swapped, flip the `HIGH`/`LOW` in the `BLYNK_WRITE(V0)` handler.

## Security note

Your **Auth Token** is a device password — anyone who has it can control this
device through Blynk. Keep it in `config.h`, which is git-ignored, and never
commit it or paste it into a public issue. The same goes for your WiFi
credentials. Blynk's device connection is TLS-encrypted by default, so traffic
to the cloud isn't sent in the clear — but the token itself is the thing to
guard. If a token leaks, delete and recreate the device in the console to
rotate it.

## License

MIT — see [LICENSE](LICENSE). Use it, fork it, ship it.

## Got stuck?

We build IoT and embedded hardware for a living. If you're prototyping something
and hit a wall, reach out at [fluidwire.com](https://fluidwire.com/).
