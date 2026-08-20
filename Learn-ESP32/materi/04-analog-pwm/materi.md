# Topik 04 — Analog PWM (Arduino Uno)

## [KONSEP]

`digitalWrite()` cuma bisa HIGH (5V penuh) atau LOW (0V) — biner,
seperti boolean. Tapi untuk LED fade (redup ke terang bertahap) atau
kontrol motor kecepatan, kamu butuh nilai "di antara" — semacam
analog output.

Arduino Uno TIDAK benar-benar punya output analog asli (yang ada
cuma analog INPUT lewat pin A0-A5). Tapi ada trik bernama PWM (Pulse
Width Modulation) — pin dinyalakan-matikan sangat cepat sehingga
secara rata-rata terlihat seperti nilai tegangan di antara 0-5V.
Analogi ke JS/TS: mirip seperti CSS `opacity` yang sebenarnya di
balik layar adalah trik rendering, bukan LED fisik yang benar-benar
"setengah nyala".

### Fungsi baru: `analogWrite()`

```cpp
void analogWrite(uint8_t pin, int value);
```

- `pin`: nomor pin — HARUS pin yang mendukung PWM. Di Arduino Uno,
  pin PWM ditandai simbol `~` di board, yaitu pin **3, 5, 6, 9, 10,
  11**. Pin lain TIDAK bisa dipakai `analogWrite()`.
- `value`: angka 0-255. 0 = mati total, 255 = nyala penuh (setara
  HIGH), di antaranya = kecerahan/kecepatan proporsional.

Contoh pemakaian singkat (berdiri sendiri):

```cpp
#include <Arduino.h>

void setup() {
  pinMode(9, OUTPUT);
}

void loop() {
  analogWrite(9, 128); // kira-kira setengah kecerahan
}
```

## [ATURAN]

- Pin PWM di Uno HANYA: 3, 5, 6, 9, 10, 11. Pakai pin lain (misal
  pin 13 seperti topik sebelumnya) untuk `analogWrite()` akan gagal
  diam-diam (tidak error saat compile, tapi hasilnya tidak sesuai
  ekspektasi).
- Value di luar 0-255 tidak valid — pastikan logikamu selalu
  menghasilkan angka dalam rentang itu (kalau perlu, pakai fungsi
  `constrain()` nanti, tapi untuk sekarang cukup pastikan logikamu
  sendiri tidak keluar rentang).
- `analogWrite()` tidak butuh `pinMode(pin, OUTPUT)` secara teknis di
  beberapa versi core Arduino, TAPI tetap sertakan untuk kejelasan
  dan konsistensi kode (best practice).
- Common mistake pemula: mengira `analogWrite(pin, 5)` artinya "5
  volt" — padahal itu artinya nilai 5 dari skala 0-255 (nyaris mati).

## [TANTANGAN]

Buat LED yang terpasang di pin 9 melakukan efek "fade in — fade out"
berulang: kecerahan naik bertahap dari 0 ke 255, lalu turun bertahap
dari 255 ke 0, terus berulang. Gunakan `delay()` kecil di antara tiap
perubahan nilai (boleh pakai `delay()` untuk topik ini, tidak wajib
`millis()`).

```cpp
#include <Arduino.h>

const int PIN_LED = 9;

void setup()
{
  // TODO: set pin LED sebagai OUTPUT
}

void loop()
{
  // TODO: naikkan brightness dari 0 ke 255 bertahap (pakai for-loop),
  //       analogWrite tiap step, kasih delay kecil antar step

  // TODO: turunkan brightness dari 255 ke 0 bertahap, sama caranya
}
```

## [JALANKAN]

1. Rangkai LED + resistor (sekitar 220Ω) di pin 9 (LED external, bukan
   built-in — built-in LED pin 13 tidak PWM-capable).
2. Upload kode.
3. LED harus terlihat meredup-terang secara halus dan berulang, bukan
   berkedip on/off kasar.

## [CEK PAHAM]

1. Kenapa Arduino Uno tidak bisa `analogWrite()` di sembarang pin —
   apa yang membuat pin 3, 5, 6, 9, 10, 11 spesial dibanding pin lain?
2. Kalau kamu pakai `analogWrite(pin, 300)` (di luar rentang 0-255),
   menurutmu apa yang akan terjadi? (boleh coba sendiri untuk
   verifikasi dugaanmu)
3. PWM itu sebenarnya nyala-mati sangat cepat, bukan tegangan analog
   sungguhan. Menurutmu, kenapa mata manusia bisa "tertipu" melihatnya
   sebagai kecerahan bertahap, bukan kedipan?
