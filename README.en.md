# EVBoard AirRadar

A three-mode ham radio and aviation display for the ESP32-S3-LCD-EV-Board: live aircraft radar, APRS map and BrandMeister DMR monitor. A single Arduino sketch; no PC or extra server needed.

[Türkçe](README.md) · [Changelog](CHANGELOG.md)

## Screenshots

<table>
  <tr>
    <td align="center"><img src="docs/img/radar.png" width="250" alt="Radar"><br>Radar</td>
    <td align="center"><img src="docs/img/aircraft-detail.png" width="250" alt="Aircraft details"><br>Aircraft details</td>
    <td align="center"><img src="docs/img/aircraft-list.png" width="250" alt="Aircraft list"><br>Aircraft list</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/aprs-station-list.png" width="250" alt="APRS station list"><br>APRS station list</td>
    <td align="center"><img src="docs/img/aprs-weather-station.png" width="250" alt="Weather station"><br>Weather station</td>
    <td align="center"><img src="docs/img/aprs-messages.png" width="250" alt="APRS messages"><br>APRS messages</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/dmr-monitor.png" width="250" alt="DMR monitor"><br>DMR monitor</td>
    <td align="center"><img src="docs/img/aprs-beacon.png" width="250" alt="Beacon settings"><br>Beacon settings</td>
    <td align="center"><img src="docs/img/mode-page.png" width="250" alt="Mode selection"><br>Mode selection</td>
  </tr>
  <tr>
    <td align="center"><img src="docs/img/radar-settings.png" width="250" alt="Radar settings"><br>Radar settings</td>
    <td align="center"><img src="docs/img/aprs-settings.png" width="250" alt="APRS settings"><br>APRS settings</td>
    <td align="center"><img src="docs/img/wifi-keyboard.png" width="250" alt="On-screen keyboard"><br>On-screen keyboard</td>
  </tr>
</table>

These images come from the host simulation: the same drawing code as on the device, run with sample data. The callsigns and messages shown are test data. There is no image of the APRS map screen here, because the simulation does not use real map tiles.

## What it does

**Aircraft radar**
- Shows aircraft around a location of your choice on a radar screen with a rotating sweep.
- Merges data from two volunteer ADS-B networks (adsb.fi and adsb.lol).
- Tap an aircraft for details: type, registration, altitude, speed, track, squawk, wind and route.
- Trails, smooth motion between updates, and aircraft that drop out of the data are kept for 90 seconds at an estimated position.
- Aircraft list sorted by distance.

**APRS**
- Nearby APRS stations on an OpenStreetMap map (live, via APRS-IS).
- Station details: last heard, distance, speed, comment; for weather stations temperature, wind, humidity, pressure.
- Station list sorted by distance or by last heard.
- Optional position beacon and status text. Off by default.
- Messaging: send, receive, acknowledgements and retries.

**DMR monitor**
- Shows who is talking right now, and who talked recently, on the BrandMeister talkgroups you choose.
- No audio (see "Known limits").

**General**
- Everything is set up on the touch screen: WiFi network and password, location, units, screen rotation.
- Settings are stored on the device.

## Hardware

| Part | Status |
|---|---|
| ESP32-S3-LCD-EV-Board, main board v1.4 or v1.5 | Required |
| SUB2 display board (480×480, touch) | All features |
| SUB3 display board (800×480) | Radar screen only; no touch features, not tested on hardware |
| Speaker | Not needed |

Board revision and display type are detected at start-up.

## Installation

### 1. Arduino IDE

- **ESP32 board package** (Espressif). Compiled with 3.x and 4.0.0.
- **Libraries** (from the Library Manager):
  - LovyanGFX (lovyan03)
  - ArduinoJson (Benoit Blanchon)

### 2. Folder layout

Arduino needs the sketch in a folder with the same name:

```
EVBoard_AirRadar/
└── EVBoard_AirRadar.ino
```

### 3. Tools menu

