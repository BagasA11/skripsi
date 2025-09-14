#include <OneWire.h>
#include <DallasTemperature.h>

// Pin data sensor DS18B20 terhubung ke GPIO23
#define ONE_WIRE_BUS 18

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// unsigned long previousMillis = 0;
// const long interval = 1000; // Interval 1 detik

int detik = 1;
//R = avg(pow(xi - avg), 2)) => R = 0.07 logging interval 120s
void setup() {
  Serial.begin(9600);
  Serial.println("mulai.....");
  sensors.begin();
  sensors.setResolution(12);
  // sensors.requestTemperatures();
  // float tempC = sensors.getTempCByIndex(0);
  // Serial.print("test data: ");
  // Serial.println(tempC);
  delay(60 * 1000);
}

void loop() {
    sensors.requestTemperatures();
    float tempC = sensors.getTempCByIndex(0);

    
    Serial.print(detik);
    Serial.print(". ");
    Serial.print(", raw:");
    Serial.println(tempC); 
    delay(1000);
    detik++;
}
