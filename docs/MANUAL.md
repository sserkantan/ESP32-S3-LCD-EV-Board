# User manual

For EVBoard AirRadar v5.19.1. Button and row names are written as they appear on the screen.

[Home](../README.en.md) · [Türkçe kılavuz](KULLANIM.md) · [Changelog](../CHANGELOG.md)

> Apart from the APRS map, the screenshots come from a PC simulation: the same drawing code as on the device, run with sample data. The callsigns, messages, conversations and satellite times shown are test data. The APRS map was photographed on the board's screen (the simulation does not download real map tiles).

## Contents

1. [First start](#1-first-start)
2. [Start screen (HOME)](#2-start-screen-home)
3. [Common settings](#3-common-settings)
4. [Aircraft radar](#4-aircraft-radar)
5. [APRS map](#5-aprs-map)
6. [APRS messages](#6-aprs-messages)
7. [DMR monitor](#7-dmr-monitor)
8. [Satellites](#8-satellites)
   - [MESH (Meshtastic)](#8b-mesh-meshtastic)
9. [HAM RADIO](#9-ham-radio)
   - [POTA](#9b-pota)
   - [GPS](#9c-gps)
10. [BOOT button](#10-boot-button)
11. [Troubleshooting](#11-troubleshooting)

## 1. First start

On first start the device lists the WiFi networks around it. Tap your network, type the password on the on-screen keyboard and press OK. The setting is stored on the device and survives a firmware update.

<table><tr>
<td align="center"><img src="img/manual/wifi-list.png" width="240" alt="WiFi network list"><br>WiFi network list</td>
<td align="center"><img src="img/wifi-keyboard.png" width="240" alt="On-screen keyboard"><br>On-screen keyboard</td>
</tr></table>

Then set these two (both under HOME > SETTINGS):

- **LOCATION:** the name, latitude and longitude of your location. The radar centre, the APRS map, satellite passes and repeater distances are all calculated from it.
- **CALLSIGN:** your callsign. It is needed for APRS and messaging. Enter only your own callsign.

## 2. Start screen (HOME)

The device always starts on the HOME screen. Tapping a tile opens that section. To move from one mode to another, first return here with that mode's MENU > HOME button.

<table><tr>
<td align="center"><img src="img/manual/home.png" width="240" alt="HOME"><br>HOME</td>
</tr></table>

| Tile | Opens |
|---|---|
| RADAR | Aircraft around you |
| APRS | APRS stations on a map, messages |
| DMR | Who is talking on which group on BrandMeister |
| SATELLITES | Amateur satellite passes |
| MESH | Messages and nodes on the Meshtastic network |
| HAM RADIO | Beacons, band plan, repeaters, propagation, tools, logbook, POTA spots, emergency frequencies |
| CLOCK | Station clock: UTC and local time, locator, sunrise and sunset, day/night map (described in the [HAM RADIO section](#clock)) |
| GPS | Position from a GPS module connected to the board (see [GPS](#9c-gps)) |
| SETTINGS | Settings shared by all modes |

The top right corner of the APRS and MESH tiles shows the number of unread messages ("2 NEW"), "ON" while connected in the background, or "SOS" during an emergency alarm.

The bottom lines show WiFi status, date and time, location name, callsign and firmware version.

## 3. Common settings

HOME > SETTINGS.

<table><tr>
<td align="center"><img src="img/manual/common-settings.png" width="240" alt="Common settings"><br>Common settings</td>
<td align="center"><img src="img/manual/factory-reset.png" width="240" alt="Factory reset"><br>FACTORY RESET</td>
</tr></table>

| Row | Description |
|---|---|
| WIFI | Saved networks, adding a network, network options (below) |
| LOCATION | Location name, latitude, longitude |
| CALLSIGN | Callsign (e.g. TA1ABC or TA1ABC-7) |
| UNITS | Distance, altitude and speed units |
| SCREEN & LED | Automatic screen-off, status LED, screen rotation, touch test (below) |
| SOUND | Volume, message tones, key click, quiet hours (below) |
| FACTORY RESET | Erases all settings, WiFi details, messages, the logbook, weather history, the SSTV picture and map storage; asks for confirmation. Back up the logbook (DOWNLOAD ADIF) and the picture from the web panel first |

### WIFI

The device stores up to three networks with their passwords. At start-up and whenever the connection drops it scans and joins the saved network that is in range, so there is no password to type when you move between home and work. Adding a fourth network replaces the one that has gone unused the longest.

<table><tr>
<td align="center"><img src="img/manual/wifi-saved.png" width="240" alt="Saved networks"><br>WIFI</td>
<td align="center"><img src="img/manual/wifi-network.png" width="240" alt="Network options"><br>Network options</td>
</tr></table>

- **Top lines:** connected network, signal, channel, IP address, MAC address and the number of drops since start-up.
- **ADD:** lists the networks nearby. The last row, **HIDDEN NETWORK**, is for typing the name of a network that does not broadcast it.
- **RECONNECT:** scans again and joins the best saved network in range.
- **WEB:** opens the web panel (below).
- **Tapping a saved network** opens its options:

| Row | Description |
|---|---|
| CONNECT NOW | Joins this network now |
| PRIORITY | FIRST: chosen when several saved networks are in range, even if weaker. Only one network can be FIRST |
| DATA SAVER | For metered networks such as a phone hotspot: no new map tiles, DMR paused, radar refreshed three times less often |
| LOCATION HERE | Turning it on ties the current LOCATION setting to this network; each time you join it that location is selected. If you change LOCATION while connected, the network's location follows |
| PASSWORD | Changes the password |
| FORGET NETWORK | Removes the network; a second tap confirms |

- If none of the saved networks is in range, the device keeps looking every 30 seconds.
- Passwords are kept unencrypted in the device's settings storage; someone with the board in hand could read them. FACTORY RESET erases them all.

### WEB SETUP (web panel)

For typing long texts from a phone or computer instead of the on-screen keyboard, and for backing up the settings. It is opened with the **WEB** button on the WIFI page.

<table><tr>
<td align="center"><img src="img/manual/web-setup.png" width="240" alt="WEB SETUP page"><br>The page on the device</td>
<td align="center"><img src="img/manual/web-panel.png" width="200" alt="The panel in a browser"><br>The panel in a browser</td>
</tr></table>

1. On the device tap HOME > SETTINGS > WIFI > WEB. An address and a 6-digit PIN appear.
2. On a phone or computer on the same WiFi network, type that address into a browser and enter the PIN.
3. Make your changes and press **SAVE TO DEVICE**. If one field is invalid nothing is saved and the page says why.

- **Editable:** location, callsign, APRS beacon texts, quick recipients and quick texts, DMR talkgroups, your own repeaters, MESH server / user name / root topic / channel, and the sound settings.
- **LOGBOOK:** add a contact, see the newest ones, **DOWNLOAD ADIF** (all contacts as `evboard-log.adi`), **LAST SSTV PICTURE** (the last SSTV picture, BMP) and **CLEAR LOGBOOK**. These act at once, without SAVE. See the [LOGBOOK section](#logbook).
- **DOWNLOAD BACKUP / RESTORE BACKUP:** downloads the settings as `evboard-backup.json` and restores them from the same file.
- **Passwords** (WiFi, MQTT, DMR) are never shown in the panel, cannot be changed there and are not in the backup; they are entered only on the device's keyboard.
- **Security:** the panel runs only while this page is open and stops when you leave it. The PIN changes every time, and five wrong attempts lock the panel (leave the page and open it again). The connection is plain HTTP; use it only on your own trusted network, not on shared ones.
- While the page is open the other modes are paused and the screen does not turn off.

### SCREEN & LED

<table><tr>
<td align="center"><img src="img/manual/screen-led.png" width="240" alt="Screen and LED settings"><br>SCREEN & LED</td>
</tr></table>

| Row | Description |
|---|---|
| SCREEN OFF AFTER | The screen turns off after this long without a touch: NEVER / 1 / 5 / 15 / 30 min |
| STATUS LED | The on-board LED flashes briefly every 5 seconds: green = running, red = no WiFi |
| MESSAGE LED | The LED blinks while there are unread messages: yellow = APRS, blue = MESH |
| LED BRIGHTNESS | LOW / MEDIUM / HIGH |
| ROTATION | Screen orientation; every tap turns the picture 90 degrees |
| TOUCH TEST | Touch screen test |

- **While the screen is off** the picture is black and drawing stops. Radar and DMR stop fetching data; the APRS and MESH connections (in their own modes, or with STAY CONNECTED on) keep running and messages are collected.
- **To wake it** touch the screen or press BOOT. The screen comes back on the page it left; that first touch does not count as a button press. An armed satellite alarm also wakes the screen.
- The screen does not turn off while the keyboard or the touch test is open.
- The LED works with the screen on too. The blinking stops once you read the message.
- **The backlight of this board cannot be switched off by software.** A turned-off screen glows faintly in the dark and the power saving is limited.

### SOUND

HOME > SETTINGS > SOUND. Needs a speaker on the board's speaker connector. Tapping a row changes the value and plays the new sound once.

<table><tr>
<td align="center"><img src="img/manual/sound.png" width="240" alt="Sound settings"><br>SOUND</td>
</tr></table>

| Row | Description |
|---|---|
| VOLUME | 1 to 6, then MUTED. Applies to all alert sounds on this page. DMR listening keeps its own volume (the - / + buttons on the DMR page) |
| APRS MESSAGE | Tone for a new APRS message: OFF / DOUBLE / SINGLE / TRIPLE |
| MESH MESSAGE | Tone for a new MESH message, chosen separately so the two can be told apart by ear |
| SATELLITE ALARM | Sound of an armed pass alarm: ON / OFF. When off the alarm still wakes the screen |
| EMERGENCY ALARM | APRS and radar (7500/7600/7700) emergency alarm (see the [APRS section](#emergency-alarm)): OFF / ON / ON + QUIET HRS |
| KEY CLICK | A short click on every touch: OFF / ON |
| QUIET HOURS | OFF / 22:00 - 07:00 / 23:00 - 07:00 / 00:00 - 08:00 (local time) |

- **During quiet hours** message tones and the key click are silent; the LED and the counts on the screen keep working. An armed satellite alarm still sounds, because you set it yourself.
- **Emergency alarm at night:** with **ON** it is silent during quiet hours (the screen still turns on, the LED flashes red, SOS is shown); with **ON + QUIET HRS** it sounds at any hour.
- **MUTED** silences everything on this page, the emergency alarm included.
- Message tones are not played in DMR mode. Quiet hours need the clock, so they apply only after the device has got the time from the internet.
- Upgrading from 5.0: a connection set to "ALL MODES + SOUND" keeps its sound (DOUBLE); one set to plain "IN ALL MODES" stays silent (OFF).

## 4. Aircraft radar

Shows the aircraft around the location you chose. The data comes from two volunteer ADS-B networks (adsb.fi and adsb.lol).

<table><tr>
<td align="center"><img src="img/radar.png" width="240" alt="Radar"><br>Radar</td>
<td align="center"><img src="img/aircraft-detail.png" width="240" alt="Aircraft details"><br>Aircraft details</td>
<td align="center"><img src="img/aircraft-list.png" width="240" alt="Aircraft list"><br>Aircraft list</td>
</tr></table>

- **Tapping an aircraft** opens its detail page (type, registration, altitude, speed, track, squawk, route).
- **Tapping an empty spot** opens the aircraft list, sorted by distance.
- **An aircraft that drops out of the data** is shown at its estimated position for 90 seconds.
- **The route** comes from a volunteer-maintained database and can be wrong; a route that does not fit the aircraft's position and heading is not shown.

- **Emergency squawk (version 5.11):** if an aircraft in range transmits 7500 (hijack), 7600 (radio failure) or 7700 (general emergency), the radar draws it in red, writes the code and callsign in the top left corner, sounds an alarm and the LED flashes red. The same aircraft rings once in 30 minutes; the alarm stops when you open the aircraft's page, when it leaves the list, or after 10 minutes. The setting is shared with the APRS emergency alarm: SETTINGS > SOUND > EMERGENCY ALARM.
- **AIRPORT WEATHER (MENU, version 5.11):** first a list of the airports with METAR within 400 km of your location (version 5.12): ICAO code, name, distance, wind, temperature and flight category; the nearest 20, two pages of 10 (**PAGE**). The airport list is refreshed once a day (at once when your location changes), the reports every 10 minutes while the page is open. Tap a row for that airport's details; for an airport not on the list enter its four-letter ICAO code with **CODE** (e.g. EGLL). The details page shows the METAR and TAF (NOAA Aviation Weather Center, aviationweather.gov); there **STATION** enters another code and **BACK** returns to the list. The report is decoded: wind (G = gusts), visibility, weather, clouds, temperature and dew point, QNH, and the flight category at the top right (VFR / MVFR / IFR / LIFR, US limits). The raw TAF is shown below, split at its change groups. Refreshed every 10 minutes while the page is open; **UPDATE** at most once a minute. Not for flight planning.

<table><tr>
<td align="center"><img src="img/manual/radar-menu.png" width="240" alt="Radar menu"><br>MENU</td>
<td align="center"><img src="img/manual/radar-metar-list.png" width="240" alt="Nearby airports"><br>AIRPORT WEATHER</td>
<td align="center"><img src="img/manual/radar-metar.png" width="240" alt="Airport weather"><br>Airport details</td>
<td align="center"><img src="img/manual/radar-settings.png" width="240" alt="Radar settings"><br>RADAR SETTINGS</td>
</tr></table>

| Setting | Description |
|---|---|
| RANGE | Radar range |
| LABELS | How long aircraft labels stay visible |
| TRAILS | Trails behind the aircraft |
| MOTION | Smooth movement between updates |

## 5. APRS map

Shows the APRS stations around you on an OpenStreetMap map. If a callsign is set, the device connects to the APRS-IS network. Stations appear as they transmit; the map starts empty.

| Button | Function |
|---|---|
| HOME | Back to the start screen |
| `-` / `+` | Zoom out / zoom in |
| MENU | APRS menu |
| LIST | Station list |
| Envelope | Messages; turns yellow when there are unread messages |

<img src="img/manual/aprs-map.png" width="240" alt="Map view"><br>Map view. Map: © OpenStreetMap contributors.

- **Tapping a station** opens its details (last heard, distance, speed, comment; for weather stations temperature, wind, humidity, pressure).
- **Weather graph:** a weather station's page has a **GRAPH** button. It shows temperature, pressure and wind (gusts as dots) over the time the device has been listening, up to 24 hours. One point is kept every 10 minutes for up to 8 weather stations, only while APRS is connected (STAY CONNECTED keeps it going in the other modes). Since version 5.17 the history is stored on the device and survives power-off; the last 24 hours are kept. Points are added only while the clock is set (internet or GPS time). The file is written while the screen sleeps, or at least every two hours; up to the last two hours before a power cut can be lost. With fewer than two points the page says "Collecting data".

<img src="img/manual/aprs-wx-graph.png" width="240" alt="Weather graph"><br>Weather graph
- **Map tiles** are downloaded once and stored on the device. When storage fills up, the device makes room by deleting tiles outside your own location and the area you are currently viewing.

<table><tr>
<td align="center"><img src="img/aprs-station-list.png" width="240" alt="Station list"><br>Station list</td>
<td align="center"><img src="img/aprs-weather-station.png" width="240" alt="Weather station"><br>Weather station</td>
<td align="center"><img src="img/manual/aprs-menu.png" width="240" alt="APRS menu"><br>MENU</td>
</tr></table>

### Emergency alarm

If an APRS station sends its position with the Mic-E "Emergency" status (the emergency option on handheld radios), the device raises an alarm: the screen turns on if it was off, the LED flashes red quickly, the speaker plays four tones; **SOS** and the callsign appear on the APRS tile of the home screen and in the top left corner of pages, and the map's status line turns red. Opening that station's page, or 10 minutes passing, silences it; it does not sound again for the same station within half an hour.

<img src="img/manual/aprs-emergency.png" width="240" alt="Station reporting an emergency">

- Only stations in the area covered by the map are heard.
- Packets sent as a test trigger the alarm too. To turn it off, or to choose whether it sounds during quiet hours: HOME > SETTINGS > SOUND > EMERGENCY ALARM.
- This is information only; in a real emergency, notify the proper authorities.

### APRS settings

MENU > APRS SETTINGS.

<table><tr>
<td align="center"><img src="img/manual/aprs-settings.png" width="240" alt="APRS settings"><br>APRS SETTINGS</td>
<td align="center"><img src="img/aprs-beacon.png" width="240" alt="Beacon"><br>BEACON</td>
</tr></table>

| Row | Description |
|---|---|
| BEACON | Position reporting settings (below) |
| MAP BRIGHTNESS | Brightness of the map |
| CALLSIGN LABELS | Callsign next to each station |
| KEEP STATIONS | How long a station that is no longer heard stays on the map |
| CLEAR MESSAGES | Deletes stored messages; a second tap confirms |
| CLEAR MAP CACHE | Deletes only the stored map tiles; the logbook, messages, weather history and SSTV picture are kept (5.18.1). If the storage cannot be opened it shows "STORAGE ERROR" and erases nothing (5.19.1); only FACTORY RESET formats it. Shows how full the storage is; a second tap confirms |
| STAY CONNECTED | Keeps the APRS connection open in other modes (OFF / IN ALL MODES); details in the [MESH section](#8b-mesh-meshtastic) |

### Position reporting (BEACON)

**Off** by default. If you turn it on, your position is sent to the APRS network; this information is public and archived. By default the position is sent with 1–2 km of ambiguity. The page sets the symbol, interval, comment and status text; SEND NOW sends once by hand.

## 6. APRS messages

The envelope icon on the map, or MENU > MESSAGES. The last 35 messages are kept even when the device is switched off.

<table><tr>
<td align="center"><img src="img/manual/aprs-messages.png" width="240" alt="Message list"><br>Message list</td>
<td align="center"><img src="img/manual/aprs-message-view.png" width="240" alt="Message page"><br>Message page</td>
</tr></table>

- **Tapping a message** opens the full text in large type. REPLY writes to that station, DELETE removes the message.
- **Status of an outgoing message:**

| Text | Meaning |
|---|---|
| queued | Waiting, not sent yet |
| sent 2/4, no ack | Sent, waiting for an acknowledgement (four attempts) |
| delivered | The other station confirmed receipt |
| NO ACK | No reply after four attempts |
| REJECTED | The other station rejected it |

"delivered" only appears if the other station is connected to the network at that moment and can receive messages. You cannot send a message to your own callsign.

### New message

After pressing NEW you choose the recipient first, then the text.

<table><tr>
<td align="center"><img src="img/manual/aprs-quick-stations.png" width="240" alt="Quick recipients"><br>1. Recipient</td>
<td align="center"><img src="img/manual/aprs-quick-texts.png" width="240" alt="Quick texts"><br>2. Text</td>
</tr></table>

- **Tapping a saved recipient** selects it. TYPE CALLSIGN lets you type one.
- **Tapping a saved text** opens the keyboard with that text; OK sends it, or edit it first. TYPE TEXT opens an empty keyboard.
- **Tapping an empty row** adds a new recipient or text. **X** deletes the row.
- **Prefix:** a recipient can have a text that is put at the start of every message. For the APRS–WhatsApp gateway (WTSAPP) this has the form `@nickname ` (with a trailing space). See [wtsapp.org](https://wtsapp.org) for how the gateway works.
- A message is at most 64 characters (prefix included) and ASCII only.

## 7. DMR monitor

Shows who is talking right now on the talkgroups you selected on the BrandMeister network, and the most recent calls. With LISTEN the calls are played through the speaker (see below).

<table><tr>
<td align="center"><img src="img/manual/dmr.png" width="240" alt="DMR monitor"><br>DMR monitor</td>
<td align="center"><img src="img/manual/dmr-settings.png" width="240" alt="DMR settings"><br>GROUPS</td>
</tr></table>

- **Top box (version 5.13):** the talkgroup you listen to (e.g. TG 28642) and only who is talking in it: callsign, name, country, how long. If no one is talking, the last talker in that group and the time.
- **List:** the last 35 calls in all watched groups; rows of the listened group are white (yellow while talking), the others green. The CC column is the country, from the country code at the start of the DMR ID.
- **Choosing a group:** tap a row to listen to that row's talkgroup (the choice is stored). Audio always comes from one group, so two groups never mix.
- **Paging:** the **<** and **>** buttons above the list.
- **GROUPS:** which groups appear in the list. With TURKEY (286…) on, every group starting with 286 is watched; up to five more group numbers can be entered.
- **LISTEN** plays the audio of the listened talkgroup through the speaker. The device logs in to BrandMeister with your DMR ID and hotspot password (GROUPS > ACCOUNT); the voice arrives in DMR's own codec (AMBE+2) and is decoded on the device in software. **VOL- / VOL+** set the volume.
- The decoder is open source (OpenDMR / mbelib-neo) and sounds a little more metallic than a radio. The device only listens; it does not transmit.
- At the end of every call the serial monitor shows how long decoding took (`DMR ses: konusma cozuldu ...`); it must stay under 60 ms per packet. If the board is too slow the page says "decoding too slow".

This mode downloads data continuously (about 25 MB per hour).

## 8. Satellites

Shows the passes of eight amateur satellites (ISS, SO-50, AO-91, PO-101, AO-123, CAS-3H, RS-44, FO-29) over your location for the next 48 hours. Orbit data is fetched from CelesTrak every 12 hours and stored on the device; the calculation runs on the device. On first start it can take from a few seconds to half a minute.

<table><tr>
<td align="center"><img src="img/manual/sat-passes.png" width="240" alt="Pass list"><br>Pass list</td>
<td align="center"><img src="img/manual/sat-satellite.png" width="240" alt="Satellite page"><br>Satellite page</td>
<td align="center"><img src="img/manual/sat-pass.png" width="240" alt="Pass page"><br>Pass page</td>
</tr></table>

- **Pass list:** the passes of all satellites in one list, by time. Columns: satellite, day, rise time, maximum elevation, duration, time left. High passes (above 40°) are yellow; these are the easiest with a handheld radio.
- **Tapping a row** opens that satellite's page: listen and send frequencies, tone, where the satellite is now and its next passes.
- **Tapping a pass** opens the pass page.
  - Sky plot: the centre is straight overhead, the outer ring is the horizon, north is up. The filled dot is the rise, the hollow ring the set; during a pass the yellow dot is where the satellite is now.
  - Rise, highest point and set, with times and directions.
  - Frequencies: before the pass, the Doppler-shifted values at rise and at set; during the pass, the frequency to tune right now.
  - ALARM: arms an audible alert on the speaker for that pass (before the rise and at the rise). It is cleared when the device is switched off.

**The DOPPLER button** (on the pass page) opens the step table. Handheld radios tune in 5 kHz steps, so the table lists at what time during the pass the listen and send frequencies move to which step; while the pass is under way the current row is yellow. At the top, the satellite's current direction (AZ, with compass point) and height above the horizon (EL) are shown large; that is where to point the antenna.

<img src="img/manual/sat-doppler.png" width="240" alt="Doppler step table">

The device does not know whether a satellite is switched on at the moment; it only calculates where it is in the sky. Some satellites run on a schedule or only in sunlight; such notes are on the satellite page.

### Satellite settings

MENU > SATELLITE SETTINGS.

<table><tr>
<td align="center"><img src="img/manual/sat-settings.png" width="240" alt="Satellite settings"><br>SATELLITE SETTINGS</td>
<td align="center"><img src="img/manual/sat-pick.png" width="240" alt="Satellite selection"><br>SATELLITES</td>
</tr></table>

| Row | Description |
|---|---|
| LOWEST PASS SHOWN | Passes whose highest point stays below this elevation are not listed (5, 10, 20, 30°) |
| ALARM | How many minutes before the rise the alert sounds (1, 2, 5) |
| SATELLITES | Which satellites to follow. RS-44 and FO-29 need an SSB/CW radio; turn them off if you use an FM handheld |

## 8b. MESH (Meshtastic)

Shows the traffic that Meshtastic nodes forward to an MQTT server and sends messages the same way; no extra hardware is needed. The default server is the TA Mesh community server (mqtt.tamesh.org).

**Setup:** under MENU > MESH SETTINGS, enter the details from the network's membership page in the USER NAME and PASSWORD rows. SERVER, ROOT TOPIC and CHANNEL are pre-filled.

<table><tr>
<td align="center"><img src="img/manual/mesh-messages.png" width="240" alt="Mesh messages"><br>Messages</td>
<td align="center"><img src="img/manual/mesh-nodes.png" width="240" alt="Nodes"><br>NODES</td>
<td align="center"><img src="img/manual/mesh-node.png" width="240" alt="Node details"><br>Node details</td>
</tr><tr>
<td align="center"><img src="img/manual/mesh-map.png" width="240" alt="Node map"><br>MAP (zoomed in)</td>
<td align="center"><img src="img/manual/mesh-settings.png" width="240" alt="Mesh settings"><br>MESH SETTINGS</td>
</tr></table>

- **Main screen:** channel messages, newest first. Each row starts with the short names of the sender and the recipient (ALL: everyone). Tapping a message opens the full text.
- **NODES:** the nodes heard, most recent first. Tapping one opens its details: position, distance from you, locator, battery, temperature, signal at the gateway.
- **Status line at the top:** connection state, packet and node counts. If you see "login refused", check the user name and password.
- **MAP:** nodes that report a position, on a map of Turkey. Tapping the map zooms into that area; tapping a node opens its details, tapping an edge scrolls the map.
- **WRITE TO CHANNEL:** writes a message to the channel (at most 64 characters). **REPLY (DIRECT)** on the message page writes to that node only. Your own messages appear as "ME" in the list.
- **Did it arrive:** a message sent with REPLY (DIRECT) asks the recipient node for an acknowledgement. In the list its status replaces the name: **waiting**, **DELIVERED** (the recipient node confirmed), **NO ACK** (nothing within two minutes), **FAILED** (the network reported an error). The network sends no acknowledgement for messages to the channel (ALL); whether those reached the radio side cannot be seen from the device.

<img src="img/manual/mesh-delivered.png" width="240" alt="Status of a direct message">

- **SHARE POSITION:** under MESH SETTINGS, **OFF** by default. Each tap steps through OFF > APPROX. 3 km > EXACT. When on, the position from the common LOCATION setting is published to the network 30 seconds after connecting and then every 15 minutes. With APPROX. the position is rounded to a grid point about 3 km across. A published position is visible to everyone on the network and to map sites that listen to MQTT; use APPROX. if you do not want to show your home address.
- **Behaviour on the network:** the device acknowledges messages sent directly to you and answers nodes that ask for your name or position (position only while sharing is on). While position sharing is on it also publishes a map report for network maps; on the map the precision is at most about 700 m.
- **STAY CONNECTED:** found separately under MESH SETTINGS and APRS SETTINGS, **OFF** by default. When off, the connection closes as you leave the mode and messages arriving meanwhile are missed. A tap switches between OFF and IN ALL MODES. With **IN ALL MODES** the connection stays open in every mode, DMR included, and while the screen is off; messages are collected, and the APRS beacon and MESH position keep being sent. Only if internal memory runs low in DMR mode is it held back until you leave DMR mode (the serial monitor says so). The sound of a new message is chosen under HOME > SETTINGS > SOUND. When a message arrives, the home screen shows a count such as "2 NEW" on the relevant tile, and other pages show "APRS 2" / "MESH 2" in the top left corner. While connected with no new messages, the home screen shows "ON".

<img src="img/manual/home-new-messages.png" width="240" alt="New message count on the home screen">

- **PACKET LOG:** MENU > PACKET LOG lists the last 60 packets from the network, newest first: sender, recipient, packet type (TEXT, POSITION, NODE INFO, TELEMETRY, ENCRYPTED...) and, where known, the signal at the gateway that heard it (dB). Handy for seeing whether the network is alive.

<img src="img/manual/mesh-packets.png" width="240" alt="Packet log">

- **Messages are kept:** the last 40 messages and 80 nodes are written to the device's file storage and come back after a power cycle. Writing happens while you change pages (at most once a minute); if you stay on one page, the screen is briefly redrawn every 10 minutes to save. Messages from the last few minutes can be lost if power is cut suddenly. FACTORY RESET erases this record too; since 5.18.1 CLEAR MAP CACHE does not.
- **How sending works:** the device appears on the network as a virtual node with your callsign. A message goes to the MQTT server; whether it reaches the radio side depends on a gateway node forwarding it. To send, the channel name (MESH SETTINGS > CHANNEL) must match the network's.
- Only traffic forwarded to MQTT is visible; the content of encrypted channels cannot be read.

## 9. HAM RADIO

HOME > HAM RADIO. Nine tiles: four pages, a tools menu, the logbook, POTA spots, emergency frequencies and DX CLUSTER. The station clock has its own tile on the HOME screen.

<table><tr>
<td align="center"><img src="img/manual/ham-menu.png" width="240" alt="HAM RADIO menu"><br>HAM RADIO</td>
</tr></table>

### CLOCK

Opened with HOME > CLOCK; BACK returns to HOME.

UTC and local time, callsign, Maidenhead locator, sunrise and sunset, and a world map with the day/night line. The yellow dot on the map is where the sun is directly overhead; the plus sign is your location.

### BEACONS

The 18 NCDXF/IARU beacons, each with its distance and bearing from you. Every beacon transmits for 10 seconds in turn on five bands (14.100, 18.110, 21.150, 24.930, 28.200 MHz); those on the air right now are shown on yellow rows with their band. The schedule follows UTC; the device cannot know whether a beacon is actually transmitting.

<table><tr>
<td align="center"><img src="img/manual/ham-clock.png" width="240" alt="Station clock"><br>STATION CLOCK</td>
<td align="center"><img src="img/manual/ham-beacons.png" width="240" alt="Beacons"><br>BEACONS</td>
</tr></table>

### BAND PLAN

Plans for 15 bands:

- **2200 m – 10 m and 6 m:** the IARU Region 1 plan. Sources: IARU R1 HF Band Plan (2020) and IARU R1 VHF Handbook v10.03 (50 MHz). These are recommendations; BTK allocations and your licence class decide what you may use.
- **2 m and 70 cm:** the Turkish VHF (144–146 MHz) and UHF (430–440 MHz) plan, with channels. Source: [Türkiye Amatör Radyo Bandı Planı](https://github.com/firatsoygul/TurkiyeAmatorRadyoBandiPlani) by TA3UFS Fırat Soygül (v2024.02.28). The regulations in force are what is binding.

Use:

- < > at the top go to the previous or next band. Tapping the band name in the middle opens buttons for all 15 bands; tap one to go straight to it.
- HF segments show CW, narrow digital modes, SSB and beacons in different colours. The details list the known frequencies in that range: QRP centres, FT8, digital voice, SSTV, emergency centres (for example 3.760 and 7.110 MHz Region 1, 14.300 MHz global).
- Tapping the coloured bar or a row in the list opens that segment's details: usage, modes, maximum bandwidth, power limits.
- On 2 m and 70 cm, repeater segments list channels with listen and send frequencies; simplex segments list channels and calling frequencies.

<table><tr>
<td align="center"><img src="img/manual/ham-band-plan.png" width="240" alt="Band plan"><br>BAND PLAN</td>
<td align="center"><img src="img/manual/ham-band-segment.png" width="240" alt="Segment details"><br>Repeater output channels</td>
</tr><tr>
<td align="center"><img src="img/manual/ham-band-pick.png" width="240" alt="Band picker"><br>Band picker</td>
<td align="center"><img src="img/manual/ham-band-80m.png" width="240" alt="80 m"><br>80 m (IARU Region 1)</td>
</tr></table>

### REPEATERS

The list of repeaters in Turkey, nearest to your location first. The list is downloaded from [`Code/repeaters.csv`](../Code/repeaters.csv) in this repository, stored on the device and refreshed automatically once a week.

<table><tr>
<td align="center"><img src="img/manual/rpt-list.png" width="240" alt="Repeater list"><br>List</td>
<td align="center"><img src="img/manual/rpt-detail.png" width="240" alt="Repeater details"><br>Details</td>
<td align="center"><img src="img/manual/rpt-own.png" width="240" alt="Manually added repeater"><br>Manually added repeater (blue)</td>
</tr></table>

| Button | Function |
|---|---|
| MAP | Map of Turkey |
| BAND | Filter: all / VHF / UHF |
| MODE | Filter: all / FM / digital / APRS / EchoLink |
| UPDATE | Download the list now |
| ADD | Add your own repeater |

- **Tapping a row** opens the details: listen and send frequencies (as set on a handheld), shift, tone and tone direction, mode, DMR colour code / time slot / ID, status, operator, distance and bearing.
- **ON MAP** (on the detail page) opens the APRS map centred on that repeater.
- **PATH** (on the detail page): the terrain profile and line of sight between you and the repeater. See below.
- **A distance marked `~`:** the list has no position for that repeater; the distance is to the provincial centre.
- **ADD:** asks for a name, the listen frequency and the tone. The send frequency is calculated from the standard shift (VHF −0.6 MHz, UHF −7.6 MHz). A repeater you add is shown in blue and stays when the list is updated; DELETE on its detail page removes it.

**Map:** tapping the map zooms into that area and shows province names. In the zoomed view, tapping a province lists only its repeaters; tapping an edge scrolls the map, and ZOOM OUT returns to the whole country. While a province filter is active in the list, BACK first removes the filter.

<table><tr>
<td align="center"><img src="img/manual/rpt-map.png" width="240" alt="Repeater map"><br>Map</td>
<td align="center"><img src="img/manual/rpt-map-zoom.png" width="240" alt="Zoomed view"><br>Zoomed view</td>
</tr></table>

The repeater data is compiled from volunteer-maintained lists and has not been verified in the field; try it on the air before relying on it.

**PATH (line of sight):** the elevation of 100 points between the place in your location setting and the repeater is downloaded and drawn as a profile.

- The yellow line is the line of sight between the two antennas. The blue dashes are the lower edge of 60% of the first Fresnel zone. Earth curvature is added with standard refraction (k = 4/3).
- There are three results: **CLEAR LINE OF SIGHT**, **LINE OF SIGHT, FRESNEL ZONE CUT** (in sight, but the signal may be weaker) and **BLOCKED BY TERRAIN** (a red line marks the worst point).
- **MY ANT** and **RPT ANT** change the antenna heights above ground: yours 1.5 / 2 / 5 / 10 / 20 m, the repeater's 5 / 10 / 15 / 30 / 50 m. The list has no mast heights, so the repeater value is an assumption. The choices are stored.
- Terrain data: Copernicus DEM GLO-90 (90 m) through the [Open-Meteo](https://open-meteo.com) elevation service (CC BY 4.0). Trees and buildings are not in the model; treat the result as a rough guide, even more so for repeaters whose position may be a town centre.
- The profile is downloaded once; looking at the same repeater from the same place again does not download it again.

<table><tr>
<td align="center"><img src="img/manual/rpt-path.png" width="240" alt="Clear line of sight"><br>Clear line of sight</td>
<td align="center"><img src="img/manual/rpt-path-blocked.png" width="240" alt="Blocked by terrain"><br>Blocked by terrain (simulation)</td>
</tr></table>

### PROPAGATION

Solar flux (10.7 cm), the planetary K index with a three-day chart, solar wind speed and the magnetic field (Bz, Bt). The data comes from NOAA SWPC and is refreshed every 30 minutes while the page is open. The comment lines at the bottom are rules of thumb based on these indicators, not a forecast.

The **OPENINGS** button shows VHF/UHF openings (version 5.10). The source is TA3HX's [APRS-Agent](https://aprsagent.com) service, which reports paths where an igate hears a station on 144.800 directly from unusually far away compared with its own history (tropo, sporadic E). Each opening gives when it happened, the service's automated reading (e.g. tropo/medium), its distance and direction from you (e.g. 637 km SSE), the nearest province and the Maidenhead square, then the paths: sending station > igate that heard it, distance, and the two countries beside it (e.g. Turkey > Cyprus). A path reported again and again is shown once. Your home square is read, plus the neighbouring one if you are near its edge. **ALERT** (OFF / 300 / 1000 / ANY): a sound when a new opening is reported within that distance (quiet hours apply; the same path does not ring again within 7 days). With the alert on the feed is read every 30 minutes, with it off only while the page is open. If there was a nearby opening in the last three hours, the PROPAGATION tile under HAM RADIO says "VHF OPENING NOW" in yellow. The feed is used with TA3HX's permission.

<table><tr>
<td align="center"><img src="img/manual/ham-propagation.png" width="240" alt="Propagation"><br>PROPAGATION</td>
<td align="center"><img src="img/manual/ham-openings.png" width="240" alt="Openings"><br>OPENINGS</td>
</tr></table>

The **AURORA** button (version 5.17) shows the aurora situation. The data is NOAA SWPC's 1-minute Kp estimate, refreshed every 10 minutes while the page is open.

- **OVAL REACHES:** the equatorward edge of the auroral oval, as a geomagnetic latitude. It follows the NOAA G scale: about 60° at Kp 5, 50° at Kp 7, 40° at Kp 9.
- In the strip, green is the oval and yellow the VHF aurora zone (up to about 1100 km south of the oval); the white triangle is your geomagnetic latitude. Turkey is at about 35–39° geomagnetic.
- The result: **NO AURORA AT YOUR LATITUDE**, **VHF AURORA POSSIBLE** (6 m and 2 m, beam north, CW or SSB; signals sound rough and hissy) or **AURORA MAY BE VISIBLE** (look north from a dark place).
- Below it, the Kp needed for VHF aurora and for a visible aurora where you are. In Turkey VHF aurora needs Kp 7–8 and seeing it needs Kp 9 or more, which happens only in very large storms.
- **ALERT** (OFF / VHF / SEEN): a sound when the level reaches that point (quiet hours apply, at most every three hours). With the alert on, Kp is read in the background every 15 minutes.
- A rough guide, not a forecast.

<table><tr>
<td align="center"><img src="img/manual/ham-aurora.png" width="240" alt="Aurora"><br>AURORA</td>
</tr></table>

### TOOLS

Offline calculators and reference cards.

<table><tr>
<td align="center"><img src="img/manual/ham-tools.png" width="240" alt="Tools"><br>TOOLS</td>
<td align="center"><img src="img/manual/ham-grid.png" width="240" alt="Grid and bearing"><br>GRID & BEARING</td>
<td align="center"><img src="img/manual/ham-calc.png" width="240" alt="Calculator"><br>ANTENNA & RF CALCULATOR</td>
</tr></table>

- **GRID & BEARING:** shows your own locator. Enter a 4 or 6 character locator (e.g. JO62, KM68ab) in the TARGET LOCATOR row to get the short-path and long-path distance and bearing to the centre of that square, and the bearing from there back to you. Bearings are true, not magnetic.
- **ANTENNA & RF CALCULATOR:** three inputs. FREQUENCY gives the wavelength and the lengths of a half-wave dipole, quarter-wave and 5/8-wave verticals (shortened by 5 % for end effect; cut long and trim for best SWR). POWER gives dBm and dBW. SWR gives return loss, the percentage of power reflected and the mismatch loss.
- **PHONETIC ALPHABET, Q CODES, RST REPORT:** the ITU/NATO spelling alphabet, the common Q codes and the RST table. `<` and `>` move between the cards.
- **PREFIX LOOKUP:** type a callsign or just a prefix to see which country it belongs to and the prefix block (e.g. TA1ABC: Turkey, block TA - TC). An SSID and endings such as /P or /MM are ignored; DL/TA1ABC is read as DL. The table is built from the ITU call sign series plus some regions amateurs count separately (Scotland, Canary Islands, Hawaii, Asiatic Russia and others). It is a guide: special event calls and DXCC exceptions are not covered.
- **MORSE:** trainer, encoder and decoder on one page; the sounds need a speaker. SPEED (10 - 25 WPM) and TONE (500 - 800 Hz) apply to everything that is played. The volume is the one under HOME > SETTINGS > SOUND; with MUTED nothing plays.
  - **Trainer:** choose PRACTICE (letters, digits, both, callsigns, words and Q codes). **NEW** plays a new random text and shows question marks; write down what you hear, then tap **SHOW** to see the text with its dots and dashes. **REPEAT** plays the same text again.
  - **ENCODER: PLAY A TEXT:** type up to 60 characters (letters, digits and / ? . , =); the text is played as Morse code and shown with its dots and dashes. REPEAT plays it again.
  - **DECODER: MICROPHONE:** listens with the microphone on the board and writes what it hears. Hold the board near the radio's speaker. It follows tones between about 350 and 1750 Hz at 8 to 40 WPM and learns the speed by itself, so the first letters may be wrong. The bar shows the tone level and turns yellow while a tone is heard; the number on the right is the estimated speed. **GAIN** steps the microphone gain (18 / 24 / 30 / 36 dB): raise it if the bar hardly moves, lower it if it stays yellow in a quiet room. **TEST** plays CQ TEST through the speaker so you can check the whole chain. **CLEAR** empties the text. `*` marks a character that was not recognised. Hand-sent Morse with uneven timing, speech and noise on the same frequency reduce the accuracy.
- **DTMF (version 5.11):** a 16-key DTMF pad (0-9, * #, A-D). Tapping a key plays its two tones on the speaker for 150 ms and writes it on the SENT line; hold the board to the radio's microphone to send repeater or EchoLink commands. The microphone listens at the same time: keys it hears are written on the HEARD line (tones of at least 50 ms). The bar is the row tone level. **GAIN** is the microphone gain (shared with the Morse decoder), **CLEAR** empties both lines.

<table><tr>
<td align="center"><img src="img/manual/ham-dtmf.png" width="240" alt="DTMF"><br>DTMF</td>
<td align="center"><img src="img/manual/ham-tools.png" width="240" alt="Tools"><br>TOOLS</td>
</tr></table>

**SSTV (version 5.18, sending and gallery 5.19):** three tabs: RECEIVE, GALLERY, SEND.

*RECEIVE* — decodes slow-scan TV pictures from the board's microphone. Hold the radio's speaker close to the board's microphone.

- The mode is taken from the VIS code at the start of the picture: Martin M1/M2, Scottie S1/S2/DX, Robot 36/72, PD 90/120/180. Pictures from the ISS are usually PD 120, PD 180 or Robot 36.
- The picture is drawn line by line as it arrives. The sync pulse of every line is tracked, so the slant caused by slightly different sound card clocks corrects itself.
- The gauge at the bottom is the current audio frequency (1100–2300 Hz; 1200 sync, 1500 black, 2300 white).
- A finished picture (or one cut short when the signal stops) is added to the gallery as received.
- **GAIN** is the microphone gain (shared with Morse and DTMF), **RESTART** drops a picture in progress and waits for a new one.
- The receiver listens only while the RECEIVE tab is open.

*GALLERY* — received (green frame) and to-send (yellow frame) pictures, newest first, 12 per page. Up to 12 received and 12 to-send pictures are kept; when full, the oldest of that kind goes. Tap one to see it large with its mode, time and how often it was sent. **SEND** takes it to the SEND tab, **DELETE** (two taps) erases it.

*SEND* — plays the chosen picture as SSTV on the board's audio output; the radio goes on air with VOX (or you hold PTT; the board cannot press PTT).

- **MODE:** Robot 36, Martin M1, Martin M2, Scottie S1, Scottie S2, PD 120, PD 180. Its length is shown below.
- **SPEAKER / CABLE:** SPEAKER is for holding the board's speaker to the radio's microphone. CABLE is for a cable from the board's audio output to the radio's microphone input: the sound is very low; depending on the radio an attenuator may still be needed.
- **LEVEL 1–5:** output level. Find the lowest level that opens VOX without over-deviating.
- **ID ON / OFF:** your callsign and locator are written at the bottom of the picture. Keep it on for identification.
- **PICTURE:** switches between CQ CARD (callsign, locator, date), TEST BARS and the picture chosen in the gallery.
- **START:** a 3-second countdown (for the radio's VOX and for you), then short tones that open VOX, the VIS code and the picture. The top line shows the time left. **STOP** ends it. Leaving the SSTV pages also stops sending.
- A gallery picture that was sent is marked "sent N".

*Web panel* — with HOME > SETTINGS > WIFI > WEB open, the browser has an **SSTV PICTURES** section:

- Received and to-send pictures are listed with thumbnails. **BMP** downloads, **DEL** deletes.
- **UPLOAD PICTURE:** choose a picture on the phone or computer. The browser crops and scales it to 320×256 and uploads it; it appears in the gallery as to-send.
- **SEND** (or SEND CQ CARD / SEND TEST BARS) leaves a send request and sets the chosen mode. Nothing is sent by itself: on the device, HAM TOOLS > SSTV > SEND shows "REQUEST FROM THE WEB PANEL" above the picture and **START** begins. This keeps a remote click from putting a VOX radio on air.
- **LAST SSTV PICTURE** in the LOGBOOK section downloads the newest received picture.

<table><tr>
<td align="center"><img src="img/manual/ham-sstv.png" width="240" alt="SSTV"><br>RECEIVE (simulation: Martin M1)</td>
<td align="center"><img src="img/manual/ham-sstv-gallery.png" width="240" alt="Gallery"><br>GALLERY</td>
<td align="center"><img src="img/manual/ham-sstv-send.png" width="240" alt="Sending"><br>SEND (sending)</td>
</tr></table>

<table><tr>
<td align="center"><img src="img/manual/ham-prefix.png" width="240" alt="Prefix lookup"><br>PREFIX LOOKUP</td>
<td align="center"><img src="img/manual/ham-morse.png" width="240" alt="Morse"><br>MORSE</td>
<td align="center"><img src="img/manual/ham-cw-decoder.png" width="240" alt="Morse decoder"><br>MORSE DECODER</td>
</tr></table>

<table><tr>
<td align="center"><img src="img/manual/ham-phonetic.png" width="240" alt="Phonetic alphabet"><br>PHONETIC ALPHABET</td>
<td align="center"><img src="img/manual/ham-qcodes.png" width="240" alt="Q codes"><br>Q CODES</td>
<td align="center"><img src="img/manual/ham-rst.png" width="240" alt="RST"><br>RST REPORT</td>
</tr></table>

### LOGBOOK

A small logbook for your contacts (QSOs): up to 500, stored on the device.

<table><tr>
<td align="center"><img src="img/manual/log-list.png" width="240" alt="Logbook"><br>LOGBOOK</td>
<td align="center"><img src="img/manual/log-contact.png" width="240" alt="A contact"><br>CONTACT</td>
</tr></table>

1. After a contact tap **NEW** and type the other station's callsign.
2. The contact is saved at once with the current time (UTC). Frequency and mode are taken from the previous contact, reports start as 59 (599 for CW and RTTY).
3. On the CONTACT page correct what differs: FREQUENCY, MODE (each tap steps through FM, SSB, CW, AM, DMR, C4FM, DSTAR, FT8, FT4, RTTY), REPORT SENT, REPORT RECEIVED, NOTE.

- The CONTACT page shows the country of the callsign under the rows (from the PREFIX LOOKUP table).
- The list shows the newest contact first; **<** and **>** turn the pages, tapping a row opens the contact.
- **DELETE** asks for a second tap within 4 seconds.
- The time of a contact cannot be edited. If the device had no clock yet (no internet since power-on) the contact is stored without a time.
- **Getting the log out:** HOME > SETTINGS > WIFI > WEB, then **DOWNLOAD ADIF** in the browser. The file can be imported into logging programs and services that accept ADIF. It contains callsign, date, time, band, frequency, mode, reports, the note as comment, your callsign and your position at the time of the contact (MY_GRIDSQUARE, MY_LAT, MY_LON). The position comes from the GPS when it has a fix, otherwise from the location setting; the contact page shows it at the bottom, e.g. "from KN70vp (GPS)". Contacts logged before 5.16 did not store a position, so only today's locator is written for them.
- When the logbook is full (500) new contacts are refused; download the ADIF file and use CLEAR LOGBOOK on the web page.
- ADIF files cannot be imported into the device, and the logbook is not part of the settings backup.

### EMERGENCY

HOME > HAM RADIO > EMERGENCY. Disaster and emergency health radio frequencies for reference.

<table><tr>
<td align="center"><img src="img/manual/ham-emergency.png" width="240" alt="Emergency frequencies"><br>EMERGENCY</td>
</tr></table>

- **Wide area coverage system, link:** 435.125 / 440.125 and 435.150 / 440.150 MHz.
- **Disaster, VHF for all agencies:** TX 147.875, RX 147.375, simplex 147.875 MHz.
- **Emergency health system, VHF:** five channels between 168.000 and 168.850 MHz with their tones.
- Source: Republic of Turkey Ministry of Health (table from a ministry presentation). TX and RX are as seen by the agency radio; the TONE column is as written in the source.
- These are not amateur frequencies. Use them for listening; transmitting on them needs the agency's authorisation. Check the source for changes before relying on them.

### DX CLUSTER

HOME > HAM RADIO > DX CLUSTER. Live spots from a DX cluster: who, on which frequency, heard by whom. Newest on top.

- Your callsign must be set in SETTINGS; the cluster login uses it. The page only reads; it never sends spots.
- The default cluster is `dxmaps.com:7300`, readable without registration. **HOST** sets another cluster (`host:port`); empty returns to the default.
- **RBN ON / OFF:** Reverse Beacon Network skimmer spots (heard automatically by CW, RTTY and FT8 decoders). The cluster sends them after `set/skimmer`; the device does not connect to the RBN servers directly. RBN rows are dimmer and marked "RBN". A station heard again within 1 kHz updates its row instead of adding a new one.
- **BANDS:** band filter (2200 m … 6 m, 2 m, 70 cm). **MODES:** CW / PHONE / DIGI. The mode comes from a word in the comment (FT8, CW, SSB…), otherwise from the band plan segment.
- The colour at the left of a row is the frequency's band plan segment (same colours as BAND PLAN). Frequencies in kHz, times in UTC.
- **Tapping a row:** details. Country (from the prefix table), frequency, band and mode, band plan segment, comment, the spotter and their country, how many times it was heard. **LOG QSO** writes the call, frequency and mode to the logbook.
- The connection is open only while these pages are shown. If it drops or fails, it is retried after 30 seconds.

<table><tr>
<td align="center"><img src="img/manual/dxc-list.png" width="240" alt="DX CLUSTER"><br>Spot list</td>
<td align="center"><img src="img/manual/dxc-spot.png" width="240" alt="Spot details"><br>Details</td>
</tr></table>

## 9b. POTA

HOME > HAM RADIO > POTA. Shows who is on the air from a park right now (Parks on the Air), newest spot first.

<table><tr>
<td align="center"><img src="img/manual/pota-list.png" width="240" alt="POTA spots"><br>POTA SPOTS</td>
<td align="center"><img src="img/manual/pota-spot.png" width="240" alt="A spot"><br>A spot</td>
</tr></table>

- Each row: frequency, mode, activator and region; below it the park reference and name, the age of the spot and the distance from your location.
- **FILTER** steps through ALL, NEAR (within 3000 km), CW, SSB (all phone modes) and DIGI; the button shows the current choice. `<` and `>` turn the pages.
- Tapping a row opens the spot: country of the callsign, park, locator, distance and bearing, who spotted it and the comment.
- **LOG IT** writes the contact into the logbook with the activator's callsign, frequency, mode and the park as note; correct the reports there.
- Spots whose comment says QRT (the activator has stopped) are not shown.
- The list comes from pota.app and is downloaded only while this page is open, every 3 minutes (every 10 minutes on a DATA SAVER network). One download is about 40 kB or more. Needs WiFi and the clock.
- Park names are shown in plain Latin letters; other letters are dropped.

## 9c. GPS

HOME > GPS. A GPS module can be connected directly to the board and its position used as the device location.

<table><tr>
<td align="center"><img src="img/manual/gps-fix.png" width="240" alt="GPS"><br>GPS</td>
</tr></table>

**Wiring** (header J5 next to the BOOT button; a module with 3.3 V serial output such as NEO-6M / NEO-7M / NEO-M8N; boards with a regulator, like the common NEO-6M board, are fed from 5V):

| GPS module | J5 pin |
|---|---|
| VCC | 5V (or 3V3 if the module has no regulator) |
| GND | GND |
| TX | IO19 |
| RX | not connected |

- IO19 is the only free pin of the board: it is the data line of the second USB socket (marked **USB**). Power and program the board through the socket marked **UART** and leave the USB socket empty while the receiver is on.
- **RECEIVER** turns the serial input on IO19 on or off (off by default; the setting is stored).
- **Speed:** found automatically. The device starts with the speed that worked last time and, if the data cannot be read, tries 9600, 38400, 115200, 4800, 19200 and 57600 baud in turn (FINDING THE SPEED). The RECEIVER row shows the speed in use.
- **Checking the module:** only events are written to the serial monitor (115200): the receiver opening, the speed being found, the clock and the location being set. When looking for a wiring fault, set `GPS_SERIAL_LOG` to `true` in the code: with the GPS page open every sentence is then printed starting with `NMEA` (unreadable ones with `NMEA ??`), and the raw bytes seen while searching for the speed are printed in hex.
- **STATUS:** NO DATA (nothing arrives: check the wiring, TX of the module goes to IO19), SEARCHING with the number of satellites, or FIX. A cold start outdoors can take a few minutes; indoors there may be no fix at all.
- With a fix the page shows position, locator, altitude, speed, course and the GPS time.
- **MY LOCATION FROM GPS** (OFF / AUTO):
  - Switching to **AUTO** copies the current fix into the device location at once (named "GPS") and stores it. Radar, distances, satellite passes, the repeater line of sight and the locator use it.
  - While AUTO is on, the location setting follows the GPS when the fix is more than 500 m from it (at most every 30 seconds). These updates are not written to flash, because writing makes the screen flicker; after a restart the GPS finds the position again.
  - With **OFF** the location stays as entered. For a single copy, switch to AUTO and back to OFF.
- **Clock:** without WiFi, or when internet time cannot be had, the clock is set from the GPS: when it was never set or is more than 2 seconds off (at most once a minute). The end of the UTC TIME row says who set the clock: GPS or NTP (internet). The station clock, the logbook and satellite passes use it.
- **SKY:** a sky map. The outer circle is the horizon, the inner ones 30° and 60° elevation, north is up. Green satellites are used for the fix, yellow ones are heard, rings are in view but not heard. On the right the signal strength (SNR, dB-Hz; 35 and above is good). Useful when choosing where to put the antenna. The NEO-6M reports GPS satellites only; modules that report GLONASS or Galileo show them too, marked R and E.

<table><tr>
<td align="center"><img src="img/manual/gps-sky.png" width="240" alt="GPS SKY"><br>SKY (simulated data)</td>
</tr></table>

## 10. BOOT button

| Press | Function |
|---|---|
| Short | Returns to the main screen of the current mode (to HOME from the HAM RADIO pages and common settings) |
| Hold 1.5 seconds | Touch test |

## 11. Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| Compilation stops with a `Bus_RGB` error | Select "ESP32S3 Dev Module" as the board |
| Screen blank or garbled | Tools > PSRAM must be "OPI PSRAM" |
| The map downloads again at every start | Partition Scheme must be "16M Flash (3MB APP/9.9MB FATFS)" |
| "unverified" in APRS | Check the callsign under HOME > SETTINGS > CALLSIGN |
| Outgoing message shows "NO ACK" | The other station is not connected right now or does not accept messages |
| "CELESTRAK: ERROR 403" in satellites | The data was requested too often; it clears by itself after a few hours. Do not restart the device repeatedly |
| Pass list empty, "Calculating passes..." | The first calculation can take up to half a minute |
| Repeater list empty | Check the WiFi connection and press UPDATE |
| Times show `--:--` | The clock is set from the internet; check the WiFi connection |
| MESH shows "login refused" | Check USER NAME and PASSWORD under MESH SETTINGS |
| The screen goes dark for a moment | The device is writing to storage (a message, a map tile, a setting); this is normal |

73
