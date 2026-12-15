#ifndef NEOMATRIX_H
#define NEOMATRIX_H

#include <FastLED.h>

// Brightness ranges from 0 to 255
#define MAX_BRIGHTNESS_HARDWARE_CAP 127
#define MAX_BRIGHTNESS 255
#define MAX_SATURATION 255
#define MAX_HUE        255  // FastLED uses 8-bit hue (0-255)

// Different lighting patterns
typedef enum {
    off,
    on,
    starryNight,
    rain,
    wave,
    PATTERN_NUM,
} e_patterns;

typedef struct {
    uint16_t hue;
    uint8_t saturation;
    uint8_t value;
} s_hsv;

class neoMatrix {
public:
    neoMatrix(CRGB* _leds, size_t _numCols, size_t _numPixels);

    void begin();
    void show();
    void setMode(e_patterns modeSetting);

    void setColour(uint16_t hue, uint8_t saturation);
    void setBrightness(uint8_t brightness);

    void executePattern();
    void offPatternHSV(s_hsv hsv);

private:
    CRGB* leds;
    size_t numCols;
    size_t numPixels;
    uint8_t mode;
    s_hsv colour = {0, MAX_SATURATION, MAX_BRIGHTNESS};

    inline CRGB& pixelAt(size_t col, size_t row) {
        return leds[col * numPixels + row];
    }

    void offPattern();

    void onPatternHSV(s_hsv hsv);
    void onPatternFastLEDHSV(s_hsv hsv);
    void onPattern();

    void starryNightPattern(void);
    void starryNightPatternHSV(void);

    void setBrightnessFastLED(uint8_t brightness);
    void setColourFastLED(uint8_t hue, uint8_t saturation);

    s_hsv convertHSVtoFastLED(s_hsv hsv);
};

#endif
