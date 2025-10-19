#include <MQUnifiedsensor.h>
#include "EEPROM.h"
#define VMAX 3.2
#define V_REF 1114
#define MqPIN 34

/***********************Software Related Macros************************************/
#define         Board                   ("ESP-32") // Wemos ESP-32 or other board, whatever have ESP32 core.
// #define         Pin                     (25)  //IO25 for your ESP32 WeMos Board, pinout here: https://i.pinimg.com/originals/66/9a/61/669a618d9435c702f4b67e12c40a11b8.jpg
#define         Type                    ("MQ-135") //MQ3 or other MQ Sensor, if change this verify your a and b values.
// #define         Voltage_Resolution      (3.3) // 3V3 <- IMPORTANT. Source: https://randomnerdtutorials.com/esp32-adc-analog-read-arduino-ide/
#define         ADC_Bit_Resolution      (12) // ESP-32 bit resolution. Source: https://randomnerdtutorials.com/esp32-adc-analog-read-arduino-ide/

const float cleanAirRatio=3.607775949391141; //digitizer result of rs/ro plot
const float a=110.47, b=-2.862;
const int RL=20;
  // CO2      | 110.47 | -2.862
MQUnifiedsensor MQ135(Board, VMAX, ADC_Bit_Resolution, MqPIN, Type);

unsigned long timepoint=0;
unsigned long timeDelay=2000;
int menit=0;
int times=0;
void setup() {
  // put your setup code here, to run once:
  pinMode(MqPIN, INPUT);
  Serial.begin(9600);

  MQ135.setRegressionMethod(1);
  MQ135.setA(a); MQ135.setB(b);
  MQ135.setRL(20);

  MQ135.init();
  timepoint=millis();
  Serial.println();
  Serial.println();
  delay(5000);
}

void loop() {
  // put your main code here, to run repeatedly:
  MQ135.update();
  float RO=MQ135.calibrate(cleanAirRatio);
  if(millis()-timepoint > timeDelay){
    timepoint=millis();
    times++;
    Serial.print(times); Serial.print(". ");
    Serial.print("RO:");
    Serial.println(RO);
  }
  
  // Serial.println(analogRead(MqPIN));

}
