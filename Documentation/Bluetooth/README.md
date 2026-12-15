# Fairberry — Bluetooth version (BBQ10 BLE rev10)

<img alt="BBQ10 BLE mainboard rev10, component side" src="../../Images/Bluetooth/render-top.png" width="600">

## 1. What is this

This is a **wireless (Bluetooth LE) variant** of the Fairberry BlackBerry Q10 keyboard.
It uses the same BlackBerry Q10 keyboard module, but replaces the USB mainboard with a new board
built around the **Seeed XIAO nRF52840** module, a small Li-Po cell and [ZMK](https://zmk.dev) firmware.

The original Fairberry project — its idea, the Q10 keyboard key mapping and the USB design — is by
[Dakkaron](https://github.com/Dakkaron/Fairberry). The original USB version in this repository is unchanged;
everything for the Bluetooth version is in separate `Bluetooth/` subfolders.

## 2. Where the files are

| Folder | Content |
|---|---|
| [`KiCad/Bluetooth/`](../../KiCad/Bluetooth/README.md) | KiCad 9 project, libraries, Gerber, BOM, CPL, BOM table, pinout, power design |
| [`BBQ10/Bluetooth/`](../../BBQ10/Bluetooth/README.md) | ZMK firmware configuration (shield `bbq10_ble`), build and flash instructions |
| [`BBQ10/Bluetooth/docs/pairing.md`](../../BBQ10/Bluetooth/docs/pairing.md) | Pairing, profiles, status LED |
| [`BBQ10/Bluetooth/docs/keymap.md`](../../BBQ10/Bluetooth/docs/keymap.md) | Keymap and layers |
| [`Images/Bluetooth/`](../../Images/Bluetooth/README.md) | Board renders |
| Release [`ble-rev10`](https://github.com/sookigom-co/Fairberry/releases/tag/ble-rev10) | Prebuilt firmware (`.uf2`) |

There is no case design for the Bluetooth board yet, so there is no `Case/Bluetooth/` folder.

## 3. Differences from the USB version

| | USB version (original) | Bluetooth version (rev10) |
|---|---|---|
| Connection to the phone | USB-C cable / plug | Bluetooth LE (USB-C also works as a wired keyboard) |
| Controller | Arduino-based mainboard (see `Documentation/Hardware_Fairberry_Mainboard.md`) | Seeed XIAO nRF52840 module |
| Power | From the phone over USB | Own Li-Po cell, charged over the module's USB-C |
| Firmware | Arduino sketch in `BBQ10/` | ZMK in `BBQ10/Bluetooth/` |
| Firmware update | Arduino IDE / programmer | Drag-and-drop `.uf2` (factory UF2 bootloader, no debugger needed) |
| Host devices | 1 | Up to 5 paired devices, switchable from the keyboard |
| Board size | see `KiCad/FairberryMainboard/` | 66.6 × 36.0 mm · 2 layers · 0.8 mm |

## 4. Status

Tested on the first assembled boards (received 2026-11-25):

| Item | Result |
|---|---|
| Flashing `.uf2` over USB | Works |
| Bluetooth connection (`BBQ10 BLE`) | Works |
| Key input (35 keys) | Works |
| Korean/English switch on macOS (`Ctrl`+`Space`) | Works |
| Reset button `SW2` | Works |

Not tested yet:

| Item | Note |
|---|---|
| Backlight | PWM waveform, off when idle, brightness without a cell |
| Battery level report | Accuracy not checked |
| Bluetooth signal strength | The cell overlaps the antenna keep-out on the other side (64.7 mm²) |
| Switching between 5 paired devices, clearing, status LED colours | Firmware built and pin-checked; not tried on hardware |
| Module height | Needed for a case design; about 4.5 mm estimated |
| Fit in the existing Fairberry case | Not checked |
| `SW1` durability | JLCPCB reported low solder volume on some pads (via-in-pad); no open joints |

## 5. Known issues

> **WARNING — charge current is too high for a single small cell.**
> With the stock `R3` = 5.1 kΩ the external charger `U2` (TP4054) charges at about 196 mA with the switch OFF,
> and about 246 mA with the switch ON (196 mA + 50 mA from the module's own charger).
> With one 110 mAh cell (for example CL 301230) that is about 1.8 C / 2.2 C, roughly twice the usual 1 C limit.
>
> Do one of the following before charging:
> - replace `R3` with **20 kΩ** (one 110 mAh cell → about 0.45 C OFF / 0.91 C ON), or
> - connect **3–4** 110 mAh cells in parallel (3 cells → 0.59 C / 0.75 C), or
> - use a larger cell (the board was designed around a 302550 cell of about 400 mAh).
>
> Do not leave a single 110 mAh cell charging unattended with the stock `R3`.

| # | Issue | Workaround |
|---|---|---|
| 1 | Charge current (above) | Change `R3` or the cell |
| 2 | `$` key (`LANG_HANGEUL`) does nothing on macOS | Use `Ctrl`+`Space` (`mic` → `space`) |
| 3 | Via-in-pad on several pads (C1 · C2 · C3 · R8 · R10 · Q3 · SW1 · U1 · J1) gives less solder | Inspect `SW1` after assembly; to be removed in the next revision |
| 4 | No case design for this board | — |

## 6. How to build

### 6.1 Order the board

1. Upload `KiCad/Bluetooth/gerber/BBQ10_BLE_Mainboard-gerber.zip` to JLCPCB. 2 layers, **0.8 mm** thickness.
2. Select PCB assembly (top side). Upload `KiCad/Bluetooth/cpl/BBQ10_BLE_Mainboard-BOM.csv` and `...-CPL.csv`.
3. Check the placement preview, in particular `U1` (XIAO module) and `SW1` (power switch).
4. `U1` is supplied with two 7-pin headers. Only the module is surface mounted; the headers are not used.
5. `J3` is not placed. It is a pair of solder pads for the cell leads.

### 6.2 Bring-up

You need a multimeter, a USB-C **data** cable (charge-only cables do not show the UF2 drive), a soldering iron,
and a Li-Po cell with protection circuit and wire leads.

1. **Visual check.** `U1` has no pin headers and its USB-C is flush with the board edge. `J1` (0.4 mm pitch) has no solder bridges. `SW1` legs are well covered with solder.
2. **Short check without power.** Measure to GND (USB-C shell): `U1` 5V pin (14) or `C2`, the cell `+` pad, and `C1`. All should be several kΩ or more. Stop if any is below 10 Ω.
3. **First power, USB only, no cell.** Set `SW1` to ON (with OFF, the module is held in reset and nothing appears). Plug in USB. No part should get hot.
4. **UF2 drive.** Press reset twice within 0.5 s (`SW2` or the module's own button). A USB drive appears. Check `INFO_UF2.TXT` shows SoftDevice `S140` 7.x.
5. **Flash firmware.** See section 7.
6. **Keyboard test.** Unplug USB, connect the Q10 keyboard flex to `J1`, plug USB back in and press every key. If a whole row or column fails, check the NFC pin setting (ROW1 / COL1 use the NFC pins).
7. **Switch test.** `SW1` ON + USB → `SW2` press: the keyboard re-enumerates. `SW1` OFF + USB: the keyboard disappears (intended). `SW1` ON again: it comes back.
8. **Bluetooth.** Power from a wall charger (when connected to a computer, output goes to USB) and pair `BBQ10 BLE` — see section 8.
9. **Cell.** Read the [Known issues](#5-known-issues) first. Unplug USB and set `SW1` OFF. The pads are on the **back** (cell side): **square = `+`**, **round = `−`**, marked `+` `−` `CELL` on the silkscreen. Check the cell polarity with a multimeter and solder one lead at a time.

> **WARNING —** reversing the cell polarity damages the charger and the module.

## 7. Flashing firmware

1. Download a `.uf2` from the Release [`ble-rev10`](https://github.com/sookigom-co/Fairberry/releases/tag/ble-rev10). `bbq10-ble-rev10-pairing.uf2` is the default.
2. Set `SW1` to ON and connect USB-C.
3. Press reset twice within 0.5 s. A UF2 drive appears.
4. Drag the `.uf2` file onto the drive. The drive disappears and the board restarts as a keyboard. A "disk not ejected properly" warning on macOS is normal.

Later updates: the `&bootloader` key on the NAV layer opens the UF2 drive without pressing reset.
Do not flash generic XIAO ZMK builds: the pin assignment is different, and wrong handling of P0.13 can exceed
the 50 mA rating of `SW1`. Build instructions are in [`BBQ10/Bluetooth/`](../../BBQ10/Bluetooth/README.md).

## 8. Pairing and usage

- The keyboard advertises as **`BBQ10 BLE`** and remembers up to 5 devices.
- Left `shift` + right `shift` → NAV layer, then `B` → BT layer. `W` `E` `R` `S` `D` select profiles 1–5.
- Hold `C` for 1 s to clear the current profile; hold `A` for 3 s to clear all.
- The RGB LED on the module blinks blue (connected), green (empty) or red (registered, not connected) N times for profile N.
- Korean/English switch: `$` sends `LANG_HANGEUL`; on macOS use `Ctrl`+`Space` (`mic` → `space`).

Full details: [pairing.md](../../BBQ10/Bluetooth/docs/pairing.md) and [keymap.md](../../BBQ10/Bluetooth/docs/keymap.md).

## 9. License

| Part | License |
|---|---|
| Original Fairberry (everything outside the `Bluetooth/` folders) | CC BY-NC-SA 4.0 — root [`LICENSE`](../../LICENSE) |
| `KiCad/Bluetooth/` (rev10 board design: KiCad project, Gerbers, BOM, CPL) | **CERN-OHL-P v2** — [`KiCad/Bluetooth/LICENSE`](../../KiCad/Bluetooth/LICENSE). The same licence is printed on the board silkscreen |
| `Documentation/Bluetooth/` · `Images/Bluetooth/` | CC BY-NC-SA 4.0 — root [`LICENSE`](../../LICENSE) |
| Seeed XIAO footprint (`KiCad/Bluetooth/library/bbq10ble.pretty/XIAO-nRF52840-SMD.kicad_mod`) | CC BY-SA 4.0 (Seeed Open Parts Library) — `KiCad/Bluetooth/library/LICENSE-CC-BY-SA-4.0-Seeed-OPL.txt` |
| `BBQ10/Bluetooth/` (ZMK firmware configuration) | **MIT** — `BBQ10/Bluetooth/LICENSE`, `BBQ10/Bluetooth/NOTICE` |
