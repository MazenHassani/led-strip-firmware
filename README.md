# LED Strip Firmware

Arduino firmware for WS2811/WS2812 (NeoPixel) LED strips using the FastLED library.

**Built:** 2018

---

## Sketches

### `LED Strip/LEDs/simple_colors/simple_colors.ino`

A minimal sketch that paints fixed colors onto groups of LEDs, holds for 1 second, then blanks the strip for 10 seconds.

**Use this when:**
- Testing a brand new strip to verify wiring and LED count
- Learning the basics of FastLED color assignment
- Debugging a specific LED position or color

### `LED Strip/LEDs/palette_cycle/palette_cycle.ino`

A full palette-cycling animation. The strip continuously flows through colors drawn from an automatically-rotating set of palettes (rainbow, stripes, party colors, custom patterns, and more). Palettes swap every ~10 seconds within a 60-second cycle.

**Use this when:**
- You want a living, animated display
- You want to experiment with FastLED palette mechanics
- You want to add your own custom color schemes (see *How to add a palette* in the sketch file)

---

## Required Library

| Library  | Install via                          |
|----------|--------------------------------------|
| FastLED  | Arduino IDE → Library Manager → search "FastLED" → Install |

---

## Wiring

```
Arduino          LED Strip
───────          ─────────
DATA_PIN  ──[300–500 Ω]──  DIN
5V        ───────────────  5V
GND       ───────────────  GND
```

> ⚠️ **Always use a 300–500 ohm resistor** on the data line between the Arduino pin and the strip's DIN. This limits ringing/reflections on the signal wire and protects the first LED's data input from voltage spikes.

> ⚠️ For strips longer than ~30 LEDs, power the strip directly from your 5V supply rather than through the Arduino's 5V pin — the onboard regulator cannot handle the current.

---

## Configuration

Both sketches have a clearly marked `// ── Configuration ──` section near the top. Edit these `#define` values to match your setup:

| Constant    | Description                        | Default |
|-------------|------------------------------------|---------|
| `LED_PIN`   | Arduino data pin number            | 3 / 5   |
| `NUM_LEDS`  | Number of LEDs on your strip       | 50      |
| `BRIGHTNESS`| Global brightness (0–255)          | 200 / 64|

---

## Project Structure

```
led-strip-firmware/
├── LED Strip/
│   └── LEDs/
│       ├── simple_colors/
│       │   └── simple_colors.ino   ← basic color test sketch
│       ├── palette_cycle/
│       │   └── palette_cycle.ino   ← full palette animation sketch
│       └── Sketch.cpp              ← original merged source (for reference)
├── LED Strip.atsln                 ← Atmel Studio solution file
└── README.md
```
