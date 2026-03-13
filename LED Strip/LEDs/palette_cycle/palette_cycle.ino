/**
 * palette_cycle.ino
 * -----------------
 * FastLED palette-cycling animation for WS2811/WS2812 LED strips.
 *
 * Automatically rotates through a set of color palettes every ~10 seconds,
 * with a smooth color-wave animation flowing along the strip.
 *
 * Included palettes (cycling order):
 *   0 s  – Rainbow (linear blend)
 *  10 s  – Rainbow stripes (no blend / hard edges)
 *  15 s  – Rainbow stripes (linear blend / soft edges)
 *  20 s  – Purple & green stripes
 *  25 s  – Totally random colors
 *  30 s  – Black & white stripes (no blend)
 *  35 s  – Black & white stripes (linear blend)
 *  40 s  – Cloud colors
 *  45 s  – Party colors
 *  50 s  – Red / White / Blue (no blend)
 *  55 s  – Red / White / Blue (linear blend)
 *
 * ── HOW TO ADD A NEW PALETTE ─────────────────────────────────────────────────
 *  1. Write a setup function, e.g.:
 *       void SetupMySunsetPalette() {
 *           currentPalette = CRGBPalette16(
 *               CRGB::OrangeRed, CRGB::DarkOrange, CRGB::Gold, CRGB::Black,
 *               CRGB::OrangeRed, CRGB::DarkOrange, CRGB::Gold, CRGB::Black,
 *               CRGB::OrangeRed, CRGB::DarkOrange, CRGB::Gold, CRGB::Black,
 *               CRGB::OrangeRed, CRGB::DarkOrange, CRGB::Gold, CRGB::Black);
 *       }
 *
 *  2. Inside ChangePalettePeriodically(), add a new time-slot:
 *       if (secondHand == 42) { SetupMySunsetPalette(); currentBlending = LINEARBLEND; }
 *     (Pick any secondHand value 0–59 not already used; the cycle repeats every 60 s.)
 *
 *  3. Adjust other time-slots if needed so your palette gets enough screen time.
 *
 *  Alternatively, use a built-in palette directly:
 *       if (secondHand == 42) { currentPalette = LavaColors_p; currentBlending = LINEARBLEND; }
 *  Built-ins: RainbowColors_p, RainbowStripeColors_p, OceanColors_p,
 *             CloudColors_p, LavaColors_p, ForestColors_p, PartyColors_p
 * ─────────────────────────────────────────────────────────────────────────────
 *
 * Required library: FastLED  (install via Arduino Library Manager)
 * Wiring:
 *   DATA_PIN  →  LED strip DIN  (use a 300–500 ohm resistor on this line)
 *   5V        →  LED strip 5V
 *   GND       →  LED strip GND
 */

#include <FastLED.h>

// ── Configuration ────────────────────────────────────────────────────────────
#define LED_PIN            5    // Arduino pin connected to the strip's data line
#define NUM_LEDS           50   // Total number of LEDs on the strip
#define BRIGHTNESS         64   // Global brightness 0–255
#define LED_TYPE           WS2811
#define COLOR_ORDER        GRB
#define UPDATES_PER_SECOND 100  // Animation frame rate (higher = smoother/faster)
// ─────────────────────────────────────────────────────────────────────────────

CRGB leds[NUM_LEDS];

CRGBPalette16 currentPalette;  // The active 16-entry color palette
TBlendType    currentBlending; // LINEARBLEND (smooth) or NOBLEND (hard edges)

// Forward declarations for the PROGMEM (flash-stored) custom palette
extern CRGBPalette16 myRedWhiteBluePalette;
extern const TProgmemPalette16 myRedWhiteBluePalette_p PROGMEM;


/**
 * setup()
 * Runs once at power-on.
 * Initializes FastLED, sets brightness, and picks the starting palette.
 * The 3-second delay lets the power supply stabilize before the strip draws current.
 */
void setup() {
    delay(3000); // Power-up safety delay

    FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS)
           .setCorrection(TypicalLEDStrip); // Applies color correction for realistic whites

    FastLED.setBrightness(BRIGHTNESS);

    currentPalette = RainbowColors_p;
    currentBlending = LINEARBLEND;
}


/**
 * loop()
 * Runs repeatedly after setup().
 * Each frame: swap palette if needed → advance color wave → render → delay.
 */
void loop() {
    ChangePalettePeriodically(); // Check if it's time to switch palettes

    // Advance the start index each frame to create the flowing wave effect.
    // Increase the step (currently +1) to make the wave move faster.
    static uint8_t startIndex = 0;
    startIndex += 1;

    FillLEDsFromPaletteColors(startIndex); // Map palette colors onto the strip

    FastLED.show();
    FastLED.delay(1000 / UPDATES_PER_SECOND); // Throttle to target frame rate
}


/**
 * FillLEDsFromPaletteColors()
 * Maps 'NUM_LEDS' evenly-spaced palette entries onto the strip, starting at
 * 'colorIndex'.  Each successive LED steps 3 positions through the 256-entry
 * virtual palette — adjust this step to change color density on the strip.
 *
 * @param colorIndex  Starting position in the palette (0–255, wraps around).
 */
