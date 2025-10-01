#include <driver/dac.h>
// #define DAC_CH1 25
#define ADC_PIN 35
// #define GRAPH      // uncomment this for print on Serial Plotter
#define FLOAT_LUT     // uncomment this if you need float LUT
// #define ADC_PIN 35    // GPIO 35 = A7, uses any valid Ax pin as you wish
float Results[4097];
float Res2[4096*5];
// float analogArr[4097];
// dac_channel_t dac_ch1=25;
// float dac[4097];

void dumpResults() {
  for (int i=0; i<4096; i++) {
    if (i % 16 == 0) {
      Serial.println();
      Serial.print(i); Serial.print(" - ");
      delay(5000);
    }
    Serial.print(Results[i], 2); Serial.print(", ");
    delay(500);
  }
  Serial.println();
}

void dumpResultsV2() {
  for (int i=0; i<4096; i++) {
    if (i % 16 == 0) {
      Serial.println();
      delay(5000);
    }
    Serial.print(i);Serial.print(":");
    Serial.print(Results[i], 2); Serial.print(", ");
    delay(500);
  }
  Serial.println();
}

float averageDac_ToAdc(dac_channel_t dac_channel, int dacValue, int pin){
  float total=0;
  for (int i=0;i<10;i++){
    dac_output_voltage(dac_channel, (dacValue&0xff));
    delayMicroseconds(100);
    // Serial.print("x");
    total+=analogRead(pin);
  }
  // Serial.println();
  return total/10;
}

void dumpRes2() {
  Serial.println(F("Dump Res2 data..."));
  for (int i=0; i<(5*4096); i++) {
      if (i % 16 == 0) {
        Serial.println(); Serial.print(i); Serial.print(" - ");
      }
      Serial.print(Res2[i],3); Serial.print(", ");
    }
    Serial.println();
}

void setup() {
  // put your setup code here, to run once:
  dac_output_enable(DAC_CHANNEL_1);
  Serial.begin(115200);
  pinMode(ADC_PIN, INPUT);
  delay(20*1000);
}

void loop() {
  
  Serial.print(F("Test Linearity "));
    for (int j=0; j<500; j++) {
      if (j % 100 == 0) {Serial.println();Serial.println(".");}
      for (int i=0;i<256;i++) {
          dac_output_voltage(DAC_CHANNEL_1, (i&0xff));
          float v = analogRead(ADC_PIN);
          // float v = averageDac_ToAdc(DAC_CHANNEL_1, i, (int)ADC_PIN);
          Results[i*16]=0.9*Results[i*16] + 0.1*v;
      }
    }
    Serial.println();
    // dumpResults();

    Serial.println(F("Calculate interpolated values .."));
    Results[4096] = 4095.0;
    for (int i=0; i<256; i++) {
       for (int j=1; j<16; j++) {
          Results[i*16+j] = Results[i*16] + (Results[(i+1)*16] - Results[(i)*16])*(float)j / (float)16.0;
       }
    }
    // dumpResults();

    Serial.println(F("Generating LUT .."));
    for (int i=0; i<4096; i++) {
        Results[i]=0.5 + Results[i];
    }
    // dumpResults();

    Results[4096]=4095.5000;
    for (int i=0; i<4096; i++) {
       for (int j=0; j<5; j++) {
          Res2[i*5+j] = Results[i] + (Results[(i+1)] - Results[i]) * (float)j / (float)10.0;
       }
    }
    // dumpRes2();

    for (int i=1; i<4096; i++) {
        int index;
        float minDiff=99999.0;
        for (int j=0; j<(5*4096); j++) {
            float diff=fabs((float)(i) - Res2[j]);
            if(diff<minDiff) {
                minDiff=diff;
                index=j;
            }
        }
        Results[i]=(float)index;
    }
    // dumpResults();

    for (int i=0; i<(4096); i++) {
        Results[i]/=5;
    }
    // dumpResultsV2();
    // delay(60*1000);
    Results[0]=0;
    Results[4095]=4095.0000;
    // Serial.println(Results[0]);
    for(int i=0;i<4095;i++){
      if(i%20==0){
        Serial.println();
      }
      Serial.print(Results[i],4);Serial.print(", ");
    }
    Serial.println(Results[4095]);
    delay(60*1000);
  
  // #ifdef GRAPH

  //   while(1) {
  //     for (int i=2; i<256; i++) {
  //       dac_output_voltage(DAC_CHANNEL_1, (i & 0xff));
  //       delayMicroseconds(100);
  //       float r = Results[analogRead(ADC_PIN)];
  //       Serial.print(i*16); Serial.print(" "); Serial.println(r);
  //     }
  //   }

  // #else

  //   Serial.println();

  // #ifdef FLOAT_LUT
  //   Serial.println("const float ADC_LUT[4096] = { 0,");
  //   for (int i=1; i<4095; i++) {
  //      Serial.print(Results[i],4); Serial.print(",");
  //      if ((i%15)==0) Serial.println();
  //   }
  //   Serial.println(Results[4095]);
  //   Serial.println("};");
  //   delay(60*1000);
  // #else
  //   Serial.println("const int ADC_LUT[4096] = { 0,");
  //   for (int i=1; i<4095; i++) {
  //     if ((i%10)==0) Serial.println();
  //     Serial.print((int)Results[i]); Serial.print(",");
  //   }
  //   Serial.println((int)Results[4095]);
  //   Serial.println("};");
  // #endif
  //   while(1);
  // #endif
}
