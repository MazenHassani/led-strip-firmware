# LED Strip Firmware

Arduino firmware for WS2811/WS2812 (NeoPixel) LED strips using the FastLED library.

Cycles through various color palettes - rainbow, rainbow stripes, ocean, clouds, lava, party colors, and custom patterns. Great for learning FastLED palette-based animations.

**Built:** 2018

## What's in here
- `LEDs/` - Main Arduino sketch with palette cycling and color patterns
- `ArduinoCore/` - Arduino core with FastLED library embedded
- Atmel Studio project files

## Features
- 50 LED strip support
- Automatic palette transitions every 10 seconds
- Custom color palettes (purple/green, black/white stripes, red/white/blue)
- Color blending modes (linear and no-blend)
