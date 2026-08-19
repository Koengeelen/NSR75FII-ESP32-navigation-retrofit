# NSR75FII ESP32 navigation retrofit

![NSR75FII GPS controller PCB](docs/images/pcb/pcb-overview.png)

Security-cleaned code snapshot for a custom electronics retrofit on a 1990s Honda NSR75. The currently implemented firmware reads NMEA data from a UART GPS receiver, loads route waypoints from an SD card, calculates distance and bearing to the active waypoint, shows navigation data on a 128x64 display, and lets the rider move through the route with three active-low buttons.

## Repository layout

- `firmware/NSR75FII_MAIN/` - modular Arduino/ESP32 firmware
- `examples/GPS_MINIMUM/` - GPS UART diagnostic sketch
- `examples/HANDLE_BUTTONS/` - three-button input diagnostic sketch
- `tools/gpx_to_csv.py` - converts a GPX track into the firmware's headerless `lat,lon` format
- `tools/generate_tiles.py` - optional map-tile experiment with the API key read from the environment
- `hardware/stl/` - selected, publication-approved printable mesh exports
- `hardware/pcb/` - schematic, Gerber/drill package, BOM, placement data, and manufacturing notes
- `docs/HARDWARE.md` - verified architecture, connector pinouts, firmware cross-checks, and electrical cautions
- `docs/images/hardware/` - geometry previews rendered directly from those STL meshes
- `docs/images/pcb/` - exact Gerber-derived board visuals and schematic preview

## Electronics package

The published controller board is built around an ESP32-S3-MINI-1-N8 and integrates CP2102N USB/UART, a 3.3 V regulator, buffered microSD SPI, dual I2C headers, a five-pin GPS header, sensor/power headers, and a three-direction active-low switch. The complete publication package includes the one-page schematic, 14 Gerber/drill files, manufacturer-ready ZIP, metadata-free BOM and pick-and-place CSVs, and verified PCB visuals.

Start with [the PCB package manifest](hardware/pcb/README.md) and [the hardware architecture and wiring guide](docs/HARDWARE.md). The guide calls out an important I2C configuration discrepancy and a battery-sense divider that is unsafe as drawn.

## Printable hardware

Five project-specific STL exports are included: two handlebar-cover variants, a GPS antenna cover, display-glass protector, and 5 V regulator cover. Native/editable CAD, assemblies, STEP/Parasolid files, simulation projects, PCB component models, 3MF project files, and unrelated motorcycle systems remain outside this repository.

| Handlebar cover | GPS antenna cover |
|---|---|
| [![Screen cover preview](docs/images/hardware/handlebar-cover-screen-rev2.png)](hardware/stl/handlebar/handlebar-cover-screen-rev2.stl) | [![GPS antenna cover preview](docs/images/hardware/gps-antenna-cover.png)](hardware/stl/handlebar/gps-antenna-cover.stl) |

See [the STL manifest](hardware/stl/README.md) for exact dimensions, triangle counts, hashes, source mapping, and safety notes.

## Verified software dependencies

- Arduino ESP32 core
- TinyGPSPlus
- U8g2
- Arduino SD and SPI libraries

The PCB package identifies the ESP32-S3-MINI-1-N8 module and its routed peripheral signals. The GPS receiver model, display module, external 5 V regulator, automotive protection, and motorcycle harness interfaces remain undocumented. Confirm all voltage levels and connector orientations against the physical hardware before connecting anything to the motorcycle.

## Firmware data flow

1. `setup()` initializes the indicator pin, serial logging, GPS UART, SD card, display, and buttons.
2. `/waypoints.csv` is loaded from the SD card. Each non-empty line must contain `latitude,longitude` with no header.
3. `loop()` feeds GPS bytes into TinyGPSPlus, handles button edges, and runs navigation every 500 ms.
4. Navigation rejects invalid, stale (over 2 seconds), or missing data; otherwise it calculates distance and initial course to the active waypoint.
5. Entering the configured 20 m radius advances to the next waypoint.

## Pin definitions in the snapshot

| Function | GPIO |
|---|---:|
| Indicator LED | 5 |
| GPS RX / TX | 18 / 17 |
| SD CS / SCK / MOSI / MISO | 34 / 36 / 35 / 37 |
| Previous / Action / Next | 41 / 40 / 39 |
| PCB-routed I2C SDA / SCL | 8 / 9 |

Note: `config.h` currently declares SDA/SCL as GPIO21/22, while the schematic routes them to GPIO8/9. The display implementation does not use those defines and relies on the selected board's default `Wire` pins. See [the hardware guide](docs/HARDWARE.md) before building.

## Route preparation

```powershell
python tools/gpx_to_csv.py route.gpx waypoints.csv
```

Copy the resulting `waypoints.csv` to the SD card root. Route data is deliberately ignored by Git because it may reveal personal travel locations.

The tile generator is experimental and is not consumed by the current firmware:

```powershell
$env:MAPTILER_API_KEY = "your-key"
python tools/generate_tiles.py waypoints.csv output_tiles
```

## Known limitations from code review

- Hardware identity and electrical integration are not documented here.
- Startup waits for at least four reported satellites and halts after 90 seconds; it does not explicitly require a valid location during that screen.
- The GPS lock guard in the main loop is commented out.
- Button handling detects edges but has no timed debounce in the modular firmware.
- Reaching the final waypoint increments the index past the vector; a later navigation pass can access out of bounds.
- The startup screen calls `SD.begin()` a second time without the custom SPI arguments, which may fail on non-default wiring.
- `MAX_WAYPOINTS` is defined but not enforced.
- There is no build manifest, automated test suite, or CI configuration in the source snapshot.

## Safety and licensing

This code, PCB package, and published meshes are experimental and not safety-rated. Do not use the display while riding or connect electronics to motorcycle circuits without proper automotive protection and independent electrical, vibration, fit, and structural validation.

See [NOTICE.md](NOTICE.md). The original files had no license, so this publication does not add one.
