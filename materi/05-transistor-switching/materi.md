# Topik 05 — Transistor sebagai Switch (Arduino Uno)

## [KONSEP]

Sejauh ini kamu selalu mengontrol LED langsung dari pin Arduino. Tapi
pin Arduino cuma sanggup keluarkan arus sangat kecil (maksimal ~20mA
per pin, ~40mA batas mutlak). Motor, kipas, relay, atau LED strip
butuh arus jauh lebih besar dan kadang tegangan berbeda (misal motor
12V, sementara Arduino cuma 5V).

Solusinya: transistor NPN dipakai sebagai **saklar elektronik** yang
dikontrol oleh sinyal kecil dari Arduino, tapi bisa menyalakan/
mematikan beban dengan arus/tegangan jauh lebih besar dari sumber
daya terpisah. Analogi ke dunia software: mirip seperti sebuah
"webhook trigger" kecil (sinyal dari Arduino) yang memicu sistem lain
yang jauh lebih besar (motor + power supply sendiri) — Arduino tidak
perlu "menanggung beban" itu langsung.

Topik ini TIDAK memperkenalkan fungsi Arduino baru — kamu tetap pakai
`pinMode()` dan `digitalWrite()` (atau `analogWrite()` dari topik 04
kalau mau kontrol kecepatan) yang sudah kamu kuasai. Fokus topik ini
murni di pemahaman RANGKAIAN, bukan syntax baru.

### Konsep rangkaian dasar (bukan kode, tapi wajib dipahami)

Transistor NPN (misal tipe 2N2222 atau BC547) punya 3 kaki:
**Base (B)**, **Collector (C)**, **Emitter (E)**.

- Base dihubungkan ke pin Arduino LEWAT resistor (biasanya 1kΩ) —
  resistor ini WAJIB untuk membatasi arus ke base, kalau tidak
  transistor/pin Arduino bisa rusak.
- Collector dihubungkan ke sisi negatif beban (misal motor), sisi
  positif beban dihubungkan ke sumber daya terpisah (bukan dari
  Arduino).
- Emitter dihubungkan ke GND — DAN GND ini harus disatukan (common
  ground) dengan GND Arduino, supaya referensi tegangannya sama.

Ketika Arduino kirim `HIGH` ke base (lewat resistor), transistor
"terbuka" dan arus besar bisa mengalir dari Collector ke Emitter —
menyalakan beban. `LOW` = transistor "tertutup" = beban mati.

## [ATURAN]

- SELALU pasang resistor base (~1kΩ) — jangan hubungkan pin Arduino
  langsung ke base tanpa resistor.
- Beban dengan motor/koil (induktif) WAJIB dipasang flyback diode
  (dioda 1N4001/1N4148) sejajar dengan beban, untuk melindungi
  transistor dari lonjakan tegangan balik saat beban mati mendadak.
  Untuk topik ini (LED sebagai beban simulasi), diode belum wajib
  karena LED bukan beban induktif — tapi WAJIB kalau nanti kamu pakai
  motor sungguhan.
- GND Arduino dan GND sumber daya eksternal (untuk beban) HARUS
  disatukan (common ground). Ini common mistake pemula yang sering
  bikin rangkaian tidak berfungsi tanpa ada yang "rusak" — cuma
  referensi tegangannya tidak nyambung.
- Jangan menghubungkan Collector langsung ke pin Arduino — Collector
  hanya berhubungan dengan beban dan sumber daya eksternal.

## [TANTANGAN]

Rangkai transistor NPN sebagai switch untuk LED (sebagai simulasi
beban — nanti di dunia nyata bisa diganti motor). Base transistor ke
pin 8 Arduino (lewat resistor 1kΩ), Collector ke LED (LED lalu ke
sumber daya terpisah atau tetap ke 5V Arduino untuk simulasi),
Emitter ke GND bersama.

Logika program: sama seperti topik 01 — LED (lewat transistor) kedip
tiap 500ms. Bedanya kali ini Arduino tidak menyalakan LED langsung,
melainkan "memicu" transistor.

```cpp
#include <Arduino.h>

const int PIN_TRANSISTOR_BASE = 8;

void setup()
{
  // TODO: set pin base sebagai OUTPUT
}

void loop()
{
  // TODO: kedipkan (HIGH/delay/LOW/delay) seperti topik 01,
  //       tapi lewat PIN_TRANSISTOR_BASE
}
```

## [JALANKAN]

1. Rangkai sesuai skema di [KONSEP]: base—resistor 1kΩ—pin 8,
   collector—LED (+resistor LED biasa)—5V, emitter—GND.
2. Upload kode.
3. LED harus kedip tiap 500ms — perilakunya sama seperti topik 01,
   tapi sekarang lewat perantara transistor, bukan langsung dari pin.
4. Perhatikan: dari sisi KODE, tidak ada bedanya sama sekali dengan
   topik 01 — yang beda cuma RANGKAIAN fisiknya.

## [CEK PAHAM]

1. Kenapa resistor di base transistor itu WAJIB, dan apa yang bisa
   terjadi kalau kamu skip resistor itu?
2. Jelaskan dengan bahasamu sendiri: kenapa pin Arduino tidak bisa
   langsung menyalakan motor DC biasa tanpa perantara transistor
   (atau komponen sejenis seperti relay/MOSFET)?
3. Kode di topik ini identik dengan topik 01 (cuma pin base yang
   dikontrol, bukan LED langsung). Apa insight yang kamu dapat dari
   ini soal hubungan antara "logika program" dan "rangkaian fisik" —
   apakah keduanya benar-benar independen satu sama lain?
