#include "neoMatrix.h"

#define D0PIN       0
#define D1PIN       1
#define D2PIN       2
#define D3PIN       21
#define D4PIN       22      // Pin D4 on XIAO ESP32C6

#define NUMCOLS     5
#define NUMPIXELS   60      // Number of LEDs per column
#define LED_PIN     15      // On-Board LED

CRGB leds[NUMCOLS][NUMPIXELS];
neoMatrix ledMatrix(&leds[0][0], NUMCOLS, NUMPIXELS);

void setup() {
    // Register each column strip with its raw GPIO pin
    FastLED.addLeds<WS2812B, D4PIN, GRB>(leds[0], NUMPIXELS);
    FastLED.addLeds<WS2812B, D3PIN, GRB>(leds[1], NUMPIXELS);
    FastLED.addLeds<WS2812B, D2PIN, GRB>(leds[2], NUMPIXELS);
    FastLED.addLeds<WS2812B, D1PIN, GRB>(leds[3], NUMPIXELS);
    FastLED.addLeds<WS2812B, D0PIN, GRB>(leds[4], NUMPIXELS);

    // Caps final output at 50% (127/255) AFTER gamma is calculated
    FastLED.setBrightness(MAX_BRIGHTNESS_HARDWARE_CAP);

    ledMatrix.begin();
    ledMatrix.show();
    ledMatrix.setBrightness(100);
    ledMatrix.setColour(45, 100);

    pinMode(LED_PIN, OUTPUT);
    Serial.begin(115200);
}

void loop() {
    ledMatrix.setMode(e_patterns::on);
    ledMatrix.executePattern();
    delay(10);

    ledMatrix.setMode(e_patterns::off);
    ledMatrix.executePattern();
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(1000);
}
