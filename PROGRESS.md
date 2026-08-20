# Progress Belajar Arduino → Flight Controller

Status: belum mulai | sedang coba sendiri | stuck-baca hint | selesai

| # | Topik | Board | Status |
|---|-------|-------|--------|
| 01 | dasar-syntax (LED blink, delay()) | ESP32 (awalnya Uno, sudah selesai sebelum pindah board — belum diverifikasi ulang di ESP32) | selesai |
| 02 | digital-io (pinMode/digitalWrite/digitalRead, button) | ESP32 | sedang coba sendiri |
| 03 | millis-non-blocking (delay() vs millis()) | ESP32 | belum mulai |
| 04 | analog-pwm (analogWrite(), LED fade) | ESP32 | belum mulai |
| 05 | transistor-switching (transistor NPN sebagai switch) | ESP32 | belum mulai |
| 06 | komunikasi-i2c (Wire.h, I2C scanner MPU6050) | ESP32 | belum mulai |
| 07 | sensor-mpu6050 (baca raw data accel/gyro) | ESP32 | belum mulai |
| 08 | filter-sensor (complementary filter sederhana) | ESP32 | belum mulai |
| 09 | serial-debugging (Serial.begin/print/println) | ESP32 | belum mulai |
| 10 | menuju-flight-controller (ringkasan & diagram alur) | ESP32 | belum mulai |

## Catatan / pertanyaan yang masih mengganjal

- **2026-08-20: pindah board.** Semua topik (01-10) sekarang dikerjakan
  pakai ESP32 saja, project "Learn Arduino" (Uno) tidak dipakai lagi
  (dibiarkan sebagai arsip, tidak dihapus). Folder materi dipindah dari
  `Learn Arduino/materi/` ke `Learn-ESP32/materi/`. Materi topik 02
  sudah disesuaikan pin-nya ke ESP32 (LED di GPIO 16, button di GPIO 4).
  Materi topik 03-10 BELUM disesuaikan (masih ada kemungkinan referensi
  pin/istilah Uno) — sesuaikan saat topik itu mulai dikerjakan.
- Topik 02: LED sudah diwiring sendiri di breadboard (GPIO 16, lewat
  resistor 220Ω), sesuai `Learn-ESP32/src/main.cpp` saat ini. Push
  button + logika baca tombol belum ditulis — lanjut dari sini.

### Topik 02 — insight wiring push button (breadboard)

**Gagal** (LED nyala terus, gak peduli tombol ditekan/tidak) — pin 7
dan GND dipasang di baris (row) yang SAMA, di sisi kiri/kanan gap
breadboard:

```
  a  b  c  d  e | f  g  h  i  j
9 [pin7]  .  . [kaki] . | . [kaki]  .  . [GND]
```

**Berhasil** — pin 7 dan GND disilangkan, dipasang di baris yang
BEDA (bukan sejajar):

```
  a  b  c  d  e | f  g  h  i  j
9    .  .  . [kaki] . | . [kaki]  .  . [GND]
11 [pin7] .  . [kaki] . | . [kaki]  .  .  .
```

**Insight:** dua kaki tombol yang ada di baris yang sama TIDAK BOLEH
diasumsikan otomatis "satu terminal internal yang sama". Kalau pin 7
dan GND kebetulan nyambung ke sisi tombol yang sama (baris sejajar),
hasilnya short permanen (selalu LOW). Aturan aman: pin sinyal dan GND
harus ditempatkan di baris yang BERBEDA supaya masing-masing kena sisi
saluran yang berbeda dari saklar, dan cuma nyambung saat tombol
ditekan. Kalau ragu, cek pakai `Serial.println(digitalRead(pin))` —
kalau nilainya gak pernah berubah walau tombol dipencet/dilepas,
curigai wiring (short), bukan kode.
