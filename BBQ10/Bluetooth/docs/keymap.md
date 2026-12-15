# BBQ10 BLE keymap

## 1. Electrical matrix to physical layout

The keyboard module is 7 rows × 5 columns = 35 keys. ZMK key positions are row-major: `(row-1) × 5 + (col-1)`.

| Position | Electrical ROW/COL | Q10 key | Physical row | Physical slot |
|---|---|---|---|---|
| 0 | ROW1 / COL1 | `Q` | 1 | 0 |
| 1 | ROW1 / COL2 | `E` | 1 | 2 |
| 2 | ROW1 / COL3 | `R` | 1 | 3 |
| 3 | ROW1 / COL4 | `U` | 1 | 6 |
| 4 | ROW1 / COL5 | `O` | 1 | 8 |
| 5 | ROW2 / COL1 | `W` | 1 | 1 |
| 6 | ROW2 / COL2 | `S` | 2 | 1 |
| 7 | ROW2 / COL3 | `G` | 2 | 4 |
| 8 | ROW2 / COL4 | `H` | 2 | 5 |
| 9 | ROW2 / COL5 | `L` | 2 | 8 |
| 10 | ROW3 / COL1 | `sym` | 4 | 0 |
| 11 | ROW3 / COL2 | `D` | 2 | 2 |
| 12 | ROW3 / COL3 | `T` | 1 | 4 |
| 13 | ROW3 / COL4 | `Y` | 1 | 5 |
| 14 | ROW3 / COL5 | `I` | 1 | 7 |
| 15 | ROW4 / COL1 | `A` | 2 | 0 |
| 16 | ROW4 / COL2 | `P` | 1 | 9 |
| 17 | ROW4 / COL3 | `shift(R)` | 4 | 4 |
| 18 | ROW4 / COL4 | `enter` | 3 | 9 |
| 19 | ROW4 / COL5 | `backspace` | 2 | 9 |
| 20 | ROW5 / COL1 | `alt` | 4 | 1 |
| 21 | ROW5 / COL2 | `X` | 3 | 2 |
| 22 | ROW5 / COL3 | `V` | 3 | 4 |
| 23 | ROW5 / COL4 | `B` | 3 | 5 |
| 24 | ROW5 / COL5 | `$` | 3 | 8 |
| 25 | ROW6 / COL1 | `space` | 4 | 2 |
| 26 | ROW6 / COL2 | `Z` | 3 | 1 |
| 27 | ROW6 / COL3 | `C` | 3 | 3 |
| 28 | ROW6 / COL4 | `N` | 3 | 6 |
| 29 | ROW6 / COL5 | `M` | 3 | 7 |
| 30 | ROW7 / COL1 | `mic` | 4 | 3 |
| 31 | ROW7 / COL2 | `shift(L)` | 3 | 0 |
| 32 | ROW7 / COL3 | `F` | 2 | 3 |
| 33 | ROW7 / COL4 | `J` | 2 | 6 |
| 34 | ROW7 / COL5 | `K` | 2 | 7 |

The physical layout is row 1: 10 keys / row 2: 10 keys / row 3: 10 keys / row 4 (thumb row): 5 keys.
26 letters plus 9 special keys (`sym` `alt` `space` `mic` `shift` ×2 `enter` `backspace` `$`) add up to exactly 35,
which cross-checks the mapping against the real Q10 layout.

## 2. Keymap by layer

### BASE — default

| | COL1 | COL2 | COL3 | COL4 | COL5 |
|---|---|---|---|---|---|
| **ROW1** | `&kp Q` | `&kp E` | `&kp R` | `&kp U` | `&kp O` |
| **ROW2** | `&kp W` | `&kp S` | `&kp G` | `&kp H` | `&kp L` |
| **ROW3** | `&sym_key SYM SYM` | `&kp D` | `&kp T` | `&kp Y` | `&kp I` |
| **ROW4** | `&kp A` | `&kp P` | `&sk RSHFT` | `&kp RET` | `&kp BSPC` |
| **ROW5** | `&sk LALT` | `&kp X` | `&kp V` | `&kp B` | `&kp LANG_HANGEUL` |
| **ROW6** | `&kp SPACE` | `&kp Z` | `&kp C` | `&kp N` | `&kp M` |
| **ROW7** | `&sk LCTRL` | `&sk LSHFT` | `&kp F` | `&kp J` | `&kp K` |

