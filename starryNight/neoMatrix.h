#ifndef NEOMATRIX_H
#define NEOMATRIX_H

#include <FastLED.h>

// Brightness ranges from 0 to 255
#define MAX_BRIGHTNESS_HARDWARE_CAP 127

// Different lighting patterns
typedef enum {
    on = 0x0A,
    off = 0x0B,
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

    void init();
    void begin();
    void show();
    void setMode(e_patterns modeSetting);

    void setColour(uint16_t hue, uint8_t saturation);
    void setBrightness(uint8_t brightness);

    void executePattern();

private:
    CRGB* leds;
    size_t numCols;
    size_t numPixels;
    uint8_t mode;
    s_hsv colour = {0, 100, 100};   // 0-360, 0-100, 0-100

    inline CRGB& pixelAt(size_t col, size_t row) {
        return leds[col * numPixels + row];
    }

    void offPattern();

    void onPatternHSV(s_hsv hsv);
    void onPattern();

    void starryNightPattern(void);
    void starryNightPatternHSV(s_hsv hsv);

    void rainPattern(void);
    void rainPatternHSV(s_hsv hsv);

    void wavePattern(void);
    void wavePatternHSV(s_hsv hsv);

    s_hsv checkLimits(s_hsv hsv);
    s_hsv convertHSVtoFastLED(s_hsv hsv);
};

#endif
