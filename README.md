# MonCafeRadio

🇬🇧 [English](README.en.md) | 🇮🇹 **Italiano** | 🇷🇺 [Русский](README.ru.md)

**Web Radio basata su ESP32** con decoder hardware MP3 VS1053, doppia modalità Orologio/Radio, telecomando IR, pulsanti fisici, interfaccia web di gestione e aggiornamenti firmware Over-The-Air (OTA).

| | |
| :---: | :---: |
| ![MonCafeRadio](Docs/Pictures/Radio.jpg) | ![Foto 1](Docs/Pictures/photo_2026-12-31_12-12-11.jpg) |
| ![Foto 2](Docs/Pictures/photo_2026-12-31_12-12-16.jpg) | ![Foto 3](Docs/Pictures/photo_2026-12-31_12-12-20.jpg) |

## Caratteristiche
- **Streaming audio hardware** tramite modulo VS1053 (`ESP32_VS1053_Stream`).
- **Supporto multi-display**: OLED SSD1306 (128×64), TFT ST7789 (2.8" 320×240) e touch screen Nextion.
- **Doppia modalità**: **Orologio** (WiFi spento, ora sincronizzata via NTP) e **Radio** (WiFi attivo, streaming + web server).
- **Relè amplificatore con ritardo anti-bump** (`HWRCampli`) per spegnere l'amplificatore in modalità Orologio.
- **Curva volume non lineare** (`map_volume_custom`) per una regolazione sonora più naturale.
- **Pulsanti hardware** con debouncing software e **telecomando IR** (selezione canale a 1 o 2 cifre).
- **Interfaccia web + WebSocket** per controllo live di stazione/volume, ricerca stazioni su [radio-browser.info](https://www.radio-browser.info/) ed export/import lista in JSON.
- **Aggiornamento firmware OTA** da browser (con barra di avanzamento) o da terminale.

## Hardware e Case 3D
- Schemi elettrici, PCB e pinout: `Docs/schematic/`
- Distinta base (BOM): `Docs/Bom/`
- Disegni 3D del contenitore (OpenSCAD e STL): `Docs/drawings/`
- Lista radio di esempio: `Docs/RadioLists/`

## Configurazione
Prima di compilare, personalizza i file di configurazione in base al tuo hardware:
- `platformio.ini` — scheda target (`esp-wrover-kit` o `nodemcu-32s`) e tabella partizioni OTA (`partitions_Wrover.csv`).
- `include/config/define.h` — info versione, lingua data (`LANG_IT` / `LANG_EN`) e flag `DEBUG`.
- `include/config/hw_settings.h` — tipo di display (`OLEDJMDO`, `ST7789`, `NEXTOUCH`), relè amplificatore (`HWRCampli`), modello telecomando IR e variante hardware (`CUCINA`).
- `include/config/gpio.h` — assegnazione dei pin GPIO.
- `include/config/ir_butt.h` — codici dei tasti dei telecomandi IR.
- `include/config/parametri_funzionamento.h` — server NTP, timezone POSIX, timeout, nome AP e dimensione buffer JSON.
- `include/config/lang.h` — nomi dei giorni e dei mesi localizzati.

## Compilazione e Primo Flash (PlatformIO CLI)
Il primo caricamento va effettuato via USB per scrivere la tabella delle partizioni OTA nella Flash:

```bash
# ESP32 WROVER (environment di default)
pio run -t upload

# NodeMCU-32S (WROOM)
pio run -e nodemcu-32s -t upload
```

## Aggiornamento Firmware OTA
Una volta accesa in modalità **Radio**, puoi aggiornare il firmware via WiFi senza collegare cavi USB:
- **Da Browser**: apri `http://<IP_RADIO>/`, seleziona `.pio/build/<env>/firmware.bin` nella sezione *Aggiornamento Firmware OTA* e clicca **Aggiorna Firmware**.
- **Da Terminale (`curl`)**:
  ```bash
  pio run -e nodemcu-32s && curl -# -F "update=@.pio/build/nodemcu-32s/firmware.bin" http://<IP_RADIO>/update
  ```

## Primo Avvio e Configurazione WiFi
Alla prima accensione (o in assenza di credenziali salvate), l'ESP32 crea un Access Point chiamato **`WebRadioAP`**.
1. Collegati alla rete `WebRadioAP` e apri `http://192.168.4.1` dal browser.
2. Inserisci SSID e password della tua rete WiFi.

In qualsiasi momento, in modalità **Orologio**, premendo il tasto **`volumeUp`** vengono resettate le credenziali WiFi e la radio si riavvia in modalità AP.

## Gestione della Lista Stazioni
Collegandoti dal browser all'indirizzo IP mostrato sullo schermo in modalità Radio puoi:
- avviare una stazione o regolare il volume;
- aggiungere, cancellare (singolarmente o a blocchi), spostare o scambiare le stazioni;
- cercare nuovi stream tramite [radio-browser.info](https://www.radio-browser.info/);
- esportare e importare l'intera lista in formato `.json`.

## Licenza
Rilasciato sotto licenza **GNU GPL v3**.