void FillLEDsFromPaletteColors(uint8_t colorIndex) {
    uint8_t brightness = 255; // Per-pixel brightness (independent of global brightness)

    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = ColorFromPalette(currentPalette, colorIndex, brightness, currentBlending);
        colorIndex += 3; // Step through palette; larger = more color changes per LED
    }
}


/**
 * ChangePalettePeriodically()
 * Checks the current second within each 60-second cycle and switches to a new
 * palette at the designated times. Uses millis() so it never blocks.
 *
 * To add a palette: add a new `if (secondHand == N)` block here.
 * See the HOW TO ADD A NEW PALETTE section at the top of this file.
 */
void ChangePalettePeriodically() {
    uint8_t secondHand = (millis() / 1000) % 60;
    static uint8_t lastSecond = 99;

    if (lastSecond != secondHand) {
        lastSecond = secondHand;

        // ── Built-in palettes ────────────────────────────────────────────────
        if (secondHand ==  0) { currentPalette = RainbowColors_p;         currentBlending = LINEARBLEND; }
        if (secondHand == 10) { currentPalette = RainbowStripeColors_p;   currentBlending = NOBLEND;     }
        if (secondHand == 15) { currentPalette = RainbowStripeColors_p;   currentBlending = LINEARBLEND; }
        if (secondHand == 40) { currentPalette = CloudColors_p;           currentBlending = LINEARBLEND; }
        if (secondHand == 45) { currentPalette = PartyColors_p;           currentBlending = LINEARBLEND; }

        // ── Custom palettes (defined below) ──────────────────────────────────
        if (secondHand == 20) { SetupPurpleAndGreenPalette();          currentBlending = LINEARBLEND; }
        if (secondHand == 25) { SetupTotallyRandomPalette();           currentBlending = LINEARBLEND; }
        if (secondHand == 30) { SetupBlackAndWhiteStripedPalette();    currentBlending = NOBLEND;     }
        if (secondHand == 35) { SetupBlackAndWhiteStripedPalette();    currentBlending = LINEARBLEND; }
        if (secondHand == 50) { currentPalette = myRedWhiteBluePalette_p; currentBlending = NOBLEND;  }
        if (secondHand == 55) { currentPalette = myRedWhiteBluePalette_p; currentBlending = LINEARBLEND; }
    }
}


/**
 * SetupTotallyRandomPalette()
 * Fills the palette with 16 random hue/value combinations.
 * Result is different every time it's called.
 */
void SetupTotallyRandomPalette() {
    for (int i = 0; i < 16; i++) {
        currentPalette[i] = CHSV(random8(), 255, random8());
    }
}


/**
 * SetupBlackAndWhiteStripedPalette()
 * Creates alternating black and white stripes.
 * - With NOBLEND : sharp hard-edged stripes
 * - With LINEARBLEND: soft grey gradient between stripes
 */
void SetupBlackAndWhiteStripedPalette() {
    fill_solid(currentPalette, 16, CRGB::Black); // Start with all black
    // Place white every 4 entries to create evenly spaced stripes
    currentPalette[ 0] = CRGB::White;
    currentPalette[ 4] = CRGB::White;
    currentPalette[ 8] = CRGB::White;
    currentPalette[12] = CRGB::White;
}


/**
 * SetupPurpleAndGreenPalette()
 * Creates a repeating pattern: green, green, black, black, purple, purple, black, black.
 */
void SetupPurpleAndGreenPalette() {
    CRGB purple = CHSV(HUE_PURPLE, 255, 255);
    CRGB green  = CHSV(HUE_GREEN,  255, 255);
    CRGB black  = CRGB::Black;

    currentPalette = CRGBPalette16(
        green,  green,  black,  black,
        purple, purple, black,  black,
        green,  green,  black,  black,
        purple, purple, black,  black);
}


/**
 * myRedWhiteBluePalette_p
 * A static palette stored in PROGMEM (program flash) to save RAM.
 * Each TProgmemPalette16 takes only 64 bytes of flash.
 *
 * 'Gray' is used instead of 'White' because pure white is very bright
 * and would visually overpower the red and blue entries.
 */
const TProgmemPalette16 myRedWhiteBluePalette_p PROGMEM = {
    CRGB::Red,
    CRGB::Gray,   // 'white' is too bright compared to red and blue
    CRGB::Blue,
    CRGB::Black,

    CRGB::Red,
    CRGB::Gray,
    CRGB::Blue,
    CRGB::Black,

    CRGB::Red,
    CRGB::Red,
    CRGB::Gray,
    CRGB::Gray,
    CRGB::Blue,
    CRGB::Blue,
    CRGB::Black,
    CRGB::Black
};


/*
 * ── FastLED Compact Palette Notes ───────────────────────────────────────────
 *
 * A standard 256-entry palette would require 768 bytes of RAM — too much for
 * most Arduinos.  FastLED's compact CRGBPalette16 stores only 16 entries (64 B)
 * but behaves as if it has 256 by interpolating between adjacent entries.
 *
 * Example: if entries 0 and 1 are Green and Blue respectively, the virtual
 * indices 0–15 will smoothly transition from Green → Blue.
 *
 * TBlendType controls whether that interpolation is applied:
 *   LINEARBLEND – smooth gradients between palette entries (default)
 *   NOBLEND     – hard jumps; each LED snaps to the nearest palette entry
 *
 * ColorFromPalette(palette, index, brightness, blendType) maps any 0–255
 * index value onto the palette, returning a CRGB color.
 */
