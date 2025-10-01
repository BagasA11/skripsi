#include "esp_adc_cal.h"
#define POTPIN 34


void setup()
{
  pinMode(POTPIN, INPUT);
  Serial.begin(9600);
}

void loop()
{
  Serial.println(getVref());
  delay(500);
}

uint32_t getVref()
{
  esp_adc_cal_characteristics_t adc_chars;
  esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_12, 1100, &adc_chars);
  return adc_chars.vref;

}