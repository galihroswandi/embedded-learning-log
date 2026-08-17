# Topik 06 — Komunikasi I2C (ESP32)

## [KONSEP]

Mulai topik ini kita pindah ke **ESP32** (bukan Arduino Uno lagi),
karena kita butuh I2C untuk komunikasi dengan sensor MPU6050
(accelerometer + gyroscope) yang akan dipakai untuk flight controller.

**Perbedaan penting Uno vs ESP32** yang perlu kamu tahu:
- Uno: pin I2C tetap di pin A4 (SDA) dan A5 (SCL).
- ESP32: pin I2C default biasanya GPIO 21 (SDA) dan GPIO 22 (SCL),
  TAPI ESP32 punya fleksibilitas — pin I2C bisa di-assign ulang ke
  GPIO lain lewat parameter `Wire.begin(sda, scl)`.
- Uno beroperasi di 5V, ESP32 di 3.3V — MPU6050 kebanyakan modul
  breakout sudah mendukung 3.3V-5V, tapi selalu cek datasheet modul
  yang kamu pakai sebelum menyambungkan.

I2C adalah protokol komunikasi 2 kabel (SDA = data, SCL = clock) yang
memungkinkan satu microcontroller ("master") berbicara dengan banyak
device ("slave") lewat alamat unik masing-masing. Analogi ke JS/TS:
mirip seperti HTTP request ke endpoint API berbeda — tiap device I2C
punya "alamat" (semacam URL) yang membedakannya, dan kamu
"request"/"kirim data" ke alamat spesifik itu.

### Fungsi baru: `Wire` library

Semua fungsi berikut dari `#include <Wire.h>`:

```cpp
void Wire.begin();
```
Inisialisasi I2C dengan pin default ESP32 (GPIO 21/22).

```cpp
void Wire.beginTransmission(uint8_t address);
```
Mulai "sesi" komunikasi ke device dengan alamat I2C tertentu
(alamat 7-bit, misal `0x68` untuk MPU6050 default).

```cpp
uint8_t Wire.endTransmission();
```
Akhiri sesi transmisi, kirim data yang sudah di-queue. Return value:
0 jika sukses, angka lain jika error (berguna untuk deteksi apakah
device merespons).

```cpp
uint8_t Wire.requestFrom(uint8_t address, uint8_t quantity);
```
Minta `quantity` byte data dari device di `address` tertentu.

```cpp
int Wire.available();
```
Return jumlah byte yang sudah diterima dan siap dibaca.

```cpp
int Wire.read();
```
Baca satu byte dari buffer yang diterima.

Contoh pemakaian singkat — I2C scanner (mencari alamat device yang
terhubung), berdiri sendiri:

```cpp
#include <Arduino.h>
#include <Wire.h>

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

## [ATURAN]

- Alamat I2C itu 7-bit (0-127), biasanya ditulis dalam heksadesimal
  (misal `0x68`). MPU6050 defaultnya `0x68` (atau `0x69` kalau pin
  AD0 dihubungkan ke HIGH).
- SDA dan SCL WAJIB dipasangi resistor pull-up (biasanya 4.7kΩ) ke
  VCC — kebanyakan breakout module MPU6050 SUDAH menyertakan resistor
  ini di board-nya, jadi biasanya tidak perlu tambah eksternal, tapi
  perlu kamu ketahui alasannya ada.
- `Wire.endTransmission()` return 0 berarti device MERESPONS — bukan
  berarti komunikasi datanya sudah benar, cuma berarti ada device di
  alamat itu.
- Common mistake pemula: lupa `Wire.begin()` di `setup()` sebelum
  memakai fungsi Wire lainnya.
- Jangan sambung SDA/SCL terbalik — SDA ke SDA, SCL ke SCL. Kalau
  tertukar, device tidak akan terdeteksi sama sekali.

## [TANTANGAN]

Buat program I2C scanner untuk ESP32 yang mendeteksi semua device
I2C yang terhubung, lalu cetak alamatnya lewat Serial Monitor.
Program harus scan alamat 1-126, dan untuk tiap alamat yang
merespons (`endTransmission()` return 0), cetak alamatnya dalam
format heksadesimal.

```cpp
#include <Arduino.h>
#include <Wire.h>

void setup()
{
  // TODO: mulai Serial (baud rate 115200)
  // TODO: mulai Wire
}

void loop()
{
  // TODO: loop dari alamat 1 sampai 126
  // TODO: untuk tiap alamat, mulai transmission, cek hasil endTransmission
  // TODO: kalau hasilnya 0 (device merespons), cetak alamatnya (format HEX)
  // TODO: kasih delay beberapa detik sebelum scan ulang
}
```

## [JALANKAN]

1. Sambungkan MPU6050: VCC ke 3.3V ESP32, GND ke GND, SDA ke GPIO 21,
   SCL ke GPIO 22.
2. Upload kode, buka Serial Monitor (baud rate 115200).
3. Harus muncul minimal satu alamat terdeteksi — kalau MPU6050
   normal, biasanya `0x68`.
4. Kalau tidak ada yang terdeteksi, cek kabel SDA/SCL (mungkin
   tertukar) atau sambungan power.

## [CEK PAHAM]

1. Kenapa I2C butuh "alamat" untuk tiap device, sedangkan komunikasi
   yang lebih sederhana (misal satu LED satu pin) tidak butuh
   konsep alamat sama sekali?
2. `Wire.endTransmission()` return 0 artinya apa persisnya — apakah
   itu jaminan data yang kamu kirim/minta itu BENAR, atau cuma
   jaminan device-nya ADA dan merespons?
3. Kalau kamu punya 2 sensor I2C berbeda dengan alamat sama persis
   (misal keduanya default `0x68`), menurutmu apa masalah yang akan
   terjadi, dan kira-kira ada fitur apa di hardware MPU6050 (lihat
   [ATURAN] soal pin AD0) yang bisa menyelesaikan masalah itu?
