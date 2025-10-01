#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 18  // GPIO18 untuk OneWire

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

const int buf10 = 10;
const int buf20 = 20;
const int buf30 = 30;
float suhuBuffer10[buf10], suhuBuffer20[buf20], suhuBuffer30[buf30];
int idx10 = 0, idx20 = 0, idx30 = 0;
bool penuh10 = false, penuh20 = false, penuh30 = false;
int detik = 1;

// Fungsi median
float hitungMedian(float buf[], int bs, bool penuh) {
  float median = buf[0];
  if (penuh) {
    float sorted[bs];
    memcpy(sorted, buf, sizeof(float) * bs);
    // Bubble sort
    for (int i = 0; i < bs - 1; i++) {
      for (int j = 0; j < bs - i - 1; j++) {
        if (sorted[j] > sorted[j + 1]) {
          float temp = sorted[j];
          sorted[j] = sorted[j + 1];
          sorted[j + 1] = temp;
        }
      }
    }
    median = sorted[bs / 2]; // Nilai tengah
  }
  return median;
}

void setup() {
  Serial.begin(9600);
  sensors.begin();
  Serial.println("setup");
  delay(10*1000);
  sensors.requestTemperatures();
  for(int u=0;u<60;u++){
    sensors.getTempCByIndex(0);
  }

  delay(40*1000);
  Serial.println();
}

void loop() {
  sensors.requestTemperatures();
  float suhuRaw = sensors.getTempCByIndex(0);

  // Buffer window 10
  suhuBuffer10[idx10] = suhuRaw;
  idx10++;
  if (idx10 >= buf10) {
    idx10 = 0; penuh10 = true;
  }
  // Buffer window 20
  suhuBuffer20[idx20] = suhuRaw;
  idx20++;
  if (idx20 >= buf20) {
    idx20 = 0; penuh20 = true;
  }
  // Buffer window 30
  suhuBuffer30[idx30] = suhuRaw;
  idx30++;
  if (idx30 >= buf30) {
    idx30 = 0; penuh30 = true;
  }

  // Median computation
  float median10 = hitungMedian(suhuBuffer10, buf10, penuh10);
  float median20 = hitungMedian(suhuBuffer20, buf20, penuh20);
  float median30 = hitungMedian(suhuBuffer30, buf30, penuh30);

  // Tampilkan multi-filter ke Serial Plotter
  Serial.print(detik);
  Serial.print(". Raw:");
  Serial.print(suhuRaw);
  Serial.print(",Median10:");
  Serial.print(median10);
  Serial.print(",Median20:");
  Serial.print(median20);
  Serial.print(",Median30:");
  Serial.println(median30);

  delay(1000); // 1 detik
  detik++;
}
