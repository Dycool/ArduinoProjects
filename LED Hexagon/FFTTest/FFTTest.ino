#include <Arduino.h>
void setup(){
 pinMode(10,OUTPUT);
 delay(1800);
 tone(10,1000);
 delay(2000);
 noTone(10);
}
void loop(){}
