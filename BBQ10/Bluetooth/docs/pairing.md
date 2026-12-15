# Bluetooth pairing

The keyboard remembers **5 devices**. Each device uses one profile. Keys go to the device of the
selected profile only; selecting another profile switches to that device immediately.

## 1. Entering the BT layer

1. Press left `shift` and right `shift` together → NAV layer.
2. Press `B` → BT layer.
3. When done, press `sym` or `Q` → back to the base layer.

## 2. BT layer keys

| Key | Action |
|---|---|
| `W` `E` `R` `S` `D` | Select profile 1 · 2 · 3 · 4 · 5 (same keys as the digits 1–5 printed on the keycaps) |
| Hold `shift` + `W`–`D` | Disconnect that profile only. Pairing data is kept |
| `N` / `P` | Next / previous profile |
| Hold `C` for **1 s or longer** | Clear the pairing data of the current profile |
| Hold `A` for **3 s or longer** | Clear the pairing data of all 5 profiles |
| `U` / `B` / `T` | Output to USB / to BLE / toggle |
| `I` | Show the current status on the LED again |

A short press of `C` or `A` does nothing. They only act when held, to prevent accidental clearing.

The NAV layer also has the most used keys: `Z` previous profile · `C` next profile · `X` USB/BLE toggle.

## 3. Pairing a new device

1. On the BT layer, select an empty profile. The LED blinks **green** N times for an empty profile N.
2. On the device, open the Bluetooth settings and select `BBQ10 BLE`.
3. When connected, the LED blinks **blue** N times.

To put another device on a profile already in use, hold `C` for 1 s on that profile, then start from step 1.

## 4. Re-pairing

If the device "forgets" the keyboard and pairs again, there is no need to clear the keyboard side.
The old pairing data of the same profile is overwritten (`CONFIG_BT_SMP_ALLOW_UNAUTH_OVERWRITE`).

## 5. Status LED (RGB LED on the XIAO module)

| Pattern | Meaning |
|---|---|
| Blue, N short blinks | Profile N — connected |
| Green, N short blinks | Profile N — empty, waiting for a new device |
| Red, N short blinks | Profile N — a device is registered but not connected now (device Bluetooth off or out of range) |
| Green, 1 long blink | Output is USB |

The LED only blinks when the status changes (profile select, connect, disconnect, output switch) and
when `I` is pressed. It is not lit continuously, so the battery impact is negligible. Whether the LED
is visible from outside depends on the case.

## 6. Passkey variant (`bbq10-ble-rev10-pairing-passkey.uf2`)

The default firmware connects after you press the confirm button on the device. With the passkey
variant, the device shows a 6-digit number when pairing and you must **type it on the keyboard**.
This prevents someone from silently pairing the keyboard to their own device.

How to type: tap `sym` twice to lock the number layer, type the 6 digits, then `enter`. Keycap digits are
`W`=1 `E`=2 `R`=3 `S`=4 `D`=5 `F`=6 `Z`=7 `X`=8 `C`=9 `mic`=0. If you make a mistake, type all 6 digits
again before `enter`; only the last 6 are used. To cancel, use `Q` (`Esc`) on the NAV layer.

Devices that cannot display a number fall back to confirm-button pairing as defined by the Bluetooth
specification. Host implementations differ, and this variant has not been tested on every device.
If pairing fails, use the default firmware.
