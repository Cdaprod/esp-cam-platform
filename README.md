<!-- cdaprod:branding:start -->
<p align="center">
  <img src="https://raw.githubusercontent.com/Cdaprod/Cdaprod/main/assets/branding/logo.svg#gh-light-mode-only" alt="Cdaprod/" width="80%">
  <img src="https://raw.githubusercontent.com/Cdaprod/Cdaprod/main/assets/branding/logo-dark.svg#gh-dark-mode-only" alt="Cdaprod/" width="80%">
</p>
<!-- cdaprod:branding:end -->

# ESP Camera Platform

Reusable PlatformIO firmware base for ESP32 camera boards.

The default environment targets the common **AI Thinker ESP32-CAM**. The project is intentionally split into services so new features can be added without turning `main.cpp` into a monolith.

## Included

- ESP32 camera initialization
- JPEG still capture
- MJPEG stream endpoint
- Wi-Fi station mode
- Optional fallback access point
- JSON device/status API
- Reboot endpoint
- LED/flash-light control endpoint
- Modular feature interface
- Central application composition root
- PlatformIO environments
- Makefile workflow
- `secrets.example.h` configuration template

## First setup

```bash
cp include/secrets.example.h include/secrets.h
```

Edit:

```cpp
#define WIFI_SSID "your-network"
#define WIFI_PASSWORD "your-password"
```

Then:

```bash
make ports
make flash PORT=/dev/cu.usbserial-XXXX
make monitor PORT=/dev/cu.usbserial-XXXX
```

For many ESP32-CAM boards you must put **GPIO0 to GND while resetting/powering on** to enter flashing mode. Remove GPIO0 from GND and reset after flashing.

## Default HTTP endpoints

| Endpoint | Purpose |
|---|---|
| `/` | Minimal camera UI |
| `/api/status` | Device/camera/Wi-Fi JSON |
| `/capture` | JPEG snapshot |
| `/stream` | MJPEG stream |
| `/api/light?on=1` | Flash LED on |
| `/api/light?on=0` | Flash LED off |
| `/api/reboot` | Reboot device |

After Wi-Fi connects, open the IP printed in the serial log.

## Add functionality

Create a service or feature under:

```text
include/features/
src/features/
```

Implement:

```cpp
class Feature {
public:
    void begin();
    void loop();
};
```

Register it in `App.cpp`.

That keeps hardware, networking, HTTP, camera code, and optional features separated.

## Repository layout

```text
esp-cam-platform/
├── include/
│   ├── App.h
│   ├── CameraPins.h
│   ├── Config.h
│   ├── features/
│   │   └── Feature.h
│   ├── services/
│   │   ├── CameraService.h
│   │   ├── HttpService.h
│   │   └── NetworkService.h
│   └── secrets.example.h
├── src/
│   ├── App.cpp
│   ├── main.cpp
│   ├── features/
│   │   └── Feature.cpp
│   └── services/
│       ├── CameraService.cpp
│       ├── HttpService.cpp
│       └── NetworkService.cpp
├── .gitignore
├── Makefile
├── platformio.ini
└── README.md
```

## Extension ideas

The architecture is ready for things such as:

- motion detection
- PIR input
- SD-card recording
- periodic snapshots
- webhooks
- MQTT
- NTP timestamps
- OTA updates
- authenticated API
- Home Assistant
- image upload to your own API/object-storage stack
- deep sleep / battery mode
- physical buttons
- sensors
- servo pan/tilt
- local configuration portal

## Notes

The ESP32-CAM is resource-constrained. Prefer JPEG capture and streaming over keeping large RGB frame buffers in RAM.

If PSRAM is detected, this project automatically uses a higher frame-buffer count.
