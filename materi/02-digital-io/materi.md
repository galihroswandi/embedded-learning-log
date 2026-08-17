# Topik 02 — Digital I/O (Arduino Uno)

## [PERANGKAT]

Komponen yang dibutuhkan:

- 1x Arduino Uno + kabel USB
- 1x push button (tactile switch 4-kaki atau 2-kaki)
- 2x kabel jumper (male-to-male)
- Breadboard (opsional tapi memudahkan pemasangan push button)

Tidak perlu resistor eksternal — pakai `INPUT_PULLUP` (dijelaskan di
bawah) supaya resistor pull-up dari dalam chip Arduino yang dipakai.

| Pin | Fungsi | Kenapa pin ini |
|-----|--------|----------------|
| 13  | Output ke LED bawaan (built-in) | Pin 13 di Arduino Uno terhubung langsung ke LED yang sudah tertanam di board, sama seperti topik 01 — tidak perlu LED eksternal. |
| 7   | Input dari push button | Pin digital biasa, tidak perlu kapabilitas khusus (PWM/analog) karena cuma baca HIGH/LOW. Pin 7 dipilih sembarang selama bukan pin 0/1 (dipakai Serial) atau pin 13 (dipakai LED). |
| GND | Ground untuk push button | Salah satu kaki push button harus terhubung ke GND supaya saat ditekan, pin 7 "ditarik" ke LOW (lihat penjelasan `INPUT_PULLUP` di bawah). |

Wiring: satu kaki push button → pin 7, kaki lainnya (di sisi
berlawanan tombol) → salah satu pin GND di board.

## [KONSEP]

Di topik 01 kamu sudah pakai `pinMode()` dan `digitalWrite()` untuk
mengontrol pin sebagai OUTPUT (LED). Sekarang kita tambah kemampuan
baca pin sebagai INPUT — misalnya dari push button.

Analogi ke JS/TS: kalau `digitalWrite()` itu seperti "set" nilai ke
suatu state/variable yang mengontrol hardware, maka `digitalRead()`
itu seperti "get" nilai dari hardware — mirip membaca `event.target.value`
dari input di web, tapi di sini kamu polling (cek berulang) nilainya
tiap iterasi `loop()`, bukan event-driven seperti `addEventListener`.

### Fungsi baru: `digitalRead()`

```cpp
int digitalRead(uint8_t pin);
```

- Parameter: nomor pin yang mau dibaca.
- Return value: `HIGH` (1) atau `LOW` (0), tergantung tegangan yang
  terbaca di pin tersebut.

Contoh pemakaian singkat (berdiri sendiri, beda konteks dari
tantangan di bawah):

```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(9600);
  pinMode(7, INPUT);
}

void loop() {
  int nilai = digitalRead(7);
  Serial.println(nilai); // cetak 0 atau 1 ke Serial Monitor
  delay(200);
}
```

(`Serial.begin()` dan `Serial.println()` cuma dipakai di sini supaya
kamu bisa lihat hasilnya — nanti dibahas detail di topik 09. Untuk
sekarang anggap saja itu "cara nge-print nilai ke layar komputer".)

### Mode pin baru: `INPUT` vs `INPUT_PULLUP`

Selain `OUTPUT` (sudah kamu pakai di topik 01), `pinMode()` juga
menerima:

- `INPUT` — pin dibaca sebagai input biasa. Kalau tidak ada apapun
  yang terhubung/ditekan, nilai yang terbaca bisa "mengambang"
  (floating) — tidak pasti HIGH atau LOW, tergantung noise elektrik.
- `INPUT_PULLUP` — pin dibaca sebagai input, TAPI Arduino
  mengaktifkan resistor pull-up internal. Efeknya: kalau tombol
  TIDAK ditekan, pin terbaca `HIGH` (karena "ditarik" ke tegangan
  positif oleh resistor internal). Kalau tombol DITEKAN (dan
  terhubung ke GND), pin terbaca `LOW`.

Contoh pemakaian singkat:

```cpp
#include <Arduino.h>

void setup() {
  pinMode(2, INPUT_PULLUP);
}

void loop() {
  // dengan INPUT_PULLUP: HIGH = tombol belum ditekan, LOW = ditekan
}
```

### Analogi flow

Di web dev, kamu biasa pakai `addEventListener('click', handler)` —
kode kamu "diam" sampai browser MEMBERITAHU kamu ada klik (event-driven).

