#include "GravityTDS.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include "EEPROM.h"

/*
to enter calibration mode, type 'enter' on serial monitor cmd
to enter exact ppm, type 'cal:ppm' 
then type 'exit' to save
*/

#define EEPROM_SIZE 12 //max:512B
#define TdsSensorPin 34 //d34
// ds18b20 config
#define oneWirePin 14 //one wire d4 
#define vref 3.3
// ds18b20 instance
OneWire oneWire(oneWirePin);
DallasTemperature sensors(&oneWire);

unsigned long lastTime=millis();
unsigned skipTime =1000;//2s

GravityTDS gravityTds;
float temperature = 25.0, tdsValue = 0.0;
// int second = 1;
unsigned long printDelay=10000;
unsigned long printZero=0;
unsigned long printPoint=0;
int detik=1;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  EEPROM.begin(EEPROM_SIZE); //default address are 8, 2 offset size to addtional buffer
  sensors.begin();

  gravityTds.setPin(TdsSensorPin);
  gravityTds.setAref((float) vref);
  gravityTds.setAdcRange(4096);  //1024 for 10bit ADC;4096 for 12bit ADC
  gravityTds.begin();
  // Serial.print("kvalue: ");Serial.println(gravityTds.getKvalue());
  delay(5000U);
  printZero=millis();
}

void loop() {
  // put your main code here, to run repeatedly:
  if(millis()-lastTime>=200){
    lastTime=millis();
    sensors.requestTemperatures();
    temperature = sensors.getTempCByIndex(0);
    gravityTds.setTemperature(temperature);
    gravityTds.update();
    tdsValue = gravityTds.getTdsValue();
    Serial.print("tdsValue:");Serial.println(tdsValue);
    Serial.print("temp: ");Serial.println(temperature);
  }

  // print mulai detik ke 10
  if(millis()-printZero>printDelay){
    // jeda 1 detik
    if(millis()-printPoint>1000){
      printPoint=millis();
      Serial.print(detik);Serial.print(". ");
      Serial.print("tdsValue:");Serial.println(tdsValue);
      Serial.print("temp: ");Serial.println(temperature);
      detik++;

    }
  }
  // delay(5000U);
}
