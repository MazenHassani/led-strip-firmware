/**
 * simple_colors.ino
 * -----------------
 * A beginner-friendly FastLED sketch that assigns fixed colors to groups
 * of LEDs, shows them for 1 second, then blanks the strip for 10 seconds.
 *
 * Useful for: testing a new strip, verifying wiring, learning FastLED basics.
 *
 * Required library: FastLED  (install via Arduino Library Manager)
 * Wiring:
 *   DATA_PIN  →  LED strip DIN  (use a 300–500 ohm resistor on this line)
 *   5V        →  LED strip 5V
 *   GND       →  LED strip GND
 */

#include <FastLED.h>

// ── Configuration ────────────────────────────────────────────────────────────
#define LED_PIN    3   // Arduino pin connected to the strip's data line
#define NUM_LEDS   50  // Total number of LEDs on the strip
#define BRIGHTNESS 200 // Global brightness 0–255 (lower = less current draw)
// ─────────────────────────────────────────────────────────────────────────────

CRGB leds[NUM_LEDS];

/**
 * setup()
 * Runs once at power-on.
 * Registers the LED strip with FastLED and sets the global brightness.
 */
void setup() {
    // NEOPIXEL covers WS2812 / WS2812B strips (GRB order, single-wire)
    FastLED.addLeds<NEOPIXEL, LED_PIN>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
}

/**
 * loop()
 * Runs repeatedly after setup().
 * Paints three color blocks on the first 10 LEDs, displays them for 1 second,
 * then turns everything off and waits 10 seconds before repeating.
 *
 * To change colors: swap the CRGB:: named colors below, or use
 *   leds[i] = CRGB(r, g, b)  with custom RGB values (0–255 each).
 */
void loop() {
    // ── Paint color blocks ───────────────────────────────────────────────────
    for (int i = 0;  i < 3;  i++) leds[i] = CRGB::Crimson;   // LEDs  0–2
    for (int i = 3;  i < 6;  i++) leds[i] = CRGB::Gold;      // LEDs  3–5
    for (int i = 6;  i < 10; i++) leds[i] = CRGB::HotPink;   // LEDs  6–9

    FastLED.show();   // Push the color data to the physical strip
    delay(1000);      // Hold the colors for 1 second

    // ── Blank the strip ──────────────────────────────────────────────────────
    for (int i = 0; i < 10; i++) leds[i] = CRGB::Black;  // Turn off first 10 LEDs

    FastLED.show();
    delay(10000);     // Stay dark for 10 seconds
}
