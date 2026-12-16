#include "neoMatrix.h"
#include <Arduino.h>

#define D0PIN       0
#define D1PIN       1
#define D2PIN       2
#define D3PIN       21
#define D4PIN       22      // Pin D4 on XIAO ESP32C6

#define NUMCOLS     5
#define NUMPIXELS   60      // Number of LEDs per column


CRGB leds[NUMCOLS * NUMPIXELS];
neoMatrix ledMatrix(leds, NUMCOLS, NUMPIXELS);

neoMatrix::neoMatrix(CRGB* _leds, size_t _numCols, size_t _numPixels) :
    leds(_leds),
    numCols(_numCols),
    numPixels(_numPixels),
    mode(e_patterns::off) {}

void neoMatrix::init(){
    
    // Register each column strip with its raw GPIO pin
    FastLED.addLeds<WS2812B, D4PIN, GRB>(leds + 0 * numPixels, numPixels);
    FastLED.addLeds<WS2812B, D3PIN, GRB>(leds + 1 * numPixels, numPixels);
    FastLED.addLeds<WS2812B, D2PIN, GRB>(leds + 2 * numPixels, numPixels);
    FastLED.addLeds<WS2812B, D1PIN, GRB>(leds + 3 * numPixels, numPixels);
    FastLED.addLeds<WS2812B, D0PIN, GRB>(leds + 4 * numPixels, numPixels);

    // Caps final output at 50% (127/255) AFTER gamma is calculated
    FastLED.setBrightness(MAX_BRIGHTNESS_HARDWARE_CAP);

    begin();
    show();
}

void neoMatrix::begin() {
    FastLED.clear(true);
}

void neoMatrix::show() {
    FastLED.show();
}

void neoMatrix::setMode(e_patterns modeSetting) {
    //if ((modeSetting >= off) && (modeSetting < PATTERN_NUM)) {
        mode = modeSetting;
//    } else {
//        mode = off;
//    }
}

void neoMatrix::setBrightness(uint8_t brightness) {
    if (brightness > 100)
        brightness = 100;

   colour.value = brightness;
}

void neoMatrix::setColour(uint16_t hue, uint8_t saturation) {
    if (hue > 360)
        hue = 360;
    if (saturation > 100)
        saturation = 100;
    
    colour.hue = hue;
    colour.saturation = saturation;
}

void neoMatrix::executePattern() {
    switch (mode) {
        case off:
            offPattern();
            break;
        case on:
            onPattern();
            break;
        case starryNight:
            starryNightPattern();
            break;
        case rain:
            rainPattern();
            break;
        case wave:
            wavePattern();
            break;
        default:
            break;
    }
}

void neoMatrix::starryNightPattern(){
  starryNightPatternHSV(colour);
}

void neoMatrix::starryNightPatternHSV(s_hsv hsv) {
    if (numCols == 0) return;
    hsv = checkLimits(hsv);
    s_hsv hsv_convert = convertHSVtoFastLED(hsv);
}

void neoMatrix::rainPattern(){
  rainPatternHSV(colour);
}

void neoMatrix::rainPatternHSV(s_hsv hsv) {
    if (numCols == 0) return;
    hsv = checkLimits(hsv);
    s_hsv hsv_convert = convertHSVtoFastLED(hsv);
}

void neoMatrix::wavePattern(){
  wavePatternHSV(colour);
}

void neoMatrix::wavePatternHSV(s_hsv hsv) {
    if (numCols == 0) return;
    hsv = checkLimits(hsv);
    s_hsv hsv_convert = convertHSVtoFastLED(hsv);
}

void neoMatrix::offPattern() {
    if (numCols == 0) return;
    s_hsv hsv = {0, 0, 0};

    CRGB color = CHSV((uint8_t)hsv.hue, hsv.saturation, hsv.value);
    color.nscale8_video(255);

    for (uint16_t n = 0; n < numPixels; n++) {
        for (uint8_t col = 0; col < numCols; col++) {
            pixelAt(col, n) = color;
        }
        show();
        delay(10);
    }
}

void neoMatrix::onPattern() {
    onPatternHSV(colour);
}

void neoMatrix::onPatternHSV(s_hsv hsv) {
    if (numCols == 0) return;
    hsv = checkLimits(hsv);
    s_hsv hsv_convert = convertHSVtoFastLED(hsv);

    // Convert 8-bit CHSV to RGB and apply gamma correction
    CRGB color = CHSV((uint8_t)hsv_convert.hue, hsv_convert.saturation, hsv_convert.value);
    color = applyGamma_video(color, 2.6f);

    for (uint16_t n = 0; n < numPixels; n++) {
        for (uint8_t col = 0; col < numCols; col++) {
            pixelAt(col, n) = color;
        }
        show();
        delay(10);
    }
}

s_hsv neoMatrix::checkLimits(s_hsv hsv){
    if (hsv.hue > 360)
        hsv.hue = 360;
    if (hsv.saturation > 100)
        hsv.saturation = 100;
    if (hsv.value > 100)
        hsv.value = 100;

    return hsv;
}

s_hsv neoMatrix::convertHSVtoFastLED(s_hsv hsv) {
    s_hsv flHSV;
    flHSV.hue = ((uint16_t)(hsv.hue % 360) * 256) / 360;
    flHSV.saturation = ((uint16_t)hsv.saturation * 255) / 100;
    flHSV.value = ((uint16_t)hsv.value * 255) / 100;

    return flHSV;
}
