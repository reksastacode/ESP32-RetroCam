# ESP32-RetroCam

A standalone Wi-Fi point-and-shoot camera built on the AI-Thinker ESP32-CAM (`OV2640`). It pairs a 35mm-inspired analog film workflow with a tactile, zero-cloud web interface hosted directly from the microcontroller.

This repository is an enhanced fork and UI redesign of [Charm-Cam](https://github.com/FRSname/charm-cam.git) by **FRSname**. All original firmware architecture, hardware design, and 3D printable enclosure files originate from that repository.

<p align="center">
  <img src="docs/camera.jpeg" alt="ESP32-RetroCam assembled in its 3D-printed black enclosure" width="420" />
</p>

## Credits and 3D printable enclosure

Full credit goes to **FRSname** for creating the original **Charm-Cam** project:

- Original repository: [https://github.com/FRSname/charm-cam.git](https://github.com/FRSname/charm-cam.git)
- 3D printable case and Fusion 360 source: the `.stl`, `.3mf` print plate, and `.f3d` CAD files for the camera enclosure (`Charm-Cam-Front-v1.stl`, `Charm-Cam-Back-v1.stl`, `Charm-Cam-Cage-v1.stl`, `Charm-Cam-Lens-v1.stl`, and `Charm-Cam-Fusion360.f3d`) are hosted in the [`3D Files/`](https://github.com/FRSname/charm-cam/tree/main/3D%20Files) directory of the upstream repository.

## What changed in this version

Compared to the original `v1.2` release, this firmware adds:

- Tactile Optical Instrument UI (`html_main.h`): dark optical interface (`#09090B` / `#121215` / `#F05A24`), 4:3 viewfinder with rule-of-thirds grid, sliding 35mm sprocket frame gauge, quick Flash/Delay strip, contact-sheet roll previews, and a `#000` full-screen lightbox with filmstrip scrubber.
- Anti-shake capture delay (`Off` / `0.5s` / `2s`): gives hand and mechanical button vibrations time to settle before opening the shutter. Works on both the web shutter (with viewfinder countdown) and the physical `GPIO13` button (with status LED cue).
- Low-light anti-blur tuning: enables `aec2` and selectable analog gain ceiling (`16x` / `64x`) so the OV2640 keeps shutter speeds faster in dim rooms.
- Live resolution switch (`UXGA` / `SXGA`): switch between `1600x1200` and `1280x1024` from Settings without rebooting.
- Instant and fresh previews (`/latest`):
  - Uses `CAMERA_GRAB_LATEST` so DMA buffers do not lag behind by multiple frames.
  - Turns on the flash LED and waits `160ms` for auto-exposure to settle before flushing stale frames.
  - Stages the captured JPEG (with EXIF orientation) in PSRAM and serves it from `/latest` with `Cache-Control: no-store`.
  - Polls `/status` (`frames` + `seq`) every second on the Shoot screen so physical shutter shots update the web viewfinder automatically.
- SD file handle fixes: properly closes `File` and directory handles across SD operations (`clearRollFolder`, `developCurrentRoll`, `/list`, `/rolls`) to prevent VFS handle exhaustion over long sessions.

## Web UI screens

The entire web interface is embedded in `firmware/html_main.h` and served directly by the ESP32-CAM at `http://192.168.4.1`.

| Shoot (Ready) | Anti-Shake Countdown | Load Film |
| :---: | :---: | :---: |
| ![Shoot Ready](docs/screenshots/shoot-ready.png) | ![Anti-Shake Capture](docs/screenshots/shoot-antishake.png) | ![Load Film](docs/screenshots/load-film.png) |

| Roll Archive | Lightbox & Filmstrip | Settings |
| :---: | :---: | :---: |
| ![Roll Archive](docs/screenshots/roll-archive.png) | ![Lightbox](docs/screenshots/lightbox.png) | ![Settings](docs/screenshots/settings.png) |

## Sample photos

Frames captured with the ESP32-RetroCam and saved directly to the microSD card.

<table>
  <tr>
    <td><img src="docs/sample-corridor.jpeg" alt="Dim indoor corridor shot" width="220" /></td>
    <td><img src="docs/sample-window-bw.jpeg" alt="Black-and-white window with silhouettes" width="220" /></td>
    <td><img src="docs/sample-traffic-light.jpeg" alt="Indoor traffic light prop beside a window" width="220" /></td>
  </tr>
</table>

## Features

- Self-hosted Web UI: runs entirely on the ESP32-CAM over its own Wi-Fi Access Point (`192.168.4.1`). No internet connection or mobile app required.
- Analog mode (36-exposure rolls):
  - Load one of 8 film stocks: *Natural, Kodak, Ilford, Velvia, Faded, Cyanotype, Redscale, X-Pro*.
  - Each stock applies tuned OV2640 brightness, saturation, contrast, and special-effect registers.
  - Tracks frame count (`00/36`) across reboots in NVS (`Preferences`).
  - Develops exposed frames from `/roll/` into numbered archive folders (`/photos/rNN_filmname/`).
- Digital mode: unlimited direct-to-gallery shooting without the 36-frame limit.
- Physical shutter support: short press to shoot, 2-second long press in Analog mode to develop the current roll and auto-load a fresh roll (or load a random roll if none is loaded).
- Zero-cost EXIF rotation: prepends a 36-byte EXIF APP1 orientation tag (`CAPTURE_ROTATION`) at save time without decoding or re-encoding the JPEG.
- Roll and photo management: rename developed rolls, browse contact-sheet strips, inspect photos in the lightbox, download JPGs, or delete individual photos and entire rolls.
- Wireless OTA updates: upload new compiled `.ino.bin` firmware directly over Wi-Fi at `/update`.

## Hardware and components

| Component | Specification / Notes |
| --- | --- |
| Microcontroller + Camera | AI-Thinker **ESP32-CAM** with **OV2640** sensor (PSRAM required for UXGA/SXGA) |
| Battery | 3.7 V Li-Po cell (e.g. `502040` 350 mAh; max ~39 x 26 x 4.5 mm for the Charm-Cam case) |
| Charger Module | USB-C 1S Li-Po charging board (TP4056-style or compact 5V booster/charger) |
| Power Switch | **ESP1010** side-actuated slide switch (inline on the 5V power rail) |
| Shutter Button | **6 x 6 x 6 mm** SMD tactile momentary switch |
| Storage | **microSD card** (FAT32 formatted, 4 GB to 32 GB recommended) |
| Enclosure | 3D printed shell from [FRSname/charm-cam `3D Files/`](https://github.com/FRSname/charm-cam/tree/main/3D%20Files) |
| Flashing Tool (initial USB flash only) | ESP32-CAM-MB baseboard or USB-to-TTL adapter (CP2102 / CH340 / FT232) |

## Wiring and pinout

### Power and external controls

1. **Li-Po Battery** -> Charging board `B+` (red) and `B-` (black). Verify polarity before soldering.
2. **Slide Switch (Power)** -> Wire inline between Charging board `OUT+` (or `5V` output) and ESP32-CAM `5V` pin.
3. **Ground** -> Charging board `OUT-` to ESP32-CAM `GND`.
4. **Shutter Button** -> Connect the two legs of the tactile switch between ESP32-CAM `GPIO13` and `GND`. The firmware enables `INPUT_PULLUP`, so no external pull-up resistor is needed.

### ESP32-CAM GPIO map

| Pin | Function | Notes |
| --- | --- | --- |
| `GPIO13` | Physical shutter button | Active LOW (`INPUT_PULLUP`), short press = capture, >= 2000 ms = develop/load |
| `GPIO4` | Onboard Flash LED | High-power white LED, controlled during capture and roll feedback |
| `GPIO33` | Onboard Status LED | Red LED (active LOW), blinks boot steps, warnings, and anti-shake delay |
| `GPIO14 / 15 / 2 / 4 / 12 / 13` | SD_MMC (1-bit mode) | Firmware mounts `SD_MMC.begin("/sdcard", true)` in 1-bit mode to keep `GPIO13` free for the shutter |

## How to use

### 1. First power-on and Wi-Fi connection

1. Insert a FAT32-formatted microSD card into the ESP32-CAM slot.
2. Flip the power switch **ON**.
3. The status LED blinks through boot stages (`1` to `6`), then the flash LED blinks **3 times fast** when ready.
4. On your phone or laptop, connect to the camera's Wi-Fi hotspot:
   - **SSID**: `Charm-Cam`
   - **Password**: `camera123`
5. Open a browser and go to `http://192.168.4.1`.

### 2. Shooting workflow

- **Analog mode (default)**:
  1. Choose one of the 8 film canisters on the **Load film** screen and tap **Load ... roll** (the flash LED stays on for 1s to confirm).
  2. Frame your shot. Use the quick strip under the viewfinder to toggle **Flash** (`Auto` / `Off`) and **Anti-shake Delay** (`Off` / `0.5s` / `2s`).
  3. Press the on-screen shutter button or the physical `GPIO13` button.
  4. When you finish shooting (up to 36 frames), tap **Develop roll** on the Shoot screen or hold the physical shutter button for **2 seconds**.
  5. Developed rolls appear under the **Rolls** tab with 4-frame contact strips. Tap `•••` on any roll to **Rename** or **Delete** it.
- **Digital mode**:
  - Switch **Mode** to **Digital** in **Settings** and tap **Save settings** (the camera reboots into Digital mode).
  - Photos save directly to `/photos/digital_N.jpg` with no 36-frame limit.

### 3. Physical shutter and LED signals

| Action / Event | Behavior |
| --- | --- |
| Short press (`>= 50 ms`) | Waits `antiShakeMs` (status LED lights up as a countdown cue), fires flash if enabled, captures and saves frame |
| Long press (`>= 2000 ms`, Analog) | If no roll is loaded: loads a random film stock. If frames > 0: develops current roll and reloads the same film |
| 3 rapid status LED blinks | No film loaded (in Analog mode) or SD/develop error |
| 3 fast flash LED blinks | Camera boot ready, or 36th frame of roll reached |

### 4. Reducing motion blur

Because the OV2640 uses an electronic rolling shutter and slows down exposure in dim light:

- Keep **Anti-shake** at `0.5s` (handheld) or `2s` (resting on a surface) to absorb finger-press shake on the physical button.
- Leave **Low-light gain** on `64x` indoors so auto-exposure raises ISO gain instead of dragging shutter speed.
- Enable **Flash** for close-up indoor subjects.
- Switch **Resolution** to `SXGA` (`1280x1024`) if you want faster readout and smaller files.

## SD card storage layout

```text
/roll/                  # Temporary folder for the active undeveloped analog roll
  kodak_1.jpg
  kodak_2.jpg
/photos/                # Developed rolls & digital captures
  digital_1.jpg         # Saved in Digital mode
  r01_kodak/            # Developed Roll #1 (auto-numbered across reboots)
    kodak_1.jpg
    ...
```

## Build and flash guide

### Option A: Arduino IDE (initial wired flash)

1. Install **Arduino IDE 2.x**.
2. Add the ESP32 boards manager URL in **File -> Preferences**:
   ```text
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Install **`esp32` by Espressif Systems** via **Tools -> Board -> Boards Manager**.
4. Open `firmware/firmware.ino`.
5. Configure **Tools**:
   - **Board**: `AI Thinker ESP32-CAM`
   - **Partition Scheme**: `Minimal SPIFFS (1.9MB APP with OTA / 128KB SPIFFS)` *(required for wireless OTA updates)*
   - **CPU Frequency**: `240MHz`
   - **Flash Mode**: `QIO`
   - **Flash Frequency**: `80MHz`
   - **Upload Speed**: `115200`
6. Connect via **ESP32-CAM-MB** baseboard or USB-to-TTL adapter (`GPIO0` tied to `GND` while flashing, `5V` -> `5V`, `GND` -> `GND`, `TX` -> `U0R`, `RX` -> `U0T`), select the port, and click **Upload**.

### Option B: `arduino-cli` build command

```powershell
& "$env:LOCALAPPDATA\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe" `
  compile `
  --fqbn "esp32:esp32:esp32cam:PartitionScheme=min_spiffs" `
  --output-dir ".\build" `
  ".\firmware"
```

### Option C: Wireless OTA update (no cables needed)

Once the camera is already flashed with an OTA-capable partition scheme (such as `Minimal SPIFFS`):

1. Export the compiled binary (`firmware.ino.bin`; do **not** use `.merged.bin`, `.bootloader.bin`, or `.partitions.bin`).
2. Connect to the camera's Wi-Fi hotspot (`Charm-Cam`).
3. Open `http://192.168.4.1/update` (or **Settings -> Firmware update**).
4. Select `firmware.ino.bin` and click **Upload Firmware**. The ESP32-CAM will reboot automatically when complete.

## HTTP endpoints reference

| Endpoint | Method | Description |
| --- | --- | --- |
| `/` | `GET` | Serves the main Web UI (`INDEX_HTML`) |
| `/capture` | `GET` | Triggers capture (`?delay=0\|500\|2000` optional) and returns JSON metadata + `seq` |
| `/latest` | `GET` | Streams the newest JPEG directly from PSRAM buffer (`Cache-Control: no-store`) |
| `/status` | `GET` | Returns film state, frame count, `sd`, `flash`, `delayMs`, `res`, `gain`, `lastFile`, `seq` |
| `/setroll` | `GET` | Loads a film stock (`?film=kodak`) and resets `/roll/` |
| `/develop` | `GET` | Moves `/roll/` frames into `/photos/rNN_film/` |
| `/rolls` | `GET` | Lists developed roll folders and frame counts |
| `/list` | `GET` | Lists JPEG files in `/photos` or `/photos/<dir>` (`?dir=...`) |
| `/photo` | `GET` | Serves or downloads (`?dl=1`) an image by `?name=...&dir=...` |
| `/filter` | `GET` | Applies live OV2640 sensor registers (`brightness`, `saturation`, `contrast`, `effect`) |
| `/settings` | `GET` / `POST` | Reads or saves `mode`, `flash`, `delayMs`, `res`, `gain`, `ssid`, `password` |
| `/rename` | `POST` | Renames a developed roll folder (`dir`, `name`) |
| `/delete` | `POST` | Deletes a photo (`type=photo`) or an entire roll (`type=roll`) |
| `/update` | `GET` / `POST` | Web OTA firmware uploader (`OTA_HTML`) |

## Power and stability notes

- ESP32-CAM brownout resets are almost always caused by weak power supplies or thin USB cables. Use a healthy 3.7V Li-Po or solid 5V supply.
- Firmware sets Wi-Fi TX power to `WIFI_POWER_8_5dBm` to limit peak current spikes during radio, flash, and SD writes.
- Default rotation in `config.h` is `CAPTURE_ROTATION 6` (90 degrees CW via EXIF). Change it to `1`, `3`, `6`, or `8` to match how you mounted the camera module.

## Repository layout

```text
.
├── firmware/
│   ├── firmware.ino               # Main sketch, setup/loop, physical shutter state machine
│   ├── config.h                   # GPIO pins, AP defaults, roll size, rotation, anti-shake defaults
│   ├── camera.ino                 # OV2640 init, CAMERA_GRAB_LATEST, UXGA/SXGA & gain tuning
│   ├── storage.ino                # SD_MMC init, PSRAM /latest staging, EXIF writer, roll ops
│   ├── persistence.ino            # NVS settings and roll state persistence
│   ├── handlers.ino               # HTTP server routes and JSON/JPEG responses
│   ├── led.ino                    # Flash and status LED feedback helpers
│   ├── html_main.h                # Embedded v2 Web UI (PROGMEM)
│   └── html_ota.h                 # Embedded OTA update page (PROGMEM)
├── docs/
│   ├── camera.jpeg                # Assembled ESP32-RetroCam photo
│   ├── sample-*.jpeg              # Sample photos captured with the camera
│   └── screenshots/               # Web UI preview screenshots
├── Filmrolls/                     # Vector film canister assets (SVG)
├── LICENSE                        # MIT License
└── README.md
```

## Trademarks and brand assets

The film canister SVGs in `Filmrolls/` use visual cues inspired by classic analog film stocks (Kodak, Ilford, Velvia, etc.) for aesthetic purposes only. All trademarks belong to their respective owners, and this project is not affiliated with or endorsed by any film manufacturer.

## License

Released under the [MIT License](LICENSE). Original concept and hardware design by [FRSname/charm-cam](https://github.com/FRSname/charm-cam.git).
