# KillerWhale DUO: Miryoku keymap

[Miryoku](https://github.com/manna-harbour/miryoku) on the KillerWhale DUO, kept in step with the
`keyball39/keymaps/miryoku` keymap in this repo. The 3x5 alpha block of every layer is identical to
the keyball39; the KillerWhale's extra keys carry board-specific extras.

![All layers](layers.png)

`layers.svg` / `layers.png` are generated from `keymap.c` and the board geometry in `keyboard.json`:

```sh
python3 keyboards/killerwhale/duo/keymaps/miryoku/render_layers.py
```

## Physical keys

Each half has a 6-key number row, three rows of outer key plus five alphas, a 5-key bottom row
under A S D F G, a scroll button under X (left) and period (right), two stacked side keys, two keys
by the wheel (ADD1/ADD2) and a latching toggle switch. There is no joystick or dpad module fitted,
so those positions are dead.

| Physical key | Left half | Right half |
|---|---|---|
| Upper side key | Esc, hold **Media** | Delete, hold **Function** |
| Lower side key | Space, hold **Navigation** | Backspace, hold **Number** |
| Inner ADD key | Tab, hold **Mouse** | Left click |
| Outer ADD key | Left click | Enter, hold **Symbol** |
| Scroll button (under X / .) | Tap middle click, hold scroll mode | same |
| Outer column, top | Esc | Backspace |
| Outer column, middle | Tab | Enter |
| Outer column, bottom | One-shot Ctrl | Delete |
| Toggle switch | **Extra** while on | **Game** while on |

Scroll wheels scroll everywhere, page up/down on Navigation, volume on Media.

**Right click:** press left click and Enter together. On the right half those are the two ADD
keys, side by side under one thumb.

## Layers

Hold layers are numbered in the order you meet the thumbs, so the layer digit on the display reads
1 to 6.

| # | Layer | Reach it | Contents |
|---|---|---|---|
| 0 | Base | | QWERTY, home row mods (Gui Alt Ctrl Shift on A S D F, mirrored on J K L '), AltGr on X and period, Button layer on Z and slash |
| 1 | Media | hold Esc | Media keys on the right home row; RGB on/off, effect, hue and saturation above it, each with its decrease on the number row. Brightness is not here, it lives on Settings because it is set per half |
| 2 | Navigation | hold Space | Arrows on J K L ', Home/PgDn/PgUp/End below, Caps Word on H, clipboard on the top row, plain Enter/Backspace/Delete on the right thumbs so they auto-repeat |
| 3 | Mouse | hold Tab | Trackball switches to scroll while held, left/right/middle click on J K L and on the right thumbs |
| 4 | Symbol | hold Enter | Shifted numpad, ( ) _ on the left thumbs |
| 5 | Number | hold Backspace | Numpad on the left, brackets and operators around it, . 0 - on the left thumbs |
| 6 | Function | hold Delete | F1 to F12, PrtSc/ScrLk/Pause, Menu Space Tab on the left thumbs |
| 7 | Extra | left toggle switch | Plain QWERTY, no home row mods, Space on both middle thumbs |
| 8 | Tap | Tab+Enter chord | Plain QWERTY and plain thumbs, mods on the outer columns; both top outer keys together return to Base |
| 9 | Button | hold Z or / | Undo Cut Copy Paste Redo on the top and bottom rows, mods on the home row, mouse buttons on the thumbs |
| 10 | Settings | Esc+Space chord | Trackball and display settings, see below. Esc returns to Base |
| 11 | Game | right toggle switch | See below |

The hold layers also carry Miryoku's layer locks. These are `TO()` keys, not tap layers: they
switch the active layer and stay there, so you can stop holding the thumb. On the Media layer for
example, E switches to Extra, R returns to Base, and C and V lock Fun and Media respectively. Q on
those layers is the bootloader.

**Escape hatch:** pressing C and comma together returns to Base from anywhere. Those are the bottom
row keys third in from each outer edge, and they are left untouched by every sticky layer (Extra,
Tap, Game, Settings), so the escape works from all of them.

Home row mods use `PERMISSIVE_HOLD` and `QUICK_TAP_TERM 0`. Quick tap is turned back on for the six
thumb layer-taps only (`users/miryoku/miryoku.c`), so tap-then-hold on Space or Backspace
auto-repeats instead of switching layer.

## Settings layer (10)

Enter with the Esc+Space chord, leave with Esc. Values persist in EEPROM.

| Key | Action |
|---|---|
| 5 / 6 | Cycle left / right trackball mode: cursor, scroll, key input |
| R / V | Left trackball CPI up / down (400 to 2800 in steps of 400) |
| U / M | Right trackball CPI up / down |
| D / G | Rotate left trackball axes by 12 degrees, anticlockwise / clockwise |
| H / K | Rotate right trackball axes |
| F / J | Invert left / right trackball X axis |
| Scroll buttons, left outer ADD | Invert scroll direction |
| Outer bottom keys (Ctrl / Del position) | Toggle auto mouse layer (off by default) |
| 3 / 8 | Toggle dpad diagonal exclusion (no effect without a dpad) |
| W / O | Cycle the left / right panel's view |
| 1 / 2 | Left half LED brightness down / up |
| 0 / 9 | Right half LED brightness down / up |
| 6 | Toggle the per-layer RGB overlay (needed before the Media layer's hue, saturation and effect keys do anything visible) |

## Trackball feel

Three things set how fast the pointer moves, and they do different jobs.

The CPI keys scale everything linearly, 400 to 2800 across seven steps. The sensor's value is only
written at start-up and when one of those keys is pressed, so anything that re-initialises the
sensor used to leave the pointer fast until the next press; the keymap now puts the value back once
a second.

Acceleration scales movement by `1 + magnitude / KW_ACCEL_DIVISOR`, capped at `KW_ACCEL_MAX`. The
vendor ships a slope of 10 and a ceiling of 3, so a flick travelled three times further than the
same motion made slowly, which reads as uncontrollable rather than fast. This keymap flattens it to
30 and 1.5. Setting the ceiling to 1.0 removes acceleration altogether for a linear feel.

Key input mode makes trackball motion tap the four dpad keys of that half; only the left dpad has
arrows mapped, so it does nothing on the right.

## Displays

The panels are 128x32 mounted portrait, and the two are mounted 180 degrees apart. Only the upright
artwork (the big digits and the stacked label) is rotated for the right half, in software, which is
what the vendor's second set of pre-rotated digit bitmaps did. Sideways content, meaning the stats
text and the double-size layer name, reads correctly on both halves untouched, because its reading
direction runs along the panel's long axis. The panels themselves are left at the driver default:
flipping those in hardware cannot work, since it would move both kinds of content at once and they
need opposite treatment.

Each panel has its own view and they are set independently, so any combination is possible. W
cycles the left panel and O cycles the right one, both on the Settings layer. The choice is keyed
by handedness rather than by which half has the cable, so it survives moving the USB. Keys are only
processed on the half with USB, so both values are pushed to the other half over the split
transport.

The five views:

1. **Layer** (default on the right): the vendor's big digit for layers 0 to 9, a stacked "KW" for
   Settings, and the cat on Game.
2. **Name**: the layer name in double-size text.
3. **Cat**: the bongo cat permanently, reacting to key presses on either half.
4. **WPM**: layer name and current words per minute on the first line, a bar graph of the last 16
   seconds below it.
5. **Stats** (default on the left, vendor screen): `SPD` CPI per trackball, `ANG` axis rotation in
   degrees, `AXIS` X inversion, `MODE` cursor/scroll/key per trackball. The bottom line doubles as a
   message area for held modifiers, settings changes and scroll mode.

Stats only works on the half with the USB cable, because the trackball settings it displays are
only current there. Selecting it on the other panel falls back to the layer view.

## LED brightness

The half without the USB cable is powered through the link cable, and the voltage drop makes its
LEDs visibly dimmer. Brightness is a single global setting in QMK, but with retain-value lighting
each half renders the layer colours at its own stored value, so each half simply holds its own.
Settings has one pair of keys per half, 1 and 2 for the left, 0 and 9 for the right, in mirrored
positions. Even them out by lowering the bright half rather than raising the dim one, which avoids
running into the brightness ceiling of 200.

The halves are named by physical side, not by which one holds the cable, so the keys keep their
meaning when the USB moves. The value each half should hold is pushed across the split link
alongside the display views; the half without USB puts its own value back whenever the other half
pushes a new one.

## Game layer (11)

Held on by the right toggle switch, so the switch position is the mode. Plain QWERTY with no home
row mods, number row for weapons, Shift on the key under X, Ctrl on the outer bottom key, Alt and
Space on the left thumbs, mouse
buttons on the ADD keys, arrows on the left dpad if fitted. The right thumbs keep their Base
bindings (Backspace, Delete). Right hand is free for a separate mouse. The non-USB display shows the
bongo cat while the layer is on.

## Shared userspace

`users/miryoku/` is picked up by every keymap named `miryoku` (this one and keyball39):

- `autocorrect_dictionary.txt` and the generated `autocorrect_data.h`. After editing the dictionary:
  `qmk generate-autocorrect-data users/miryoku/autocorrect_dictionary.txt -o users/miryoku/autocorrect_data.h`
- `bongo_frames.h`: the cat.
- `miryoku.c`: per-key quick tap.

## Build and flash

```sh
qmk compile -kb killerwhale/duo -km miryoku
qmk flash -kb killerwhale/duo -km miryoku   # once per half, put the half into bootloader when it waits
```
