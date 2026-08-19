# NSR75FII ESP32 navigation retrofit

![Selected NSR75FII printed hardware](docs/images/hardware/portfolio-overview.png)

Security-cleaned code snapshot for a custom electronics retrofit on a 1990s Honda NSR75. The currently implemented firmware reads NMEA data from a UART GPS receiver, loads route waypoints from an SD card, calculates distance and bearing to the active waypoint, shows navigation data on a 128x64 display, and lets the rider move through the route with three active-low buttons.

## Repository layout

- `firmware/NSR75FII_MAIN/` - modular Arduino/ESP32 firmware
- `examples/GPS_MINIMUM/` - GPS UART diagnostic sketch
- `examples/HANDLE_BUTTONS/` - three-button input diagnostic sketch
- `tools/gpx_to_csv.py` - converts a GPX track into the firmware's headerless `lat,lon` format
- `tools/generate_tiles.py` - optional map-tile experiment with the API key read from the environment
- `hardware/stl/` - selected, publication-approved printable mesh exports
- `docs/images/hardware/` - geometry previews rendered directly from those STL meshes

## Printable hardware

Eight project-specific STL exports are included: two handlebar-cover variants, a GPS antenna cover, display-glass protector, 5 V regulator cover, and three muffler pieces. Native/editable CAD, assemblies, STEP/Parasolid files, simulation projects, PCB component models, and 3MF project files remain private.

| Handlebar and electronics | Exhaust |
|---|---|
| [![Screen cover preview](docs/images/hardware/handlebar-cover-screen-rev2.png)](hardware/stl/handlebar/handlebar-cover-screen-rev2.stl) | [![Muffler lower-section preview](docs/images/hardware/muffler-bottom.png)](hardware/stl/exhaust/muffler-bottom.stl) |
| [![GPS antenna cover preview](docs/images/hardware/gps-antenna-cover.png)](hardware/stl/handlebar/gps-antenna-cover.stl) | [![Muffler upper-section preview](docs/images/hardware/muffler-top.png)](hardware/stl/exhaust/muffler-top.stl) |

See [the STL manifest](hardware/stl/README.md) for exact dimensions, triangle counts, hashes, source mapping, and safety notes.

## Verified software dependencies

- Arduino ESP32 core
- TinyGPSPlus
- U8g2
- Arduino SD and SPI libraries

The exact ESP32 board variant, GPS receiver model, display module, SD wiring, power conditioning, and motorcycle harness interfaces were not documented in the inspected files. Confirm voltage levels and pins against the real hardware before connecting anything to the motorcycle.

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
| Configured I2C SDA / SCL | 21 / 22 |

Note: the display implementation currently relies on the board's default `Wire` pins because the explicit `Wire.begin(SDA_PIN, SCL_PIN)` call is not active.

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

This code and the published meshes are experimental and not safety-rated. Do not use the display while riding, connect electronics to motorcycle circuits without proper automotive protection, or install printed exhaust parts without independent material, temperature, vibration, fit, and structural validation.

See [NOTICE.md](NOTICE.md). The original files had no license, so this publication does not add one.
