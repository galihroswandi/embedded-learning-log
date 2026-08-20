# Topik 03 — millis() Non-Blocking (Arduino Uno)

## [KONSEP]

Di topik 01 kamu pakai `delay()` untuk kedip LED. Masalahnya: selama
`delay()` berjalan, seluruh program BERHENTI TOTAL — tidak bisa baca
tombol, tidak bisa cek sensor, tidak bisa apa-apa. Ini yang kamu duga
sendiri di [CEK PAHAM] topik 01 — dan itu benar, ini masalah nyata.

Analogi ke JS/TS: `delay()` itu seperti `sleep()` yang blocking —
seluruh thread berhenti. Sedangkan pola `millis()` itu lebih mirip
`setInterval()` atau event loop non-blocking — kamu terus mengecek
"apakah sudah waktunya?" tanpa pernah benar-benar berhenti, sehingga
program tetap bisa mengerjakan hal lain di sela-sela pengecekan itu.

### Fungsi baru: `millis()`

```cpp
unsigned long millis();
```

- Tidak ada parameter.
- Return value: jumlah milidetik sejak Arduino terakhir kali
  reset/nyala (tipe `unsigned long`, bukan `int` — karena angkanya
  bisa sangat besar).
- Dipanggil kapan saja, tidak pernah "menunggu" atau memblokir apapun.

Contoh pemakaian singkat (berdiri sendiri):

```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned long waktuSekarang = millis();
  Serial.println(waktuSekarang); // angka ini terus bertambah
}
```

### Pola dasar non-blocking timer

Pola umumnya: simpan "kapan terakhir kali suatu aksi terjadi" di
sebuah variabel, lalu tiap `loop()` bandingkan `millis()` sekarang
dengan waktu tersimpan itu. Kalau selisihnya sudah cukup besar,
lakukan aksi dan update waktu tersimpan.

```cpp
unsigned long waktuTerakhir = 0;
const unsigned long INTERVAL = 1000; // contoh: 1 detik

void loop() {
  if (millis() - waktuTerakhir >= INTERVAL) {
    waktuTerakhir = millis();
    // lakukan sesuatu di sini
  }
}
```

Ini bukan solusi tantangan kamu — cuma pola umum yang perlu kamu
sesuaikan sendiri.

## [ATURAN]

- Variabel penyimpan waktu HARUS bertipe `unsigned long`, sama seperti
  return type `millis()`. Kalau pakai `int`, bisa overflow/salah hitung.
- Gunakan pola `millis() - waktuTerakhir >= INTERVAL`, BUKAN
  `millis() == waktuTerakhir + INTERVAL`. Alasannya: `loop()` tidak
  selalu berjalan tepat di angka milidetik tertentu, jadi kemungkinan
  besar nilai persis itu akan "terlewat". Pengurangan (`-`) lebih aman
  juga karena tetap benar walau `millis()` suatu saat overflow
  (kembali ke 0 setelah ~49 hari).
- Common mistake pemula: lupa update `waktuTerakhir` setelah aksi
  dilakukan — akibatnya kondisi `if` selalu true terus-menerus.
- `delay()` boleh tetap dipakai untuk kasus sederhana yang memang
  tidak butuh multitasking. Tapi begitu kamu butuh dua hal berjalan
  "bersamaan" (misal LED kedip DAN baca tombol), `millis()` wajib.

## [TANTANGAN]

Buat LED (pin 13) berkedip setiap 500ms — nyala 500ms, mati 500ms,
berulang terus — TANPA memakai `delay()` sama sekali. Gunakan pola
`millis()` di atas.

```cpp
#include <Arduino.h>

const int PIN_LED = 13;
const unsigned long INTERVAL = 500;

unsigned long waktuTerakhir = 0;
bool statusLED = false;

void setup()
{
  // TODO: set pin LED sebagai OUTPUT
}

void loop()
{
  // TODO: cek apakah sudah waktunya toggle LED
  // TODO: kalau sudah waktunya, update waktuTerakhir dan balik statusLED
  // TODO: tulis status LED ke pin (nyala/mati sesuai statusLED)
}
```

## [JALANKAN]

1. Upload kode.
2. LED harus berkedip tiap 500ms sama seperti pola blink biasa, TAPI
   kali ini tanpa `delay()`.
3. Untuk verifikasi non-blocking-nya benar-benar bekerja, coba
   tambahkan `Serial.println("masih jalan")` di dalam `loop()` (di
   luar blok `if`) — kamu harus melihat baris ini tercetak SANGAT
   SERING (ribuan kali per detik), bukan cuma tiap 500ms. Ini
   membuktikan `loop()` tidak pernah "berhenti" menunggu.

## [CEK PAHAM]

1. Kenapa variabel `waktuTerakhir` harus bertipe `unsigned long`, dan
   apa yang mungkin terjadi kalau kamu pakai `int` biasa?
2. Coba jelaskan dengan kata-katamu sendiri: kenapa
   `millis() - waktuTerakhir >= INTERVAL` lebih aman dibanding
   membandingkan persamaan (`==`)?
3. Kalau kamu ingin LED berkedip DAN baca tombol secara bersamaan
   (tombol tekan = ganti kecepatan kedip), kira-kira apakah kamu
   butuh lebih dari satu variabel `waktuTerakhir`, atau cukup satu
   saja? Kenapa?
