#include "neoMatrix.h"
#include "tcpClient.h"

#define LED_PIN     15      // On-Board LED

extern neoMatrix ledMatrix;
RxMessage cmd;
    
void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);

    ledMatrix.init();
    ledMatrix.setBrightness(100);
    ledMatrix.setColour(45, 100);
    ledMatrix.setMode(e_patterns::on);
    ledMatrix.executePattern();

    tcpInit();
}

void loop() {
    memset(&cmd, 0, sizeof(cmd));
    
    if(tcpGetMsg(cmd)){
      // new command
      long value = strtol(cmd.data, nullptr, 16);   // Convert hex string to int
      e_patterns mode = static_cast<e_patterns>(value); 
      if(mode < PATTERN_NUM){
         Serial.printf("[App Thread] Setting Mode: %d\n", mode);
        ledMatrix.setMode(mode);
      }
    }

    ledMatrix.executePattern();
  
//    ledMatrix.setMode(e_patterns::on);
//    ledMatrix.executePattern();
//    delay(10);
//
//    ledMatrix.setMode(e_patterns::off);
//    ledMatrix.executePattern();
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(1000);
}
