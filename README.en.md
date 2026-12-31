# MonCafeRadio

🇬🇧 **English** | 🇮🇹 [Italiano](README.it.md) | 🇷🇺 [Русский](README.ru.md)

An **ESP32-based Internet Web Radio** with VS1053 MP3 hardware decoder, Clock/Radio dual mode, IR remote control, physical buttons, web management interface, and Over-The-Air (OTA) firmware updates.

| | |
| :---: | :---: |
| ![MonCafeRadio](Docs/Pictures/Radio.jpg) | ![Photo 1](Docs/Pictures/photo_2026-12-31_12-12-11.jpg) |
| ![Photo 2](Docs/Pictures/photo_2026-12-31_12-12-16.jpg) | ![Photo 3](Docs/Pictures/photo_2026-12-31_12-12-20.jpg) |

## Features
- **Hardware MP3/AAC/OGG streaming** via VS1053 decoder (`ESP32_VS1053_Stream`).
- **Multiple display support**: OLED SSD1306 (128×64), TFT ST7789 (2.8" 320×240), and Nextion touch screen.
- **Dual operating mode**: **Clock** (WiFi off, NTP-synced time) and **Radio** (WiFi on, streaming + web server).
- **Amplifier relay with anti-bump delay** (`HWRCampli`) to mute the audio amplifier in Clock mode.
- **Custom non-linear volume curve** (`map_volume_custom`) tuned for natural perceived loudness.
- **Hardware buttons** (software debounced) and **IR remote control** (single-digit and two-digit station entry).
- **Web interface + WebSocket** for live station/volume control, station search via [radio-browser.info](https://www.radio-browser.info/), and JSON list import/export.
- **Web & CLI OTA firmware updates** with live progress bar.

## Hardware & 3D Case
- Schematics, PCB files, and pinout: `Docs/schematic/`
- Bill of Materials (BOM): `Docs/Bom/`
- 3D-printable enclosures (OpenSCAD & STL): `Docs/drawings/`
- Sample station list: `Docs/RadioLists/`

## Configuration
Before compiling, review and customize the configuration files:
- `platformio.ini` — target board (`esp-wrover-kit` or `nodemcu-32s`) and OTA partition table (`partitions_Wrover.csv`).
- `include/config/define.h` — software metadata, display date language (`LANG_IT` / `LANG_EN`), and `DEBUG` flag.
- `include/config/hw_settings.h` — display type (`OLEDJMDO`, `ST7789`, `NEXTOUCH`), amplifier relay (`HWRCampli`), IR remote model, and hardware variant (`CUCINA`).
- `include/config/gpio.h` — GPIO pin assignments.
- `include/config/ir_butt.h` — IR remote key codes.
- `include/config/parametri_funzionamento.h` — NTP server, POSIX timezone, timeouts, AP name, and JSON buffer size.
- `include/config/lang.h` — localized weekday and month names.

## Build & First Flash (PlatformIO CLI)
The first upload must be performed via USB so the OTA partition table is written to Flash:

```bash
# ESP32 WROVER (default environment)
pio run -t upload

# NodeMCU-32S (WROOM)
pio run -e nodemcu-32s -t upload
```

## OTA Firmware Update
Once running in **Radio** mode, you can update the firmware over WiFi without USB cables:
- **From Browser**: open `http://<RADIO_IP>/`, select `.pio/build/<env>/firmware.bin` in the *OTA Firmware Update* section, and click **Aggiorna Firmware**.
- **From Terminal (`curl`)**:
  ```bash
  pio run -e nodemcu-32s && curl -# -F "update=@.pio/build/nodemcu-32s/firmware.bin" http://<RADIO_IP>/update
  ```

## First Run & WiFi Setup
At first boot (or when no WiFi credentials are stored), the ESP32 starts an Access Point named **`WebRadioAP`**.
1. Connect to `WebRadioAP` and open `http://192.168.4.1` in your browser.
2. Enter your WiFi SSID and password.

You can reset WiFi credentials at any time in **Clock** mode by pressing the **`volumeUp`** button (the radio resets saved credentials and restarts in AP mode).

## Managing Radio Stations
Open the radio's IP address (shown on the display in Radio mode) in any browser to:
- play a station or set the volume;
- add, delete (single or range), move, or swap stations;
- search new streams via [radio-browser.info](https://www.radio-browser.info/);
- export and import the full station list in `.json` format.

## License
Licensed under **GNU GPL v3**.
