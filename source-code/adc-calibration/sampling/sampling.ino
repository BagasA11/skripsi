
#define POTPIN 34
#define V_REFERENCE 1114
void setup() {
  // put your setup code here, to run once:
  pinMode(POTPIN, INPUT);
  Serial.begin(9600);
  analogSetAttenuation(ADC_11db);
  // analogSetCycles(8);
  // analogSetClockDiv(1);
  Serial.println();
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long start=millis();
  int total=0;
  for(int i=0;i<20;i++){
    int vv=analogRead(POTPIN);
    total+=vv;
  }

  float avg=total/20;
  unsigned long takenTime=millis()-start;
  // float avg=analogRead(POTPIN);
  float vin=getV1(avg);
  Serial.print(avg); Serial.print(", ");
  Serial.print(vin); Serial.print(", "); 
  Serial.println(takenTime);
  delay(5500);
}

float getVoltage(float adc){
  float calibration=1.079;
  return adc / 4095.0 * 3.3 * (1100 / (float)V_REFERENCE) * calibration;
}

float getV1(float adc){
  return adc/4095.0 * 3.3;
}