# Topik 07 — Baca Data MPU6050 (ESP32)

## [KONSEP]

Sekarang kamu akan baca data mentah (raw) dari MPU6050 — 3-axis
accelerometer (percepatan X/Y/Z) dan 3-axis gyroscope (kecepatan
sudut X/Y/Z). Kamu sudah tahu cara pakai `Wire` library dari topik
06. Sekarang kita pakai itu untuk baca REGISTER internal MPU6050.

MPU6050 punya banyak "register" (semacam alamat memori internal di
dalam chip) yang masing-masing menyimpan sepasang byte data. Analogi
ke JS/TS: mirip seperti membaca field tertentu dari sebuah object
besar — tapi di sini kamu harus tahu persis "alamat field"-nya
(register address) karena tidak ada nama field, cuma angka.

Data tiap axis (misal accel X) disimpan sebagai 16-bit signed integer,
tapi dikirim lewat I2C sebagai 2 byte terpisah (High byte + Low byte).
Kamu perlu menggabungkan keduanya pakai bit-shift (`<<`) dan bitwise
OR (`|`) — konsep C++ yang sudah kamu kuasai, cuma sekarang dipakai
dalam konteks baru.

### Fungsi baru: parameter tambahan `Wire.requestFrom()`

Kamu sudah kenal `Wire.requestFrom(address, quantity)` dari topik 06.
MPU6050 butuh kamu MEMBERITAHU register mana yang mau dibaca dulu,
sebelum minta datanya:

```cpp
Wire.beginTransmission(0x68);
Wire.write(0x3B);            // alamat register accel X high byte
Wire.endTransmission(false); // false = jangan lepas koneksi I2C dulu
Wire.requestFrom(0x68, 14);  // minta 14 byte (accel XYZ + temp + gyro XYZ)
```

### Fungsi baru: `Wire.write()`

```cpp
size_t Wire.write(uint8_t data);
```
Tulis satu byte ke buffer transmisi — dipakai di sini untuk
"memberitahu" MPU6050 mau baca dari register mana.

Contoh pemakaian singkat, baca register WHO_AM_I (register 0x75,
selalu berisi 0x68 kalau MPU6050 berfungsi normal — berguna untuk
verifikasi koneksi):

```cpp
#include <Arduino.h>
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Wire.beginTransmission(0x68);
  Wire.write(0x75); // register WHO_AM_I
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 1);

  if (Wire.available()) {
    byte hasil = Wire.read();
    Serial.println(hasil, HEX); // harus cetak 68
  }
}

void loop() {}
```

### Peta register yang kamu butuhkan (MPU6050)

| Register | Isi |
|----------|-----|
| 0x6B | PWR_MGMT_1 — perlu ditulis 0 untuk "membangunkan" sensor (default-nya sleep mode) |
| 0x3B, 0x3C | Accel X (High, Low) |
| 0x3D, 0x3E | Accel Y (High, Low) |
| 0x3F, 0x40 | Accel Z (High, Low) |
| 0x43, 0x44 | Gyro X (High, Low) |
| 0x45, 0x46 | Gyro Y (High, Low) |
| 0x47, 0x48 | Gyro Z (High, Low) |

Cara gabung High+Low byte jadi satu angka 16-bit:
```cpp
int16_t nilai = (highByte << 8) | lowByte;
```

## [ATURAN]

- WAJIB tulis `0` ke register `0x6B` (PWR_MGMT_1) di `setup()` sebelum
  baca data apapun — MPU6050 default dalam sleep mode dan tidak akan
  update data accel/gyro sampai dibangunkan.
- Urutan baca 14 byte dari `0x3B` selalu berurutan: AccelX(2) AccelY(2)
  AccelZ(2) Temp(2) GyroX(2) GyroY(2) GyroZ(2) — jangan lupa 2 byte
  temperature ada DI TENGAH antara accel dan gyro, common mistake
  pemula yang bikin data gyro ketuker.
- Tipe data hasil kombinasi HARUS `int16_t` (signed 16-bit), karena
  nilai accel/gyro bisa negatif (misal saat sensor dibalik).
- Parameter `false` di `Wire.endTransmission(false)` itu penting —
  artinya "repeated start", tidak melepas bus I2C sebelum
  `requestFrom()`. Kalau kamu pakai `true` (default), sebagian modul
  MPU6050 bisa gagal baca dengan benar.

## [TANTANGAN]

Buat program yang membangunkan MPU6050, lalu terus-menerus (di
`loop()`) baca dan cetak nilai raw accelerometer (X, Y, Z) dan
gyroscope (X, Y, Z) ke Serial Monitor.

```cpp
#include <Arduino.h>
#include <Wire.h>

const int MPU_ADDR = 0x68;

int16_t accelX, accelY, accelZ;
int16_t gyroX, gyroY, gyroZ;

void setup()
{
  Serial.begin(115200);
  Wire.begin();

  // TODO: bangunkan MPU6050 — tulis 0 ke register 0x6B (PWR_MGMT_1)
}

void loop()
{
  // TODO: beginTransmission ke MPU_ADDR
  // TODO: write register awal (0x3B), endTransmission(false)
  // TODO: requestFrom 14 byte

  // TODO: baca & gabungkan tiap pasang byte jadi accelX/Y/Z
  // TODO: SKIP 2 byte temperature (baca tapi tidak usah disimpan)
  // TODO: baca & gabungkan tiap pasang byte jadi gyroX/Y/Z

  // TODO: cetak semua nilai ke Serial Monitor
  // TODO: delay kecil (misal 200ms) supaya tidak flood serial
}
```

## [JALANKAN]

1. Upload kode, buka Serial Monitor (baud 115200).
2. Harus muncul 6 angka berulang (accelX, accelY, accelZ, gyroX,
   gyroY, gyroZ) yang terus update.
3. Coba gerakkan/miringkan sensor — nilai accel harus berubah sesuai
   arah gravitasi, nilai gyro harus berubah saat sensor diputar cepat
   dan kembali ke ~0 saat diam.

## [CEK PAHAM]

1. Kenapa MPU6050 perlu "dibangunkan" dulu (tulis 0 ke register
   0x6B) sebelum data accel/gyro bisa dibaca?
2. Jelaskan dengan bahasamu sendiri kenapa satu nilai axis (misal
   accel X) perlu 2 byte terpisah, dan bagaimana operator `<<` dan
   `|` menggabungkannya jadi satu angka utuh.
3. Kalau kamu baca 14 byte tapi salah urutan (misal kamu kira urutan
   register adalah accel-gyro-temp, padahal aslinya accel-temp-gyro),
   apa gejala yang akan kamu lihat di data hasil bacanya?
