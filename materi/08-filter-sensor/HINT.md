# Hint — Topik 08 (Complementary Filter)

## Hint 1 (general)
Urutan logika di `loop()`: (1) baca raw data, (2) hitung dt, (3)
konversi satuan, (4) hitung sudut dari accel via atan2, (5) gabung
gyro+accel jadi sudutRoll baru, (6) cetak.

## Hint 2 (lebih spesifik)
```cpp
double accelAngle = atan2(accelY / 16384.0, accelZ / 16384.0) * 180.0 / PI;
double gyroRate = gyroX / 131.0;
sudutRoll = ALPHA * (sudutRoll + gyroRate * dt) + (1 - ALPHA) * accelAngle;
```

## Hint 3 (hampir jawaban)
```cpp
void loop() {
  // ... baca raw accel/gyro seperti topik 07 ...

  unsigned long waktuSekarang = millis();
  double dt = (waktuSekarang - waktuTerakhir) / 1000.0;
  waktuTerakhir = waktuSekarang;

  double accelAngle = atan2(accelY / 16384.0, accelZ / 16384.0) * 180.0 / PI;
  double gyroRate = gyroX / 131.0;

  sudutRoll = ALPHA * (sudutRoll + gyroRate * dt) + (1 - ALPHA) * accelAngle;

  Serial.println(sudutRoll);
  delay(200);
}
```
