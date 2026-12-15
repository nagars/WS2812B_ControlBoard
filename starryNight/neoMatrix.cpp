#include "neoMatrix.h"
#include <Arduino.h>

neoMatrix::neoMatrix(CRGB* _leds, size_t _numCols, size_t _numPixels) :
    leds(_leds),
    numCols(_numCols),
    numPixels(_numPixels),
    mode(e_patterns::off) {}

void neoMatrix::begin() {
    FastLED.clear(true);
}

void neoMatrix::show() {
    FastLED.show();
}

void neoMatrix::setMode(e_patterns modeSetting) {
    if ((modeSetting >= off) && (modeSetting < PATTERN_NUM)) {
        mode = modeSetting;
    } else {
        mode = off;
    }
}

void neoMatrix::setBrightnessFastLED(uint8_t brightness) {
    if (brightness > MAX_BRIGHTNESS)
        brightness = MAX_BRIGHTNESS;

    colour.value = brightness;
}

void neoMatrix::setBrightness(uint8_t brightness) {
    if (brightness > 100)
        brightness = 100;

    s_hsv hsv = {0, 0, brightness};
    s_hsv hsv_convert = convertHSVtoFastLED(hsv);
    setBrightnessFastLED(hsv_convert.value);
}

void neoMatrix::setColourFastLED(uint8_t hue, uint8_t saturation) {
    if (saturation > MAX_SATURATION)
        saturation = MAX_SATURATION;

    colour.hue = hue;
    colour.saturation = saturation;
}

void neoMatrix::setColour(uint16_t hue, uint8_t saturation) {
    if (hue > 360)
        hue = 360;
    if (saturation > 100)
        saturation = 100;

    s_hsv hsv = {hue, saturation, 0};
    s_hsv hsv_convert = convertHSVtoFastLED(hsv);
    setColourFastLED(hsv_convert.hue, hsv_convert.saturation);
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
            break;
        case rain:
            break;
        case wave:
            break;
        default:
            break;
    }
}

void neoMatrix::starryNightPatternHSV() {
}

void neoMatrix::offPattern() {
    s_hsv hsv = {0, 0, 0};
    offPatternHSV(hsv);
}

void neoMatrix::offPatternHSV(s_hsv hsv) {
    if (numCols == 0) return;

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
    onPatternFastLEDHSV(colour);
}

void neoMatrix::onPatternHSV(s_hsv hsv) {
    if (hsv.hue > 360)
        hsv.hue = 360;
    if (hsv.saturation > 100)
        hsv.saturation = 100;
    if (hsv.value > 100)
        hsv.value = 100;

    s_hsv hsv_convert = convertHSVtoFastLED(hsv);
    onPatternFastLEDHSV(hsv_convert);
}

void neoMatrix::onPatternFastLEDHSV(s_hsv hsv) {
    if (numCols == 0) return;

    // Convert 8-bit CHSV to RGB and apply gamma correction
    CRGB color = CHSV((uint8_t)hsv.hue, hsv.saturation, hsv.value);
    color = applyGamma_video(color, 2.6f);

    for (uint16_t n = 0; n < numPixels; n++) {
        for (uint8_t col = 0; col < numCols; col++) {
            pixelAt(col, n) = color;
        }
        show();
        delay(10);
    }
}

s_hsv neoMatrix::convertHSVtoFastLED(s_hsv hsv) {
    s_hsv flHSV;
    flHSV.hue = uint8_t((hsv.hue / 360.0f) * MAX_HUE);
    flHSV.saturation = uint8_t((hsv.saturation / 100.0f) * MAX_SATURATION);
    flHSV.value = uint8_t((hsv.value / 100.0f) * 255);

    return flHSV;
}
