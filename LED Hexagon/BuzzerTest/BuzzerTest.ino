#include <Arduino.h>
const byte leds[] = {4,5,8,9,7,6};
const unsigned int hz[] = {250, 500, 1000, 2000, 3000, 4000};

void setup(){
  pinMode(10, OUTPUT);
  for(byte p : leds) pinMode(p, OUTPUT);
  delay(1500);
  for(byte i=0;i<6;i++){
    digitalWrite(leds[i],HIGH);
    tone(10,hz[i],550);
    delay(550);
    noTone(10);
    digitalWrite(leds[i],LOW);
    delay(450);
  }
}

void loop(){}
