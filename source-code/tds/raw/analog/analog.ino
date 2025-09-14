#define TdsSensorPin 34 
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:
  int v = analogRead(TdsSensorPin);
  int p = v*100/4095;
  Serial.print("analog:"); Serial.print(v);
  Serial.print(", %:"); Serial.println(p);
  delay(2000);
}
