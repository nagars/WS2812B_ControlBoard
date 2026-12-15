#ifndef NEOMATRIX_H
#define NEOMATRIX_H

#include <Adafruit_NeoPixel.h>

// Brightness ranges from 0 to 255
#define MAX_BRIGHTNESS 127

#define MAX_SATURATION  255
#define MAX_HUE         65535

// Different lighting patterns
typedef enum {
off,
on,
starryNight,
rain,
wave,
PATTERN_NUM,
}e_patterns;

typedef struct {
  uint8_t r;
  uint8_t g;
  uint8_t b;
} s_rgb;

typedef struct {
    uint16_t hue;
    uint8_t saturation;
    uint8_t value;
}s_hsv;

class neoMatrix{
    public:
    neoMatrix(Adafruit_NeoPixel* _ledMatrix, size_t _numCols);

    void begin();
    void show();
    void setBrightnessPercent(uint8_t brightness);
    void setMode(e_patterns modeSetting);
    void setColour(uint16_t hue, uint8_t saturation);
    

    void executePattern();

    private:
    Adafruit_NeoPixel* ledMatrix;
    size_t numCols;
    uint8_t mode;
    s_hsv colour = {0, 0, 0};

    void offPatternHSV(s_hsv hsv);
    void offPattern();
    void onPatternHSV(s_hsv hsv);
    void onPattern();
//    void offPatternRGB(s_rgb rgb = {0, 0, 0});
//    void onPatternRGB(s_rgb rgb = {MAX_BRIGHTNESS, MAX_BRIGHTNESS, MAX_BRIGHTNESS});
    void starryNightPatternHSV(void);
    void setBrightness(uint8_t brightness);

};

#endif
