#include "GravityTDS.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include "EEPROM.h"

#define EEPROM_SIZE 12 //max:512B
#define TdsSensorPin 34 //d34
// ds18b20 config
#define oneWirePin 18 //one wire d4 
#define vref 3.3
// ds18b20 instance
OneWire oneWire(oneWirePin);
DallasTemperature sensors(&oneWire);


GravityTDS gravityTds;
float temperature = 25.0, tdsValue = 0.0;
int second = 1;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  EEPROM.begin(EEPROM_SIZE);
  // pinMode(oneWirePin, INPUT); 
  // pinMode(TdsSensorPin, INPUT); 
  sensors.begin();
  sensors.requestTemperatures();
  temperature = sensors.getTempCByIndex(0);

  gravityTds.setPin(TdsSensorPin);
  gravityTds.setAref((float) vref);  //reference voltage on ADC, default 5.0V on Arduino UNO
  gravityTds.setAdcRange(4096);  //1024 for 10bit ADC;4096 for 12bit ADC
  gravityTds.begin();  //initialization
  delay(2*1000);
}

void loop() {
  sensors.requestTemperatures();
  temperature = sensors.getTempCByIndex(0);
  // set the temperature and execute temperature compensation
  gravityTds.setTemperature(temperature);  // set the temperature and execute temperature compensation
  gravityTds.update();  //sample and calculate
  tdsValue = gravityTds.getTdsValue();  // then get the value
  
  Serial.print("suhu: "); Serial.println(temperature);
  // Serial.print(tdsValue,0);
  // Serial.println("ppm");
  // kValue = ec
  Serial.print("kvalue: "); Serial.println(gravityTds.getKvalue());
  Serial.print("ec25: "); Serial.println(gravityTds.getEcValue());
  Serial.print("analog Value: "); Serial.println(gravityTds.getAnalogValue());
  Serial.print("analog pin: "); Serial.println(gravityTds.getPin());
  Serial.print("voltage: "); Serial.println(gravityTds.getVoltage());
  Serial.println();
  delay(5000U);
}
