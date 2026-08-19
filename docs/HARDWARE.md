# Hardware architecture and wiring

This document reconciles the published firmware with the July 2025 schematic and manufacturing exports. Statements marked **verified** come directly from those files. Anything not present in the inspected project is called out as unknown.

![NSR75FII GPS controller schematic](images/pcb/schematic-overview.png)

## System architecture

```mermaid
flowchart LR
    Bike["Motorcycle electrical system"] --> Reg5["External protected 5 V regulator"]
    USB["Micro-USB"] --> UART["CP2102N USB/UART"]
    Reg5 --> Rail5["VCC_5V"]
    Rail5 --> Reg33["AMS1117-3.3"]
    Reg33 --> ESP["ESP32-S3-MINI-1-N8"]
    UART --> ESP
    GPS["3.3 V GPS receiver"] <-->|"UART"| ESP
    Display["I2C display"] <-->|"SDA / SCL"| ESP
    SD["microSD socket"] <-->|"buffered SPI"| ESP
    Controls["3-position active-low switch"] --> ESP
    Sensors["S1-S8 headers"] --> ESP
```

The board provides the 3.3 V controller, peripheral connectors, USB-to-UART bridge, microSD socket, and physical switch. **The schematic does not show an onboard 12 V-to-5 V converter.** `VCC_5V` must therefore come from USB or a suitable external regulator. Automotive power protection, fusing, reverse-polarity protection, transient suppression, waterproofing, and harness design were not documented in the inspected package.

## ESP32 signal map

| PCB signal | ESP32-S3 GPIO | Hardware destination | Published firmware use |
|---|---:|---|---|
| `IND` | 5 | Indicator LED through R13 | `IND_LED = 5` |
| `SDA` | 8 | Both I2C headers | Display I2C; see discrepancy below |
| `SCL` | 9 | Both I2C headers | Display I2C; see discrepancy below |
| `RX_GPS` | 17 | GPS header RX-side net | Firmware UART TX pin is 17 |
| `TX_GPS` | 18 | GPS header TX-side net | Firmware UART RX pin is 18 |
| `CS` | 34 | microSD chip select | `SD_CS_PIN = 34` |
| `MOSI` | 35 | microSD SPI through U11 | `SD_MOSI_PIN = 35` |
| `SCK` | 36 | microSD SPI through U11 | `SD_SCK_PIN = 36` |
| `MISO` | 37 | microSD SPI through U11 | `SD_MISO_PIN = 37` |
| `BTN3` | 39 | Main physical switch | Firmware `Next` |
| `BTN2` | 40 | Main physical switch | Firmware `Action / Mode` |
| `BTN1` | 41 | Main physical switch | Firmware `Previous` |
| `S1`, `S2`, `S3` | 1, 2, 3 | Six-pin sensor header U13 | Not used by published modular firmware |
| `S4`, `S5`, `S6` | 4, 6, 7 | Six-pin sensor header U12 | Not used by published modular firmware |
| `S7`, `S8` | 11, 12 | Six-pin sensor header U12 | Not used by published modular firmware |
| `VBAT` | 14 | 12 V divider sense node | Not used by published modular firmware |

The GPS names follow the schematic nets. The connection is correctly crossed for UART operation: the receiver's transmit signal reaches ESP32 GPIO18, configured as the firmware's RX pin; ESP32 GPIO17, configured as TX, reaches the receiver's receive signal.

## External connector pinouts

Pin numbering below follows the schematic symbol, not a photographed connector orientation. Verify pin 1 on the physical PCB before making a cable.

### GPS header H1 — five pins

| Pin | Signal |
|---:|---|
| 1 | 3.3 V |
| 2 | GND |
| 3 | `TX_GPS` |
| 4 | `RX_GPS` |
| 5 | PPS, present at the header but not connected to the ESP32 in the schematic |

The GPS receiver manufacturer/model, antenna requirements, current draw, and PPS voltage tolerance were not documented.

### I2C headers U7 and U8 — four pins each

| Pin | Signal |
|---:|---|
| 1 | SCL / GPIO9 |
| 2 | SDA / GPIO8 |
| 3 | 3.3 V |
| 4 | GND |

Both connectors share the same bus. The schematic does not show dedicated I2C pull-up resistors, so confirm whether the attached display/module supplies them.

### Sensor/power header U13 — six pins

| Pin | Signal |
|---:|---|
| 1 | GND |
| 2 | Raw 12 V label from schematic |
| 3 | 3.3 V |
| 4 | S1 / GPIO1 |
| 5 | S2 / GPIO2 |
| 6 | S3 / GPIO3 |

### Sensor/power header U12 — six pins

| Pin | Signal |
|---:|---|
| 1 | S4 / GPIO4 |
| 2 | S5 / GPIO6 |
| 3 | S6 / GPIO7 |
| 4 | S7 / GPIO11 |
| 5 | S8 / GPIO12 |
| 6 | `BAT_5V`, connected to `VCC_5V` through Schottky diode D5 |

### Main switch SW4

`BTN1`, `BTN2`, and `BTN3` each have a 1 kΩ pull-up to 3.3 V and are switched to GND, so the controls are electrically active-low. This matches the published button handler's use of `INPUT_PULLUP` and falling-edge presses.

## Firmware/schematic discrepancy: I2C pins

The PCB schematic routes SDA/SCL to **GPIO8/GPIO9**. The published `config.h` declares **GPIO21/GPIO22**, but the current display implementation does not call `Wire.begin(SDA_PIN, SCL_PIN)`; it relies on the selected Arduino board definition's default I2C pins. This may happen to match GPIO8/GPIO9 for some ESP32-S3 definitions, but it is not explicit or portable. Resolve the discrepancy and perform a continuity check before flashing hardware.

## Power and electrical warnings

1. The `BAT_LVL` schematic shows 12 V feeding `VBAT` through 10 kΩ, with 40 kΩ from `VBAT` to ground. As drawn, that produces about **9.6 V at `VBAT` from a 12 V input**, far above a 3.3 V ESP32 ADC input. At motorcycle charging voltage it would be higher. Treat this circuit as unsafe until the resistor values, connectivity, and intended input range are independently verified and corrected.
2. An AMS1117-3.3 creates the 3.3 V rail from `VCC_5V`; it is not an automotive 12 V regulator. Do not apply motorcycle battery voltage to `VCC_5V`.
3. USB VBUS and `VCC_5V` are joined through a Schottky diode. Confirm backfeed behavior and the intended power-source priority before using USB while the motorcycle supply is connected.
4. The published files contain no fuse specification, load-dump protection, reverse-polarity protection, ignition transient suppression, EMC validation, environmental sealing, or vibration qualification.

## What remains unverified

- GPS receiver model and its connector orientation
- exact display controller/module and I2C address
- populated-board photographs, bring-up notes, test results, or measured rail voltages
- whether the 2025-07-18 schematic is electrically identical to the 2025-07-16 Gerber/BOM/PnP set
- external 5 V regulator circuit and connection to the motorcycle harness
- finished enclosure clearances with an assembled PCB and cables

Do not order, assemble, or connect this board solely from this repository without an independent schematic/PCB review and bench testing from a current-limited isolated supply.
