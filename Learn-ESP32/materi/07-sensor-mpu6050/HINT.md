# Hint — Topik 07 (Sensor MPU6050)

## Hint 1 (general)
Bangunkan sensor di `setup()` mirip pola `beginTransmission` →
`write` → `endTransmission` yang sudah kamu pakai di topik 06, cuma
kali ini `write` dua kali: register address, lalu value yang mau
ditulis ke register itu.

## Hint 2 (lebih spesifik)
Membangunkan sensor:
```cpp
Wire.beginTransmission(MPU_ADDR);
Wire.write(0x6B);
Wire.write(0);
Wire.endTransmission(true);
```
Baca data: gunakan `Wire.read()` berpasangan, gabung dengan
`(Wire.read() << 8) | Wire.read()`.

## Hint 3 (hampir jawaban)
```cpp
void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14);

  accelX = (Wire.read() << 8) | Wire.read();
  accelY = (Wire.read() << 8) | Wire.read();
  accelZ = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // skip temperature
  gyroX = (Wire.read() << 8) | Wire.read();
  gyroY = (Wire.read() << 8) | Wire.read();
  gyroZ = (Wire.read() << 8) | Wire.read();

  Serial.print(accelX); Serial.print(",");
  Serial.print(accelY); Serial.print(",");
  Serial.print(accelZ); Serial.print(",");
  Serial.print(gyroX); Serial.print(",");
  Serial.print(gyroY); Serial.print(",");
  Serial.println(gyroZ);

  delay(200);
}
```
