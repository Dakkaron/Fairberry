# BBQ10 BLE Mainboard rev10 — Bluetooth version

This folder holds the KiCad project of the **Bluetooth (BLE) version** mainboard.
The original USB mainboard in `KiCad/FairberryMainboard/` is unchanged.

Overview of the whole Bluetooth version: [Documentation/Bluetooth/](../../Documentation/Bluetooth/README.md).

> **WARNING — charge current.** With the stock `R3` = 5.1 kΩ the external charger `U2` charges at about 196 mA
> (about 246 mA with the switch ON). Do **not** use a single small cell such as a 110 mAh cell as-is.
> Replace `R3` with 20 kΩ, or connect 3–4 such cells in parallel. See
> [Known issues](../../Documentation/Bluetooth/README.md#5-known-issues).

## Board

| Item | Value |
|---|---|
| Size | 66.6 × 36.0 mm · 2 layers · 0.8 mm thick · components on one side |
| MCU module | Seeed XIAO nRF52840 `102010448` (LCSC `C17209540`) — UF2 bootloader from the factory, USB-C, built-in charger |
| Parts | 15 placed + 1 not placed (`J3` cell solder pads) · 11 BOM lines |
| KiCad | 9 |

## Files

| Path | Content |
|---|---|
| `BBQ10_BLE_Mainboard.kicad_pro` / `.kicad_sch` / `.kicad_pcb` | KiCad project |
| `fp-lib-table` · `sym-lib-table` | Project library tables (point to `library/`) |
| `library/bbq10ble.kicad_sym` | Project symbols |
| `library/bbq10ble.pretty/` | Project footprints |
| `LICENSE` | CERN-OHL-P v2 — licence of this board design |
| `library/LICENSE-CC-BY-SA-4.0-Seeed-OPL.txt` | License of the Seeed XIAO footprint |
| `gerber/BBQ10_BLE_Mainboard-gerber.zip` | Gerber + drill files for JLCPCB |
| `cpl/BBQ10_BLE_Mainboard-BOM.csv` | BOM for JLCPCB assembly |
| `cpl/BBQ10_BLE_Mainboard-CPL.csv` | Component placement for JLCPCB assembly |

The three manufacturing files are the ones used for the actual order (2026-11-10):

| File | sha256 |
|---|---|
| `BBQ10_BLE_Mainboard-gerber.zip` | `7e7067fdf896ff203b614b38f23b26a194d59e7ebee2f151a1f8f4b9f536bd2f` |
| `BBQ10_BLE_Mainboard-BOM.csv` | `d03bdc2f7167ab56f086091e54e099d655c648eb4935e92ea9cf07ef89c13c3b` |
| `BBQ10_BLE_Mainboard-CPL.csv` | `91861fe7afa42851e1b1cbe3e7e75cd59c599b218cb8fdf1b77612efb3ae16b7` |

In the CPL, the `SW1` X and `U1` X coordinates were adjusted after the JLCPCB preview
(`SW1` X 3.75 · `U1` X 54.213). Keep this CPL when you order.

Checks on this revision: ERC 0 · DRC errors 0 · DRC warnings 7 · unrouted 0 · schematic/PCB mismatch 0.

## Bill of materials

| Ref | Part | LCSC | Purpose |
|---|---|---|---|
| U1 | Seeed XIAO nRF52840 `102010448` | `C17209540` | MCU · BLE · USB-C · built-in charger BQ25100 |
| J1 | BM14B(0.8)-24DS-0.4V(53) | `C3640874` | Keyboard flex connector (28 pins) |
| J3 | 2 through-hole solder pads (not placed) | — | Cell leads, hand soldered. Square = `+` · round = `−` |
| SW1 | MSK-12C02 | `C431540` | Power switch · **rated 50 mA** |
| SW2 | TS-1088-AR02016 | `C720477` | Reset → U1 bottom pad 17 |
| Q2 | AO3400A | `C347475` | Backlight low-side switch |
| R8, R9 | 47 Ω 0402 | `C25118` | Backlight LED current limit |
| R10 | 10 kΩ 0402 | `C25744` | Q2 gate pull-down |
| C1 | 10 µF 0603 | `C96446` | `BAT_SW` bulk |
| U2 | TP4054 SOT-23-5 | `C382138` | Charger while the switch is OFF · output goes straight to the cell |
| R3 | 5.1 kΩ 0402 | `C25905` | U2 charge current about 196 mA (see WARNING above) |
| C2, C3 | 10 µF 0603 | `C96446` | U2 input · output |
| Q3 | AO3400A | `C347475` | Holds reset while the switch is OFF |
| R11 | 1 MΩ 0402 | `C26083` | Q3 gate pull-down |

## Power

```mermaid
flowchart LR
  CELL["Cell · J3 · VBAT"] --> COM["SW1 common"]
  COM -->|"ON"| BATSW["BAT_SW<br/>U1 BAT+ · LED anode"]
  COM -->|"OFF"| OFF["PWR_OFF<br/>R11"]
  OFF --> Q3["Q3"]
  Q3 -->|"holds reset"| U1["U1 XIAO RST"]
  V5["U1 5V pin · VBUS_5V"] --> U2["U2 TP4054 · R3"]
  U2 -->|"direct to cell"| CELL
```

| State | Keyboard | Charge current | Current through `SW1` |
|---|---|---|---|
| OFF + USB | off | about 196 mA (`U2`) | about 0 |
| ON + USB | on | about 246 mA (`U2` 196 + module 50) | module charging, 50 mA max |
| OFF, no USB | off | — | cell drain about 7 µA |
| ON, no USB | on | — | module + backlight, about 30 mA max |

- Firmware can only be flashed with `SW1` ON. With `SW1` OFF, `Q3` holds the module in reset.
- Firmware must not drive P0.13 LOW. LOW sets module charging to 100 mA, above the 50 mA rating of `SW1`.

## Pin assignment

| Signal | J1 pin | XIAO pin | nRF52840 |
|---|---|---|---|
| COL1 · COL2 · COL3 · COL4 · COL5 | 7 · 9 · 10 · 17 · 19 | NFC2 · D8 · D9 · D0 · D2 | P0.10 · P1.13 · P1.14 · P0.02 · P0.28 |
| ROW1 · ROW2 · ROW3 · ROW4 | 6 · 8 · 18 · 20 | NFC1 · D7 · D1 · D3 | P0.09 · P1.12 · P0.03 · P0.29 |
| ROW5 · ROW6 · ROW7 | 21 · 22 · 27 | D4 · D5 · D6 | P0.04 · P0.05 · P1.11 |
| BL_PWM | — | D10 | P1.15 |
| RESET_N | — (`SW2` · `Q3`) | bottom pad 17 (RST) | — |
| BAT_SW | 24 · 26 (LED anode) | bottom pad 19 (BAT+) | — |
| VBUS_5V | — (`U2` input) | 14 (5V) | — |

## Mechanical

| Item | Value |
|---|---|
| USB-C | The XIAO module's own USB-C. Its face is flush with the east edge `x 66.600`, centre `y 24.89` |
| XIAO module | x 44.135–65.090 · y 16.000–33.800 · height not measured (about 4.5 mm estimated) |
| Antenna keep-out | Front of and under the module, x 41.1–48.1 · y 18.5–27.9, both sides. Overlaps the cell area on the other side by 64.7 mm² |
| `J3` pads | `+` (45.6, 6.0) · `−` (49.6, 6.0) · pitch 4.0 mm · drill 0.7 mm |

## License

This board design is licensed under the **CERN Open Hardware Licence Version 2 - Permissive**
(CERN-OHL-P v2, [`LICENSE`](LICENSE)), as printed on the board silkscreen. It was designed from scratch
and does not reuse Fairberry circuits, so the repository's root CC BY-NC-SA 4.0 licence does not apply
to this folder. See also [License](../../Documentation/Bluetooth/README.md#9-license) in the overview.

The Seeed XIAO footprint in `library/bbq10ble.pretty/XIAO-nRF52840-SMD.kicad_mod` is based on Seeed's
Open Parts Library and stays under CC BY-SA 4.0 (`library/LICENSE-CC-BY-SA-4.0-Seeed-OPL.txt`).
