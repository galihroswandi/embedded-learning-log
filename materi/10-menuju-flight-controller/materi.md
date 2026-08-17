# Topik 10 — Menuju Flight Controller (ESP32)

## [KONSEP]

Topik ini lebih naratif — tujuannya menyatukan semua yang sudah kamu
pelajari (topik 01-09) jadi satu gambaran besar: bagaimana potongan-
potongan kecil itu jadi flight controller drone yang sesungguhnya.

### Apa itu flight controller, secara fungsional

Flight controller adalah loop kontrol yang berjalan RATUSAN kali per
detik (bukan sekali-dua kali seperti contoh di topik sebelumnya),
dengan alur kira-kira:

```
[baca sensor] → [hitung orientasi] → [bandingkan dengan target]
     → [hitung koreksi (PID)] → [kirim sinyal ke motor] → ulang
```

Mari petakan tiap bagian alur itu ke topik yang sudah kamu kerjakan:

| Bagian alur | Topik terkait | Yang sudah kamu kuasai |
|---|---|---|
| Baca sensor (accel/gyro) | 06, 07 | Komunikasi I2C, baca register MPU6050 |
| Hitung orientasi (sudut roll/pitch) | 08 | Complementary filter |
| Loop kontrol non-blocking (jalan terus tanpa nge-freeze) | 03 | `millis()`, pola non-blocking timer |
| Kirim sinyal ke motor (via ESC) | 04, 05 | PWM (`analogWrite`), transistor sebagai switch (motor sungguhan pakai MOSFET/ESC, prinsip switching-nya sama) |
| Baca input kontrol (misal dari receiver RC atau tombol kalibrasi) | 02 | `digitalRead`, `pinMode` INPUT |
| Debugging & monitoring saat development | 09 | `Serial` |

### Bagian yang BELUM kamu pelajari (di luar roadmap ini, untuk riset
lanjutan kamu sendiri nanti)

- **PID controller** — algoritma untuk menghitung seberapa besar
  koreksi motor dibutuhkan berdasarkan selisih (error) antara sudut
  target dan sudut aktual. Ini "otak" flight controller yang belum
  dibahas di topik manapun di roadmap ini.
- **ESC (Electronic Speed Controller)** — motor brushless drone tidak
  dikontrol langsung dengan `analogWrite()` biasa, tapi lewat ESC yang
  menerima sinyal mirip PWM servo (pulsa 1000-2000 microsecond).
- **IMU calibration** — sensor MPU6050 punya offset/bias yang perlu
  dikalibrasi saat startup (nilai "0" sensor saat diam belum tentu
  benar-benar 0 mentah).
- **Multi-sensor fusion** yang lebih canggih dari complementary filter
  (misal Kalman filter) — dipakai flight controller production-grade,
  tapi complementary filter topik 08 sudah cukup untuk belajar konsep
  dasarnya.

## [ATURAN]

Tidak ada aturan syntax baru di topik ini — ini murni pemetaan
konsep. Yang perlu kamu perhatikan: JANGAN loncat ke coding flight
controller sungguhan sebelum kamu benar-benar paham SETIAP baris di
topik 01-09 kamu sendiri. Flight controller menggabungkan semuanya
SEKALIGUS dan berjalan cepat — kalau salah satu konsep dasar masih
goyah, debugging-nya akan jauh lebih susah dibanding sekarang.

## [TANTANGAN]

Bukan tantangan koding. Sebagai penutup, coba jawab secara tertulis
(boleh di catatan kamu sendiri, tidak perlu dikirim ke saya kalau
tidak mau) skenario berikut untuk melatih kemampuan menggabungkan
konsep:

> Drone kamu miring ke kanan (roll positif) melebihi batas aman.
> Rancang, secara KONSEPTUAL (bukan kode), alur program dari sensor
> sampai motor yang akan mengoreksi kemiringan itu. Sebutkan topik
> mana yang berperan di tiap langkah alur yang kamu rancang.

## [JALANKAN]

Tidak ada upload kode untuk topik ini.

## [CEK PAHAM]

1. Dari tabel pemetaan di [KONSEP], bagian mana yang menurutmu masih
   paling rapuh pemahamannya — yang paling perlu kamu ulang/latih lagi
   sebelum lanjut ke proyek flight controller sungguhan?
2. Kenapa flight controller butuh loop yang SANGAT cepat dan
   non-blocking (topik 03), dibanding misalnya cukup baca sensor tiap
   1 detik sekali?
3. PID controller belum dibahas di roadmap ini. Berdasarkan
   pemahamanmu soal complementary filter (topik 08) yang
   "menggabungkan dua sumber data dengan bobot tertentu", ada dugaan
   awal apa yang menurutmu mungkin dilakukan PID controller (secara
   konsep kasar, boleh salah — ini buat mancing rasa penasaran kamu
   riset sendiri)?