| Setting | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| PSRAM | OPI PSRAM |
| Flash Mode | QIO 80MHz |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
| USB CDC On Boot | Disabled |

If "ESP32 Dev Module" is selected the build stops with a `Bus_RGB` error; pick the S3 board. The partition scheme matters because map tiles are cached in the FATFS partition.

### 4. Upload

Connect the board through its UART port and upload. On first start the screen lists WiFi networks; pick yours and type the password on the on-screen keyboard.

## Usage

| Action | How |
|---|---|
| Change mode | MENU > CHANGE MODE |
| Settings | MENU > SETTINGS (shows the settings of the current mode) |
| Back to the main screen | Short press on BOOT |
| Touch test | Hold BOOT for 1.5 seconds |

**Radar:** tap an aircraft for details, tap an empty spot for the list. Location, range, units, label persistence, trails and motion are under SETTINGS.

**APRS:** enter your callsign under SETTINGS > CALLSIGN; the device then connects to APRS-IS. Stations appear as they transmit, so the map starts empty. `-` and `+` change the zoom. At the bottom right, LIST opens the station list and the envelope opens the messages. The beacon is under SETTINGS > BEACON.

**DMR:** use GROUPS to choose what to follow: talkgroups starting with 286 (Turkey) and up to five talkgroup numbers.

## Data sources

This project uses data from the services below. Each has its own terms; following them while using the device is your responsibility.

| Source | Used for | Note |
|---|---|---|
| [adsb.fi](https://adsb.fi) | Aircraft positions | Personal, non-commercial use; attribution required |
| [adsb.lol](https://adsb.lol) | Aircraft positions | |
| [adsbdb.com](https://www.adsbdb.com) | Routes and aircraft types | Volunteer-maintained database; not always correct |
| [OpenStreetMap](https://www.openstreetmap.org/copyright) | Map tiles | © OpenStreetMap contributors. Tiles are downloaded once and cached on the device |
| APRS-IS | APRS stations and messages | For licensed amateurs |
| BrandMeister | DMR activity | Undocumented interface; this mode stops working if it changes |

## Security and privacy

- **Use only your own callsign.** The APRS-IS passcode is computed from the callsign, so the device can transmit under any callsign typed into it. The licence holder is responsible.
- **Beaconing is public and archived.** It is off by default; when on, the position is sent with 1–2 km of ambiguity.
- **Passwords are stored on the device unencrypted** (the WiFi password and, if entered, the BrandMeister hotspot password).
- **Server certificates are not verified** on encrypted connections.

## Known limits

- **Coverage depends on volunteer receivers.** An aircraft or station visible on commercial services may not appear here.
- **Route information can be wrong.** Records that contradict the aircraft's position and heading are hidden, but a wrong record that looks plausible can still be shown.
- **DMR audio is not played.** The LISTEN button on the DMR screen logs in to BrandMeister with the Open Terminal protocol, but the audio arrives in DMR's own codec (AMBE), which the device cannot decode. The button is left in as experimental.
- **The APRS station list and messages are lost at power-off.**
- **Message text** is limited to 64 characters, ASCII only.
- **DMR mode downloads continuously** (roughly 25 MB per hour).

## How it was tested

The code was tested with scripted scenarios in a host simulation that stands in for the board's hardware and the network services, and compiled with the ESP32-S3 toolchain. The APRS packet parser was compared with the open-source `aprslib` library. The radar, APRS and DMR monitor features were confirmed in use on a v1.5 board with the SUB2 display. The SUB3 display was not tested on hardware.

## Acknowledgements

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) and [ArduinoJson](https://arduinojson.org)
- Espressif: board support package and display and audio codec drivers (pin assignments and set-up sequences come from there)
- The volunteers behind adsb.fi, adsb.lol, adsbdb and OpenStreetMap
- APRS-IS server operators
- The BrandMeister team; the `callrec` and `pyspot_rx` projects (the Open Terminal protocol was learned from them)

## License

Not chosen yet. Add a `LICENSE` file to the repository.

73
