#include "GravityTDS.h"
#include <OneWire.h>
#include <algorithm> // untuk std::sort
#include <DallasTemperature.h>
#include "EEPROM.h"

#define EEPROM_SIZE 12 //max:512B
#define TdsSensorPin 34 //d34
// ds18b20 config
#define oneWirePin 14 //one wire d4 
#define vref 3.3
// ds18b20 instance
OneWire oneWire(oneWirePin);
DallasTemperature sensors(&oneWire);

unsigned long lastTime=millis();
// unsigned skipTime =1000;//2s

GravityTDS gravityTds;
float temperature = 25.0; 

// int second = 1;
unsigned long printDelay=10000;
unsigned long printZero=0;
unsigned long printPoint=0;
int detik=1;

// kalman setup
// q = {2r, r, r/2}
float r=std::pow(0.1, 2); //tds accuracy +- 10% see:https://wiki.dfrobot.com/Gravity__Analog_TDS_Sensor___Meter_For_Arduino_SKU__SEN0244#Specification
float q1=2*r, q2=r, q3=r/2;

float xt1_t1_1 = 0.0, pt1_t1_1 = 1.0;  
float xt1_t1_2 = 0.0, pt1_t1_2 = 1.0;  
float xt1_t1_3 = 0.0, pt1_t1_3 = 1.0;  

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  EEPROM.begin(EEPROM_SIZE); //default address are 8, 2 offset size to addtional buffer

  sensors.begin();
  sensors.requestTemperatures();
  for(int u=0;u<59;u++){
    sensors.getTempCByIndex(0);
  }
  float t0=sensors.getTempCByIndex(0);
  delay(100);
  
  gravityTds.setPin(TdsSensorPin);
  gravityTds.setAref((float) vref);
  gravityTds.setAdcRange(4096);  //1024 for 10bit ADC;4096 for 12bit ADC
  gravityTds.begin();
  gravityTds.setTemperature(t0);
  gravityTds.update();

  float yt=gravityTds.getTdsValue();
  xt1_t1_1=yt; xt1_t1_2=yt; xt1_t1_3=yt;
  delay(10000);
  printZero=millis();
  Serial.println("\n");
}

void loop() {
  
  sensors.requestTemperatures();
  temperature = sensors.getTempCByIndex(0);
  gravityTds.setTemperature(temperature);
  gravityTds.update();
  float yt = gravityTds.getTdsValue();
  float xtt_1, xtt_2, xtt_3;

  if(millis()-lastTime>100){
    lastTime=millis();
      // Filter 1: Q1 = 2r
    float xt_t1_1 = xt1_t1_1;
    float pt_t1_1 = pt1_t1_1 + q1;
    float K1 = pt_t1_1 / (pt_t1_1 + r);
    xtt_1 = xt_t1_1 + K1 * (yt - xt_t1_1);
    float ptt_1 = (1 - K1) * pt_t1_1;
      
    // Filter 2: Q2 = r
    float xt_t1_2 = xt1_t1_2;
    float pt_t1_2 = pt1_t1_2 + q2;
    float K2 = pt_t1_2 / (pt_t1_2 + r);
    xtt_2 = xt_t1_2 + K2 * (yt - xt_t1_2);
    float ptt_2 = (1 - K2) * pt_t1_2;

    // Filter 3: Q3 = r/2
    float xt_t1_3 = xt1_t1_3;
    float pt_t1_3 = pt1_t1_3 + q3;
    float K3 = pt_t1_3 / (pt_t1_3 + r);
    xtt_3 = xt_t1_3 + K3 * (yt - xt_t1_3);
    float ptt_3 = (1 - K3) * pt_t1_3;

    // Update nilai untuk next step
    xt1_t1_1 = xtt_1; pt1_t1_1 = ptt_1;
    xt1_t1_2 = xtt_2; pt1_t1_2 = ptt_2;
    xt1_t1_3 = xtt_3; pt1_t1_3 = ptt_3;
   
  }

  // print mulai detik ke 10
  if(millis()-printZero>printDelay){
    // jeda 1 detik
    if(millis()-printPoint>1000){
      printPoint=millis();
      // Log semua hasil filter ke serial monitor untuk plotter
      Serial.print(gravityTds.getKvalue()); Serial.print("kvalue ");
      Serial.print(detik);
      Serial.print(". ");
      Serial.print("raw:"); Serial.print(yt, 3);
      Serial.print(",k1:"); Serial.print(xtt_1, 3);
      Serial.print(",k2:"); Serial.print(xtt_2, 3);
      Serial.print(",k3:"); Serial.println(xtt_3, 3);


      detik++;
    }
  }
  // delay(5000U);
}