Arduino `loop()` TIDAK bekerja seperti itu. Tidak ada "listener" bawaan
untuk button. Sebagai gantinya, Arduino menjalankan `loop()` berulang-
ulang secepat mungkin (ribuan kali per detik), dan DI SETIAP iterasi
itu kamu sendiri yang harus "nanya": "eh, tombolnya lagi ditekan gak
sekarang?" lewat `digitalRead()`. Ini disebut **polling**.

Analogi: bukan seperti `onClick` yang dipanggil browser, tapi lebih
mirip kamu bikin `setInterval(() => { cek status tombol }, 0)` yang
jalan terus tanpa henti, dan kamu cek nilainya manual tiap kali.

Urutan kejadian tiap satu putaran `loop()`:

1. Arduino baca tegangan di pin 7 → dapat HIGH atau LOW
2. Program cek: nilai itu HIGH atau LOW?
3. Berdasarkan hasil cek, program set pin 13 ke HIGH atau LOW
4. Balik lagi ke langkah 1 (loop() dipanggil ulang dari awal)

Karena secepat itu berulang, dari sudut pandang kamu yang menekan
tombol dengan tangan, efeknya terasa "instan"/real-time — padahal di
baliknya Arduino terus-menerus nanya berulang kali per detik.

## [ATURAN]

- Pakai `INPUT_PULLUP` kalau kamu tidak mau pasang resistor eksternal
  sendiri untuk button — ini yang paling umum dipakai pemula karena
  lebih simpel wiring-nya (tombol cukup dihubungkan antara pin dan GND).
- Kalau pakai `INPUT_PULLUP`, ingat logikanya TERBALIK: `LOW` berarti
  ditekan, `HIGH` berarti tidak ditekan. Ini common mistake pemula —
  sering ketuker mengira HIGH = ditekan.
- Jangan lupa `pinMode()` untuk pin button juga harus dipanggil di
  `setup()`, sama seperti pin LED.
- `digitalRead()` hanya mengembalikan HIGH/LOW pada satu momen saat
  dipanggil — dia tidak "menunggu" perubahan. Kamu perlu memanggilnya
  berulang di `loop()` kalau mau terus memantau kondisi tombol.

## [TANTANGAN]

Buat rangkaian: 1 LED di pin 13 (built-in LED, seperti topik 01) dan
1 push button yang terhubung ke pin 7 dan GND. Pakai `INPUT_PULLUP`
untuk pin button (tidak perlu resistor eksternal).

Logika yang harus kamu bangun: selama tombol DITEKAN, LED menyala.
Selama tombol TIDAK ditekan, LED mati. (Ini bukan toggle — LED
mengikuti kondisi tombol secara langsung/real-time.)

```cpp
#include <Arduino.h>

const int PIN_LED = 13;
const int PIN_BUTTON = 7;

void setup()
{
  // TODO: set pin LED sebagai OUTPUT
  // TODO: set pin BUTTON sebagai INPUT_PULLUP
}

void loop()
{
  // TODO: baca kondisi tombol
  // TODO: tentukan LED harus HIGH atau LOW berdasarkan kondisi itu
}
```

## [JALANKAN]

1. Rangkai push button: satu kaki ke pin 7, kaki lainnya ke GND.
2. Upload kode.
3. Tekan tombol → LED (pin 13) harus menyala selama ditekan.
4. Lepas tombol → LED harus mati.

## [CEK PAHAM]

1. Kalau kamu pakai `INPUT_PULLUP`, kenapa pin terbaca `HIGH` saat
   tombol TIDAK ditekan? Coba jelaskan dengan bahasamu sendiri apa
   yang dilakukan resistor pull-up internal itu.
2. Apa yang akan terjadi (secara perilaku, bukan syntax) kalau kamu
   pakai `INPUT` biasa (bukan `INPUT_PULLUP`) tanpa resistor eksternal
   apapun, lalu baca nilainya? Kenapa itu bermasalah?
3. Di tantangan ini LED langsung mengikuti kondisi tombol (bukan
   toggle on/off tiap ditekan). Kalau nanti kamu MAU bikin versi
   toggle (sekali tekan = nyala, tekan lagi = mati), kira-kira
   informasi tambahan apa yang perlu kamu simpan di antara satu
   `loop()` dengan `loop()` berikutnya?
