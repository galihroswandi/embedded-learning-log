# Hint — Topik 06 (Komunikasi I2C)

## Hint 1 (general)
Struktur besarnya sama persis dengan contoh I2C scanner di [KONSEP]
— kamu tinggal isi ulang pola yang sama ke dalam `setup()`/`loop()`
kerangka tantangan.

## Hint 2 (lebih spesifik)
`for (byte alamat = 1; alamat < 127; alamat++)` — lakukan
`beginTransmission`/`endTransmission` di dalam loop ini, cek hasilnya
dengan `if (error == 0)`.

## Hint 3 (hampir jawaban)
```cpp
void setup() {
  Serial.begin(115200);
  Wire.begin();
}

void loop() {
  for (byte alamat = 1; alamat < 127; alamat++) {
    Wire.beginTransmission(alamat);
    byte error = Wire.endTransmission();
    if (error == 0) {
      Serial.print("Device ditemukan di alamat: 0x");
      Serial.println(alamat, HEX);
    }
  }
  delay(5000);
}
```
