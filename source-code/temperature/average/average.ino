#include "OneWire.h"
#include "DallasTemperature.h"

#define oneWirePin 18

OneWire oneWire(oneWirePin);
DallasTemperature sensors(&oneWire);

const int windowSize10 = 10;
const int windowSize20 = 20;
const int windowSize30 = 30;

float suhuBuffer10[windowSize10];
float suhuBuffer20[windowSize20];
float suhuBuffer30[windowSize30];

int idx10 = 0;
int idx20 = 0;
int idx30 = 0;

bool bufferPenuh10 = false;
bool bufferPenuh20 = false;
bool bufferPenuh30 = false;

int detik = 1;

void setup() {
  Serial.begin(9600);
  Serial.println("mulai....");
  sensors.begin();
  delay(15*1000);
  sensors.requestTemperatures();
  for(int u=0;u<60;u++){
    sensors.getTempCByIndex(0);
  }
  Serial.println();
  Serial.println();

  delay(30*1000);
}

void loop() {
  sensors.requestTemperatures();
  float suhuRaw = sensors.getTempCByIndex(0);

  // Update buffer window 10
  suhuBuffer10[idx10] = suhuRaw;
  idx10++;
  if (idx10 >= windowSize10) {
    idx10 = 0;
    bufferPenuh10 = true;
  }

  // Update buffer window 20
  suhuBuffer20[idx20] = suhuRaw;
  idx20++;
  if (idx20 >= windowSize20) {
    idx20 = 0;
    bufferPenuh20 = true;
  }

  // Update buffer window 30
  suhuBuffer30[idx30] = suhuRaw;
  idx30++;
  if (idx30 >= windowSize30) {
    idx30 = 0;
    bufferPenuh30 = true;
  }

  // Hitung rata-rata untuk masing-masing window
  float avg10 = getAverage(suhuBuffer10, bufferPenuh10 ? windowSize10 : idx10);
  float avg20 = getAverage(suhuBuffer20, bufferPenuh20 ? windowSize20 : idx20);
  float avg30 = getAverage(suhuBuffer30, bufferPenuh30 ? windowSize30 : idx30);

  // Tampilkan ke Serial Plotter
  Serial.print(detik);
  Serial.print(". Raw:");
  Serial.print(suhuRaw);
  Serial.print(", Average10:");
  Serial.print(avg10);
  Serial.print(", Average20:");
  Serial.print(avg20);
  Serial.print(", Average30:");
  Serial.println(avg30);

  delay(1000); // Pembacaan setiap 1 detik
  detik++;
}

float getAverage(float input[], int length){
  if(length == 0) return 0.0;
  float total = 0.0;
  for (int i=0; i<length; i++){
    total += input[i];
  }
  return total / length;
}
