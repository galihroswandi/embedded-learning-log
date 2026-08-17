# Topik 08 — Complementary Filter (ESP32)

## [KONSEP]

Data raw accel dan gyro dari topik 07 sama-sama punya masalah kalau
dipakai sendirian untuk menghitung sudut kemiringan:

- **Accelerometer**: akurat untuk jangka panjang (tidak drift), tapi
  SANGAT berisik/noisy untuk perubahan cepat — getaran drone bikin
  datanya melompat-lompat.
- **Gyroscope**: halus untuk perubahan cepat (bagus untuk gerakan
  instan), tapi errornya terakumulasi seiring waktu ("drift") karena
  kamu mengintegralkan (menjumlahkan terus-menerus) kecepatan sudut.

**Complementary filter** menggabungkan keduanya: ambil sebagian besar
dari gyro (untuk respons cepat & halus), tapi "koreksi" sedikit-sedikit
pakai accel (supaya tidak drift jangka panjang). Analogi ke JS/TS:
mirip seperti debounce + throttle digabung — kamu percaya update
cepat (gyro) tapi tetap "kalibrasi ulang" secara berkala dari sumber
yang lebih stabil (accel).

Rumus umum complementary filter:
```
sudut = alpha * (sudut_sebelumnya + gyro_rate * dt) + (1 - alpha) * sudut_accel
```
`alpha` biasanya sekitar 0.96-0.98 (96-98% percaya gyro, 2-4% koreksi
dari accel).

### Fungsi baru: `atan2()`

```cpp
double atan2(double y, double x);
```
Fungsi matematika standar (dari `<math.h>`, otomatis tersedia di
Arduino) untuk menghitung sudut (dalam radian) dari komponen Y dan X
— dipakai untuk menghitung sudut kemiringan dari data accelerometer
(misal sudut roll dari accelY dan accelZ).

Contoh pemakaian singkat, berdiri sendiri:

```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  double y = 1.0;
  double x = 1.0;
  double sudutRadian = atan2(y, x);
  double sudutDerajat = sudutRadian * 180.0 / PI; // PI sudah tersedia di Arduino.h
  Serial.println(sudutDerajat); // harus cetak 45
}

void loop() {}
```

### Menghitung `dt` (delta time) pakai `millis()`

Kamu butuh `dt` (selisih waktu dalam detik) untuk integrasi gyro.
Pola: simpan `millis()` terakhir, hitung selisih ke `millis()`
sekarang, konversi dari milidetik ke detik (`/1000.0`).

```cpp
unsigned long waktuSekarang = millis();
double dt = (waktuSekarang - waktuTerakhir) / 1000.0;
waktuTerakhir = waktuSekarang;
```

## [ATURAN]

- Konversi raw accel/gyro ke satuan fisik dulu sebelum dipakai filter
  — raw value dari topik 07 masih dalam skala sensor mentah (LSB),
  bukan satuan derajat/detik atau g. Untuk MPU6050 default setting:
  bagi raw accel dengan `16384.0` untuk dapat satuan "g", bagi raw
  gyro dengan `131.0` untuk dapat satuan derajat/detik.
- `dt` HARUS dihitung ulang tiap iterasi `loop()` — jangan pakai nilai
  konstan/asumsi, karena waktu tiap iterasi `loop()` tidak selalu
  sama persis.
- Hasil `atan2()` dalam RADIAN, bukan derajat — perlu dikali
  `180.0 / PI` untuk konversi ke derajat kalau kamu mau angka yang
  familiar (0-360 atau -180 sampai 180).
- Common mistake pemula: pakai `alpha` yang salah arah (misal 0.02
  dikalikan ke gyro, 0.98 ke accel) — hasilnya jadi drift parah
  karena kepercayaan justru terbalik.

## [TANTANGAN]

Lanjutkan dari kode topik 07 (baca raw accel/gyro). Tambahkan
perhitungan sudut ROLL memakai complementary filter, gabungan dari
`atan2(accelY, accelZ)` (sumber accel) dan integrasi `gyroX` (sumber
gyro). Cetak hasil sudut roll ke Serial Monitor.

```cpp
#include <Arduino.h>
#include <Wire.h>

const int MPU_ADDR = 0x68;
const double ALPHA = 0.98;

int16_t accelX, accelY, accelZ;
int16_t gyroX, gyroY, gyroZ;

double sudutRoll = 0;
unsigned long waktuTerakhir = 0;

void setup()
{
  Serial.begin(115200);
  Wire.begin();

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  waktuTerakhir = millis();
}

void loop()
{
  // (bagian baca raw data sama seperti topik 07 — bisa kamu salin
  // dari kode topik 07 kamu sendiri)

  // TODO: hitung dt dari selisih millis(), update waktuTerakhir
  // TODO: konversi accelY, accelZ, gyroX ke satuan fisik (g dan deg/s)
  // TODO: hitung sudut dari accel pakai atan2(), konversi ke derajat
  // TODO: gabungkan gyro (integrasi) + accel (koreksi) pakai rumus
  //       complementary filter, simpan ke sudutRoll
  // TODO: cetak sudutRoll ke Serial Monitor
  // TODO: delay kecil
}
```

## [JALANKAN]

1. Upload kode (gabungkan dengan bagian baca raw data dari topik 07).
2. Buka Serial Monitor — harus muncul angka sudut roll yang relatif
   stabil saat sensor diam.
3. Miringkan sensor perlahan — angka harus mengikuti kemiringan
   dengan halus, TIDAK melompat-lompat kasar seperti accel mentah,
   dan TIDAK terus "hanyut" menjauh dari 0 saat sensor didiamkan
   kembali di posisi datar (itu tanda drift gyro murni).

## [CEK PAHAM]

1. Kenapa accelerometer sendirian tidak cukup untuk menghitung sudut
   kemiringan yang halus, dan kenapa gyroscope sendirian tidak cukup
   untuk jangka panjang?
2. Coba jelaskan efek mengubah `ALPHA` dari 0.98 menjadi, katakanlah,
   0.5 — apa yang akan berubah dari perilaku sudutRoll yang dihasilkan?
3. Kenapa `dt` harus dihitung ulang tiap iterasi (dinamis), bukan
   pakai angka tetap seperti `0.2` (asumsi delay 200ms selalu tepat)?
