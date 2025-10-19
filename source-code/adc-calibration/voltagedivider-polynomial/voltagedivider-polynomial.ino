#define PIN 34
int idx=0;
void setup() {
  // put your setup code here, to run once:
  pinMode(PIN, INPUT);
  analogSetAttenuation(ADC_11db);
  Serial.begin(115200);
  Serial.println("\n");
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("["); Serial.print(idx); Serial.println("]");
  for(int i=0; i<100; i++){
    if(i%25==0){
      Serial.println();
    }
    int analog=analogRead(PIN);
    Serial.print(analog); Serial.print(" ");
    delay(10);
  }
  delay(10000);
}
