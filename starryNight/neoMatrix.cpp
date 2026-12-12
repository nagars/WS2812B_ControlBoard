#include "neoMatrix.h"
#include <Arduino.h>

neoMatrix::neoMatrix(Adafruit_NeoPixel* _ledMatrix, size_t _numCols):
        ledMatrix(_ledMatrix),
        numCols(_numCols),
        mode(e_patterns::off){}

void neoMatrix::begin(){
    for(size_t n = 0; n < numCols; n++){
        ledMatrix[n].begin();
    }
}

void neoMatrix::show(){
    for(size_t n = 0; n < numCols; n++){
        ledMatrix[n].show();
    }
}

//void neoMatrix::setBrightness(uint8_t brightness){
//    if(brightness >= MAX_BRIGHTNESS)
//        brightness = MAX_BRIGHTNESS;
//
//    for(size_t n = 0; n < numCols; n++){
//        ledMatrix[n].setBrightness(brightness);
//    }
//}

void neoMatrix::setMode(e_patterns modeSetting){
    if((modeSetting >= off) && (modeSetting < PATTERN_NUM)){
        mode = modeSetting;
    } else{
        mode = off;
    }
}

void neoMatrix::executePattern(){
    switch(mode){
        case off:
            offPatternHSV();
            break;
        case on:
            onPatternHSV();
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
//
//void neoMatrix::starryNight(){
//    
//}

void neoMatrix::offPatternHSV(s_hsv hsv) {
    if (numCols == 0) return;
    
    uint32_t color = Adafruit_NeoPixel::gamma32(
        Adafruit_NeoPixel::ColorHSV(hsv.hue, hsv.saturation, hsv.value)
    );
    
    for (uint16_t n = 0; n < ledMatrix[0].numPixels(); n++) {
        for (uint8_t col = 0; col < numCols; col++) {
            ledMatrix[col].setPixelColor(n, color);
        }
        show();
        delay(10);
    }
}

void neoMatrix::onPatternHSV(s_hsv hsv) {
    if (numCols == 0) return;
    
    uint32_t color = Adafruit_NeoPixel::gamma32(
        Adafruit_NeoPixel::ColorHSV(hsv.hue, hsv.saturation, hsv.value)
    );
    
    for (uint16_t n = 0; n < ledMatrix[0].numPixels(); n++) {
        for (uint8_t col = 0; col < numCols; col++) {
            ledMatrix[col].setPixelColor(n, color);
        }
        show();
        delay(10);
    }
}

void neoMatrix::offPatternRGB(s_rgb rgb) {
  if (numCols == 0) return;
  
  uint32_t color = Adafruit_NeoPixel::gamma32(
      Adafruit_NeoPixel::Color(rgb.r, rgb.g, rgb.b));
      
  for (uint16_t n = 0; n < ledMatrix[0].numPixels(); n++) {
    for (size_t col = 0; col < numCols; col++) {
      ledMatrix[col].setPixelColor(n, color);
    }
    show();
    delay(10);
  }
}

void neoMatrix::onPatternRGB(s_rgb rgb) {
  if (numCols == 0) return;
  
  uint32_t color = Adafruit_NeoPixel::gamma32(
      Adafruit_NeoPixel::Color(rgb.r, rgb.g, rgb.b));
      
  for (uint16_t n = 0; n < ledMatrix[0].numPixels(); n++) {
    for (size_t col = 0; col < numCols; col++) {
      ledMatrix[col].setPixelColor(n, color);
    }
    show();
    delay(10);
  }
}
