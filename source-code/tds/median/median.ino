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

int index10=0, index20=0, index30=0;
float tdsArr10[10], tdsArr20[20], tdsArr30[30];
bool bufferPenuh10=false, bufferPenuh20=false, bufferPenuh30=false;

// int second = 1;
unsigned long printDelay=10000;
unsigned long printZero=0;
unsigned long printPoint=0;
int detik=1;

float getMedian(float arr[], int n) {
  // Salin array ke array sementara supaya array asli tidak berubah
  float temp[n];
  std::copy(arr, arr + n, temp);

  // Urutkan array
  std::sort(temp, temp + n);

  // Cek jumlah elemen ganjil/genap
  if (n % 2 != 0) {
      // Jika ganjil, kembalikan nilai tengah
      return temp[n / 2];
  } else {
      // Jika genap, kembalikan rata-rata dua nilai tengah
      return (temp[(n - 1) / 2] + temp[n / 2]) / 2.0f;
  }
}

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
  // delay(5000U);
  printZero=millis();
  Serial.println("\n");
}

void loop() {
  float tdsMd10=0, tdsMd20=0, tdsMd30=0;

  sensors.requestTemperatures();
  temperature = sensors.getTempCByIndex(0);
  gravityTds.setTemperature(temperature);
  gravityTds.update();
  float tdsValue = gravityTds.getTdsValue();

  tdsArr10[index10]=tdsValue;
  index10++;
  if(index10>=10){
    bufferPenuh10=true;
    index10=0;
  }

  tdsArr20[index20]=tdsValue;
  index20++;
  if(index20>=20){
    bufferPenuh20=true;
    index20=0;
  }

  tdsArr30[index30]=tdsValue;
  index30++;
  if(index30>=30){
    bufferPenuh30=true;
    index30=0;
  }

  if(millis()-lastTime>100){
    lastTime=millis();
    tdsMd10=getMedian(tdsArr10, bufferPenuh10? 10:index10);
    tdsMd20=getMedian(tdsArr20, bufferPenuh20? 20:index20);
    tdsMd30=getMedian(tdsArr30, bufferPenuh30? 30:index30);
  }

  // print mulai detik ke 10
  if(millis()-printZero>printDelay){
    // jeda 1 detik
    if(millis()-printPoint>1000){
      printPoint=millis();
      Serial.print(gravityTds.getKvalue()); Serial.print("k ");
      Serial.print(detik);Serial.print(". ");
      Serial.print("raw:");Serial.print(tdsValue);
      Serial.print(", med10:");Serial.print(tdsMd10);
      Serial.print(", med20:");Serial.print(tdsMd20);
      Serial.print(", med30:");Serial.println(tdsMd30);
      detik++;
    }
  }
  // delay(5000U);
}
