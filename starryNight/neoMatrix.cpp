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

void neoMatrix::setMode(e_patterns modeSetting){
    if((modeSetting >= off) && (modeSetting < PATTERN_NUM)){
        mode = modeSetting;
    } else{
        mode = off;
    }
}


void neoMatrix::setBrightnessNeo(uint8_t brightness){
  if(brightness > MAX_BRIGHTNESS)
    brightness = MAX_BRIGHTNESS;
  
  colour.value = brightness;
}

void neoMatrix::setBrightness(uint8_t brightness){
  if(brightness > 100)
    brightness = 100;

  s_hsv hsv = {0, 0, brightness};
  s_hsv hsv_convert = convertHSVtoNEO(hsv);
  setBrightnessNeo(hsv_convert.value);
  
}

void neoMatrix::setColourNeo(uint16_t hue, uint8_t saturation){
  if (saturation > MAX_SATURATION)
    saturation = MAX_SATURATION;

  if (hue > MAX_HUE)
    hue = MAX_HUE;

  colour.hue = hue;
  colour.saturation = saturation;
}

void neoMatrix::setColour(uint16_t hue, uint8_t saturation){
  if (hue > 360)
    hue = 360;
  if (saturation > 100)
    saturation = 100;
  
  s_hsv hsv = {hue, saturation, 0};
  s_hsv hsv_convert = convertHSVtoNEO(hsv);
  setColourNeo(hsv_convert.hue, hsv_convert.saturation);
  
}




void neoMatrix::executePattern(){
    switch(mode){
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

void neoMatrix::starryNightPatternHSV(){

}

void neoMatrix::offPattern(){

  s_hsv hsv = {0,0,0};
  offPatternHSV(hsv);
}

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

void neoMatrix::onPattern(){

  onPatternNeoHSV(colour);
}

void neoMatrix::onPatternHSV(s_hsv hsv) {

  if (hsv.hue > 360)
    hsv.hue = 360;
  if (hsv.saturation > 100)
    hsv.saturation = 100;
  if (hsv.value > 100)
    hsv.value = 100;

  s_hsv hsv_convert = convertHSVtoNEO(hsv);
  onPatternNeoHSV(hsv_convert);
}

void neoMatrix::onPatternNeoHSV(s_hsv hsv) {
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

s_hsv neoMatrix::convertHSVtoNEO(s_hsv hsv){

  s_hsv neoHSV;
  neoHSV.hue = float(hsv.hue / 360.0)*MAX_HUE;
  neoHSV.saturation = float(hsv.saturation / 100.0)*MAX_SATURATION;
  neoHSV.value = float(hsv.value / 100.0)*255;

  return neoHSV;
}
