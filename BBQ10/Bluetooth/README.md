# BBQ10 BLE — ZMK firmware configuration (Bluetooth version, rev10)

This folder holds the firmware for the **Bluetooth (BLE) version** of the Fairberry keyboard.
It is a [ZMK](https://zmk.dev) shield definition and keymap. The original USB firmware in the
parent folder `BBQ10/` is unchanged and is not used by the Bluetooth board.

Overview of the whole Bluetooth version: [Documentation/Bluetooth/](../../Documentation/Bluetooth/README.md).

- Build target: board `xiao_ble//zmk` + shield `bbq10_ble`
- MCU: Seeed XIAO nRF52840 (`102010448`, nRF52840 QIAA), factory UF2 bootloader + SoftDevice S140 7.x
- Keyboard: BlackBerry Q10 keyboard module, 7 rows × 5 columns = 35 keys, no diodes
- Outputs: USB HID + BLE (5 profiles = 5 host devices), BLE name `BBQ10 BLE`
- Pairing: profile select / cycle / disconnect / hold-to-clear / re-pair overwrite / RGB status LED / passkey variant — see [`docs/pairing.md`](docs/pairing.md)
- Hardware revision: **rev10** — [KiCad/Bluetooth/](../../KiCad/Bluetooth/README.md)
- License: MIT (`LICENSE`, `NOTICE`) — this folder only

## Prebuilt firmware

Ready-to-flash `.uf2` files are attached to the GitHub Release **Fairberry BLE rev10** (tag `ble-rev10`).

| File | Use |
|---|---|
| `bbq10-ble-rev10-pairing.uf2` | **Default.** Confirm-button pairing |
| `bbq10-ble-rev10-pairing-passkey.uf2` | Optional. 6-digit passkey is typed on the keyboard when pairing |
| `bbq10-ble-rev10-basic.uf2` | Previous build without the pairing layer |
| `bbq10-ble-rev10-matrix-diag.uf2` | Diagnostics. Logs key matrix positions over USB serial |

## Layout

| Path | Content |
|---|---|
| `boards/shields/bbq10_ble/bbq10_ble.overlay` | Matrix, backlight, NFC pin switch, disables `xiao_ble` default buses |
| `boards/shields/bbq10_ble/bbq10_ble-layouts.dtsi` | Physical layout for ZMK Studio (35 keys) |
| `boards/shields/bbq10_ble/bbq10_ble.keymap` | Shield default keymap |
| `boards/shields/bbq10_ble/bbq10_ble.conf` | Shield Kconfig (PWM, LED_PWM, `EXT_POWER` off) |
| `config/bbq10_ble.keymap` | User keymap (the one used by the build) |
| `config/bbq10_ble.conf` | User Kconfig |
| `zephyr/module.yml` | Exposes this folder as a Zephyr module (`board_root`, `dts_root`, `snippet_root`, sources) |
| `src/bt_status_led.c` | Blinks profile / connection / output status on the XIAO RGB LED |
| `src/behaviors/behavior_bt_status.c` · `dts/bindings/` | `&bt_status` behavior that shows the status again |
| `snippets/bbq10-ble-passkey/` | Variant that requires a 6-digit passkey typed on the keyboard |
| `docs/pairing.md` | Pairing how-to and LED codes |
| `docs/keymap.md` | Keymap tables and matrix ↔ physical position map |

## Build

Create the `west` workspace in a **separate directory**, not inside this folder.
The `zephyr/module.yml` here would collide with the `zephyr/` clone that `west` fetches.

```sh
mkdir ws && cd ws
cp -R /path/to/Fairberry/BBQ10/Bluetooth/config .
west init -l config
west update
west zephyr-export

# Default
west build -s zmk/app -d build/uf2 -b xiao_ble/nrf52840/zmk -- \
  -DSHIELD=bbq10_ble \
  -DZMK_CONFIG=/path/to/Fairberry/BBQ10/Bluetooth/config \
  -DZMK_EXTRA_MODULES=/path/to/Fairberry/BBQ10/Bluetooth

# Passkey variant
west build -s zmk/app -d build/passkey -b xiao_ble/nrf52840/zmk -S bbq10-ble-passkey -- \
  -DSHIELD=bbq10_ble \
  -DZMK_CONFIG=/path/to/Fairberry/BBQ10/Bluetooth/config \
  -DZMK_EXTRA_MODULES=/path/to/Fairberry/BBQ10/Bluetooth

# Matrix diagnostics (key position log over USB serial)
west build -s zmk/app -d build/diag -b xiao_ble/nrf52840/zmk -S zmk-usb-logging -- \
  -DSHIELD=bbq10_ble \
  -DZMK_CONFIG=/path/to/Fairberry/BBQ10/Bluetooth/config \
  -DZMK_EXTRA_MODULES=/path/to/Fairberry/BBQ10/Bluetooth
```

The output is `build/*/zephyr/zmk.uf2`. `build.yaml` lists the three variants for ZMK's
`build-user-config` GitHub workflow, but that workflow expects the config at the root of a
repository, so it does not run from this subfolder. Copy this folder into its own repository
if you want automatic builds.

## Flashing

1. Set the power switch `SW1` to **ON** and connect USB-C. With `SW1` OFF, `Q3` holds the module in reset and even the bootloader does not start.
2. Press reset (`SW2`) twice within 0.5 s. A UF2 USB drive appears.
3. Open `INFO_UF2.TXT` on the drive and check that the `SoftDevice` line says `S140` 7.x. Do not flash if it does not.
4. Copy the `.uf2` file to the drive. The drive disappears and the board restarts as a keyboard.

For later updates, the `&bootloader` key on the NAV layer replaces step 2.

## Hardware assumptions

| Item | Value |
|---|---|
| Matrix | `col2row`, 5 column outputs / 7 row inputs, internal pull-down on rows. ROW1 = P0.09 and COL1 = P0.10 are NFC pins, switched to GPIO with `&uicr { nfct-pins-as-gpios; }` |
| Debounce | 10 ms press / 10 ms release |
| Backlight | One channel `BL_PWM` = P1.15 (D10), `&pwm0` channel 0, 1 kHz, polarity NORMAL, low-side N-FET. No pinctrl inversion (idle LOW = off). Off at boot |
| Battery | As defined by `xiao_ble` — AIN7 (P0.31), divider 510 kΩ / 1510 kΩ, measurement switch P0.14 open-drain active LOW |
| P0.13 | Never touched by the firmware. LOW would set module charging to 100 mA and exceed the 50 mA rating of `SW1` |
| P0.14 | Never driven HIGH (battery measurement switch, open-drain) |
| Reset | P0.18, `gpio-as-nreset` (`xiao_ble` definition) |
| Partitions | SoftDevice 0x00000–0x27000 · app 0x27000 · storage 0xEC000 · bootloader 0xF4000. UF2 family `0xADA52840` |
| `EXT_POWER` | None (`CONFIG_ZMK_EXT_POWER=n`) |
| Status LED | XIAO module RGB LED — red P0.26 · green P0.30 · blue P0.06, active LOW (`led0`–`led2`) |

`i2c1` (D4, D5) and `spi2` (D8, D9, D10), enabled by default in `xiao_ble`, overlap the matrix
and backlight pins and are disabled by the shield. `uart0` (D6, D7) is already disabled by `xiao_ble//zmk`.

## License boundary

This folder is MIT licensed, separate from the CC BY-NC-SA 4.0 license of the original Fairberry files
and the CERN-OHL-P v2 license of the Bluetooth board design (`KiCad/Bluetooth/`).
No Fairberry code or circuit is used in this firmware. The only things taken from Fairberry are facts
about third-party hardware — which Q10 matrix position is which key — and a description of the
user-facing behaviour of its firmware. These were reimplemented with stock ZMK behaviours.
See `NOTICE`.