### SYM — symbols and digits

| | COL1 | COL2 | COL3 | COL4 | COL5 |
|---|---|---|---|---|---|
| **ROW1** | `&kp HASH` | `&kp N2` | `&kp N3` | `&kp UNDER` | `&kp PLUS` |
| **ROW2** | `&kp N1` | `&kp N4` | `&kp FSLH` | `&kp COLON` | `&kp DQT` |
| **ROW3** | `&tog SYM` | `&kp N5` | `&kp LPAR` | `&kp RPAR` | `&kp MINUS` |
| **ROW4** | `&kp STAR` | `&kp AT` | `&sk RSHFT` | `&kp RET` | `&kp BSPC` |
| **ROW5** | `&kp TAB` | `&kp N8` | `&kp QMARK` | `&kp EXCL` | `&kp DLLR` |
| **ROW6** | `&kp SPACE` | `&kp N7` | `&kp N9` | `&kp COMMA` | `&kp DOT` |
| **ROW7** | `&kp N0` | `&sk LSHFT` | `&kp N6` | `&kp SEMI` | `&kp SQT` |

### NAV — cursor and system

| | COL1 | COL2 | COL3 | COL4 | COL5 |
|---|---|---|---|---|---|
| **ROW1** | `&kp ESC` | `&kp PG_UP` | `&kp HOME` | `&kp PG_DN` | `&kp END` |
| **ROW2** | `&kp UP` | `&kp DOWN` | `&kp TAB` | `&kp INS` | `&kp DEL` |
| **ROW3** | `&tog NAV` | `&kp RIGHT` | `&studio_unlock` | `&bootloader` | `&sys_reset` |
| **ROW4** | `&kp LEFT` | `&kp C_PP` | `&sk RSHFT` | `&kp RET` | `&kp BSPC` |
| **ROW5** | `&sk LALT` | `&out OUT_TOG` | `&kp C_VOL_DN` | `&to BT` | `&kp LANG_HANGEUL` |
| **ROW6** | `&kp SPACE` | `&bt BT_PRV` | `&bt BT_NXT` | `&kp C_MUTE` | `&kp C_VOL_UP` |
| **ROW7** | `&sk LCTRL` | `&sk LSHFT` | `&bl BL_TOG` | `&bl BL_INC` | `&bl BL_DEC` |

### BT — Bluetooth

| | COL1 | COL2 | COL3 | COL4 | COL5 |
|---|---|---|---|---|---|
| **ROW1** | `&to BASE` | `&bt_2` | `&bt_3` | `&out OUT_USB` | `&none` |
| **ROW2** | `&bt_1` | `&bt_4` | `&none` | `&none` | `&none` |
| **ROW3** | `&to BASE` | `&bt_5` | `&out OUT_TOG` | `&none` | `&bt_status` |
| **ROW4** | `&lp_bt_clr_all BT_CLR_ALL_CMD 0` | `&bt BT_PRV` | `&sk RSHFT` | `&none` | `&none` |
| **ROW5** | `&none` | `&none` | `&none` | `&out OUT_BLE` | `&none` |
| **ROW6** | `&none` | `&none` | `&lp_bt_clr BT_CLR_CMD 0` | `&bt BT_NXT` | `&none` |
| **ROW7** | `&none` | `&sk LSHFT` | `&none` | `&none` | `&none` |

## 3. Layer switching

| Action | Result |
|---|---|
| Tap `sym` | SYM layer for the next key only (`&sl`, sticky) |
| Tap `sym` twice | Lock SYM layer. Tap again to release (`&tog`) |
| Hold `sym` 200 ms or longer | SYM layer while held (`&mo`) |
| `shift(L)` + `shift(R)` together | Toggle NAV layer (positions 31 + 17) |
| `sym` on NAV | Leave NAV |
| `B` on NAV | Go to BT layer (`&to BT`) |
| `sym` or `Q` on BT | Back to BASE |

## 4. Bluetooth pairing keys

See [pairing.md](pairing.md).

## 5. Korean/English input switch

`$` sends `LANG_HANGEUL`. macOS does not react to this key code; on macOS use `Ctrl`+`Space`
(`mic` → `space`) to switch input sources.
