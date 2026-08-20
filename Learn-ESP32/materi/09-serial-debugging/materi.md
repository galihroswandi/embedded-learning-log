# Topik 09 — Serial Debugging (ESP32)

## [KONSEP]

Kamu sudah pakai `Serial.begin()`, `Serial.print()`, dan
`Serial.println()` secara implisit di topik-topik sebelumnya (untuk
lihat hasil sensor). Sekarang kita bahas formal cara kerjanya, plus
kemampuan BACA input dari Serial Monitor (bukan cuma cetak keluar).

Analogi ke JS/TS: Serial itu seperti `console.log()` DAN `stdin`
digabung jadi satu channel komunikasi dua arah antara ESP32 dan
komputer kamu, lewat kabel USB. `Serial.print/println` = `console.log`,
`Serial.read()` = baca input yang kamu ketik di Serial Monitor.

### Fungsi baru: `Serial.begin()`, `Serial.print()`, `Serial.println()`

```cpp
void Serial.begin(unsigned long baudrate);
```
Inisialisasi komunikasi serial dengan kecepatan tertentu (baud rate).
HARUS dipanggil sekali di `setup()` sebelum fungsi Serial lain
dipakai. ESP32 umumnya pakai `115200`.

```cpp
void Serial.print(nilai);
void Serial.println(nilai);
```
Cetak `nilai` (bisa string, int, float, dll — banyak tipe di-overload)
ke Serial Monitor. `println` menambahkan newline di akhir, `print`
tidak.

Contoh pemakaian singkat:
```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  Serial.print("Nilai: ");
  Serial.println(42);
}

void loop() {}
```

### Fungsi baru: `Serial.available()` dan `Serial.read()`

```cpp
int Serial.available();
```
Return jumlah byte yang sudah diterima dari komputer (lewat Serial
Monitor) dan siap dibaca. 0 kalau tidak ada input baru.

```cpp
int Serial.read();
```
Baca satu byte dari buffer input serial. Return `-1` kalau tidak ada
data tersedia — makanya HARUS dicek `Serial.available()` dulu.

Contoh pemakaian singkat — echo apa yang diketik user:
```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
}

void loop() {
  if (Serial.available() > 0) {
    char karakter = Serial.read();
    Serial.print("Kamu ketik: ");
    Serial.println(karakter);
  }
}
```

## [ATURAN]

- Baud rate di `Serial.begin()` HARUS SAMA dengan baud rate yang
  dipilih di Serial Monitor kamu (misal PlatformIO/Arduino IDE) —
  kalau beda, hasilnya karakter aneh/tidak terbaca (garbled text).
- `Serial.read()` membaca SATU BYTE saja per panggilan — kalau user
  mengetik banyak karakter, kamu perlu loop atau panggil berulang
  untuk membaca semuanya.
- Jangan panggil `Serial.println()` terlalu sering di dalam `loop()`
  tanpa `delay()`/kontrol — bisa membanjiri (flood) Serial Monitor
  dan bikin lag, terutama kalau `loop()` berjalan ribuan kali per
  detik (ingat topik 03).
- Common mistake pemula: lupa `Serial.begin()` di `setup()`, sehingga
  `Serial.print()` tidak menghasilkan apapun di Serial Monitor.

## [TANTANGAN]

Buat program interaktif sederhana: ESP32 menunggu user mengetik
sebuah karakter di Serial Monitor. Kalau user ketik karakter `'1'`,
cetak "LED nyala" (dan nyalakan LED built-in kalau ada). Kalau ketik
`'0'`, cetak "LED mati" (matikan LED). Karakter lain diabaikan.

```cpp
#include <Arduino.h>

const int PIN_LED = 2; // LED built-in ESP32 umumnya di GPIO 2

void setup()
{
  // TODO: mulai Serial (115200)
  // TODO: set pin LED sebagai OUTPUT
}

void loop()
{
  // TODO: cek apakah ada input serial tersedia
  // TODO: kalau ada, baca satu karakter
  // TODO: kalau karakter == '1', nyalakan LED dan cetak pesan
  // TODO: kalau karakter == '0', matikan LED dan cetak pesan
}
```

## [JALANKAN]

1. Upload kode, buka Serial Monitor (baud 115200), pastikan mode
   input di Serial Monitor bisa kirim karakter (bukan cuma baris).
2. Ketik `1` lalu kirim → LED built-in harus nyala, muncul pesan
   "LED nyala".
3. Ketik `0` lalu kirim → LED harus mati, muncul pesan "LED mati".

## [CEK PAHAM]

1. Kenapa `Serial.read()` perlu dicek dengan `Serial.available()`
   dulu sebelum dipanggil — apa yang terjadi kalau kamu panggil
   `Serial.read()` padahal tidak ada data masuk?
2. Apa bedanya `Serial.print()` dan `Serial.println()`, dan kenapa
   perbedaan itu penting kalau kamu mencetak beberapa nilai berurutan
   dalam satu `loop()`?
3. Kalau user mengetik `"10"` (dua karakter: '1' lalu '0') dengan
   cepat, menurutmu apakah program di [TANTANGAN] akan memprosesnya
   sebagai DUA input terpisah atau satu gabungan? Kenapa?
