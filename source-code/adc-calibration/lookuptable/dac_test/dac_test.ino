int dacValue = 96;            // Nilai DAC 0 - 255
int dacPin = 25;              // DAC channel 1 = GPIO25
float vRef = 3.3;             // Tegangan referensi DAC ESP32 (umumnya 3.3V)
float voltageOut = 0;         // Variabel hasil hitung
int dacArr[]={64,96,128,192,255};

void setup() {
  Serial.begin(9600);
  
  
}

void loop() {
  // kosong, cukup sekali ditampilkan// Tulis nilai ke DAC
  dacWrite(dacPin, dacValue);

  // Hitung tegangan output
  voltageOut = (dacValue / 255.0) * vRef;

  // Tampilkan ke serial monitor
  Serial.print(dacValue);
  Serial.print(",");
  Serial.println(voltageOut, 3); // 3 angka di belakang koma
  delay(100);
}

/*
output:
dac:calculation, multimeter
64:0.828, 0.83
96:1.242, 1.23
128:1.656,1.91
192:2.485, 2.36
255:3.3, 3.13
*/