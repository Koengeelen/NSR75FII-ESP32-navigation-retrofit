# NSR75FII GPS controller PCB package

This directory contains the publication-approved manufacturing package for the custom GPS/navigation controller PCB. The private source workspace was inspected read-only; no editable PCB or CAD project is included here.

![PCB top and bottom fabrication views](../../docs/images/pcb/pcb-overview.png)

## Included artifacts

| Path | Purpose | Source date |
|---|---|---:|
| `schematic/nsr75fii-gps-controller-schematic.pdf` | One-page EasyEDA schematic, title-block revision V1.0 | 2025-07-18 |
| `fabrication/gerbers/` | 11 Gerber layers and 3 Excellon drill files | 2025-07-16 |
| `fabrication/nsr75fii-pcb-gerbers.zip` | Manufacturer-ready archive of those same 14 files | 2025-07-16 |
| `assembly/bom.csv` | 26 BOM line items / 53 total component instances | 2025-07-16 |
| `assembly/pick-and-place.csv` | 53 placements: 52 top, 1 bottom; 49 marked SMD | 2025-07-16 |
| `docs/images/pcb/` | Schematic preview and exact Gerber-derived top/bottom renders | Generated for publication |

The original BOM and placement workbooks were converted losslessly to UTF-8 CSV to remove generator/author metadata. Supplier names and part numbers are retained because they are functional assembly data, not endorsements.

## Board facts verified from the package

- Controller: Espressif `ESP32-S3-MINI-1-N8` module (`U1`).
- USB/UART: Silicon Labs `CP2102N-A02-GQFN28R` (`U2`) with Micro-USB connector and automatic reset/boot transistors.
- Logic rail: `AMS1117-3.3` (`U3`) from the `VCC_5V` rail.
- Storage: push-push microSD socket (`CARD1`) with an `SN74LVC125A` buffer (`U11`).
- External interfaces: one five-pin GPS header, two four-pin I2C headers, two six-pin sensor/power headers, and a three-direction physical switch.
- Maximum board-outline envelope: approximately 94.5 x 35.25 mm, derived from the Gerber outline coordinates.

## Manufacturing caution

The Gerbers, BOM and pick-and-place export are dated **2025-07-16**, while the schematic was updated **2025-07-18**. No fabrication receipt, revision history, electrical-rule report, assembly proof, or tested-board record was present. Confirm that the later schematic still matches the fabrication package before ordering.

The Gerber archive intentionally excludes EasyEDA's `FlyingProbeTesting.json` and generic `How-to-order-PCB.txt`. Neither is required to fabricate the PCB, and the latter is third-party documentation. The original `.xlsx` files are also omitted because they contained `jlceda` document-author metadata; the CSVs preserve the worksheet values without it.

See [the hardware architecture and wiring notes](../../docs/HARDWARE.md) before connecting power or peripherals.

## Visuals

| Top | Bottom |
|---|---|
| [![Top fabrication view](../../docs/images/pcb/pcb-top.png)](../../docs/images/pcb/pcb-top.png) | [![Bottom fabrication view](../../docs/images/pcb/pcb-bottom.png)](../../docs/images/pcb/pcb-bottom.png) |

These are publication renders generated directly from the copper, solder-mask, silkscreen and outline Gerbers. They are not photographs and do not prove assembly, fit, electrical correctness, or successful fabrication.
