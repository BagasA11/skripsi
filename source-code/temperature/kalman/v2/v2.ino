#include <OneWire.h>
#include <DallasTemperature.h>

// Data wire is plugged into GPIO4 on the ESP32
#define ONE_WIRE_BUS 18

// Setup a oneWire instance to communicate with any OneWire device
OneWire oneWire(ONE_WIRE_BUS);

// Pass oneWire reference to DallasTemperature sensor
DallasTemperature sensors(&oneWire);

float xt1_t1_1 = 0.0, pt1_t1_1 = 1.0;  // Q1 = r/10
float xt1_t1_2 = 0.0, pt1_t1_2 = 1.0;  // Q2 = r/4
float xt1_t1_3 = 0.0, pt1_t1_3 = 1.0;  // Q3 = r/2
// float xt1_t1_4 = 0.0, pt1_t1_4 = 1.0;  // Q4 = r

float r = 4; //R=error**2, error ds18b20 at 100 celcius are +-2 celcius. see datasheet
// float q1 = r/10, q2 = r/4, q3 = r/2, q4 = r;
float q1 = 2*r, q2 = r, q3=r/2;

int second = 1;

void setup() {
  Serial.begin(9600);
  sensors.begin();
  // sensors.setResolution(12);

  delay(10*1000);
  sensors.requestTemperatures();
  for(int u=0;u<60;u++){
    sensors.getTempCByIndex(0);
  }
    float temp0 = sensors.getTempCByIndex(0);
  // float temp0

  // Inisialisasi keempat filter di suhu awal
  // xt1_t1_1 = temp0; xt1_t1_2 = temp0; xt1_t1_3 = temp0; xt1_t1_4 = temp0;
  xt1_t1_1 = temp0; xt1_t1_2 = temp0; xt1_t1_3 = temp0;

  // delay(40*1000); // delay penyesuaian termometer
}

void loop() {
  sensors.requestTemperatures();
  float yt = sensors.getTempCByIndex(0);

  // Filter 1: Q1 = 2r
  float xt_t1_1 = xt1_t1_1;
  float pt_t1_1 = pt1_t1_1 + q1;
  float K1 = pt_t1_1 / (pt_t1_1 + r);
  float xtt_1 = xt_t1_1 + K1 * (yt - xt_t1_1);
  float ptt_1 = (1 - K1) * pt_t1_1;

  // Filter 2: Q2 = r
  float xt_t1_2 = xt1_t1_2;
  float pt_t1_2 = pt1_t1_2 + q2;
  float K2 = pt_t1_2 / (pt_t1_2 + r);
  float xtt_2 = xt_t1_2 + K2 * (yt - xt_t1_2);
  float ptt_2 = (1 - K2) * pt_t1_2;

  // Filter 3: Q3 = r/2
  float xt_t1_3 = xt1_t1_3;
  float pt_t1_3 = pt1_t1_3 + q3;
  float K3 = pt_t1_3 / (pt_t1_3 + r);
  float xtt_3 = xt_t1_3 + K3 * (yt - xt_t1_3);
  float ptt_3 = (1 - K3) * pt_t1_3;

  // // Filter 4: Q4 = r
  // float xt_t1_4 = xt1_t1_4;
  // float pt_t1_4 = pt1_t1_4 + q4;
  // float K4 = pt_t1_4 / (pt_t1_4 + r);
  // float xtt_4 = xt_t1_4 + K4 * (yt - xt_t1_4);
  // float ptt_4 = (1 - K4) * pt_t1_4;

  // Log semua hasil filter ke serial monitor untuk plotter
  Serial.print(second);
  Serial.print(". ");
  Serial.print("raw:"); Serial.print(yt, 3);
  Serial.print(",v2k1:"); Serial.print(xtt_1, 3);
  Serial.print(",v2k2:"); Serial.print(xtt_2, 3);
  Serial.print(",v2k3:"); Serial.println(xtt_3, 3);
  // Serial.print(",k4:"); Serial.println(xtt_4, 3);

  // Update nilai untuk next step
  xt1_t1_1 = xtt_1; pt1_t1_1 = ptt_1;
  xt1_t1_2 = xtt_2; pt1_t1_2 = ptt_2;
  xt1_t1_3 = xtt_3; pt1_t1_3 = ptt_3;
  // xt1_t1_4 = xtt_4; pt1_t1_4 = ptt_4;
  delay(1000);
  second++;
}
