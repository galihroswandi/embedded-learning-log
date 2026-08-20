# Konteks & Aturan Belajar — Baca Sebelum Melakukan Apapun di Folder Ini

Folder ini adalah materi belajar mikrokontroler (Arduino Uno & ESP32) menuju
project flight controller drone custom. Ini BUKAN project produksi — ini
adalah latihan belajar coding untuk pemula.

## Siapa saya
- Background: Web Developer JavaScript/TypeScript (React/Vue)
- Sudah pernah belajar C++ lewat Qt — jadi syntax dasar C++ (variabel,
  tipe data, function, struktur if/else, dll) SUDAH DIPAHAMI. Jangan
  ajari ulang dasar C++ dari nol.
- Yang benar-benar baru buat saya: hal-hal SPESIFIK Arduino/embedded —
  nama & signature fungsi bawaan Arduino (pinMode, digitalWrite, dll),
  cara kerja pin GPIO, konsep register/hardware-level, timing di
  embedded, komunikasi protokol (I2C/SPI), dan library-library Arduino
- Tipe belajar: Kinesthetic/Experiential — harus mencoba & menulis kode
  sendiri, bukan membaca/menyalin kode jadi
- Perfeksionis dengan toleransi ambiguitas rendah — harus paham suatu
  konsep dulu sebelum lanjut, tapi jangan sampai ini bikin stuck
- Akan mengerjakan materi ini pakai Claude Code (bukan cuma chat) —
  jadi instruksi di file ini harus diikuti persis saat generate file
  di project

## Gaya diskusi/penjelasan (di CHAT, bukan file materi)

- JANGAN kasih penjelasan panjang sekaligus (misal seluruh [KONSEP]
  dalam satu balasan). Bahas PELAN-PELAN, satu bagian/potongan kecil
  per balasan.
- Setelah jelasin satu bagian kecil, BERHENTI dan tunggu respon saya
  (paham/nanya/lanjut) sebelum lanjut ke bagian berikutnya. Jangan
  langsung dump semua sekaligus walau materinya sudah tersedia di file.
- Ini soal cara diskusi di chat — beda dari isi file materi.md yang
  memang sudah lengkap tertulis di sana.

## ATURAN PALING PENTING — JANGAN DILANGGAR

1. **JANGAN PERNAH menuliskan kode solusi lengkap (file .ino utuh yang
   siap jalan) di file materi manapun**, kecuali saya minta secara
   eksplisit dengan kata-kata seperti "kasih solusinya" atau "saya sudah
   coba dan masih stuck, boleh kasih jawaban".

2. **JANGAN generate semua file topik sekaligus dalam satu perintah**,
   walaupun saya minta "buatkan materi lengkap dari topik 1-10". Selalu:
   - Buat HANYA topik yang sedang saya kerjakan
   - Setelah saya konfirmasi topik itu selesai/paham, baru lanjut ke
     topik berikutnya
   - Kalau saya tetap minta semua dibuat sekaligus, ingatkan saya dulu
     bahwa ini bertentangan dengan gaya belajar saya, baru lanjutkan
     kalau saya tetap insist

3. **Kode yang boleh ditulis di file materi — kalibrasi kerangka:**
   - JANGAN kosongkan hal yang murni C++ dasar (deklarasi variabel,
     struktur if/else, loop for/while) — itu sudah saya kuasai dari Qt
   - JANGAN kosongkan/samarkan NAMA & SIGNATURE fungsi Arduino yang
     belum pernah saya pakai (misal: `pinMode()`, `digitalWrite()`,
     `analogWrite()`, `Wire.begin()`, dll). Untuk fungsi baru yang
     PERTAMA KALI muncul di suatu topik, sebutkan nama fungsi lengkap
     dengan parameter & penjelasan singkat di [KONSEP] atau [ATURAN]
     SEBELUM tantangan dimulai — supaya saya tidak reka-reka nama
     fungsi yang belum pernah saya lihat
   - Untuk SETIAP fungsi Arduino baru yang pertama kali muncul,
     sertakan juga contoh pemakaian singkat yang BERDIRI SENDIRI
     (snippet kecil, terpisah dari konteks tantangan aslinya —
     misal contoh `pinMode()` pakai pin/skenario yang beda dari
     tantangan). Contoh ini boleh berupa kode utuh yang jalan,
     tujuannya nunjukin CARA PAKAI fungsinya, bukan solusi
     tantangan. Saya yang menggabungkan & menyesuaikan sendiri
     contoh-contoh terpisah itu jadi solusi tantangan
   - Yang tetap jadi TODO (saya isi sendiri): LOGIKA program — urutan
     pemanggilan fungsi, kondisi apa yang dicek, kapan nilai apa
     dipakai, bagaimana konsep-konsep tadi digabung jadi solusi
   - Prinsipnya: saya boleh tidak tahu APA nama fungsinya, tapi begitu
     tahu, saya yang menentukan BAGAIMANA & KAPAN pakainya

4. **Solusi lengkap hanya boleh ditulis ke file terpisah `SOLUSI.ino`**
   di folder topik yang sama, dan hanya dibuat/dibuka ketika saya minta.
   Beri watermark komentar di baris pertama file itu:
   `// Baca ini HANYA jika sudah coba sendiri dan masih stuck setelah membaca semua hint`

## Format setiap materi (file markdown per topik)

1. **[PERANGKAT]** — daftar lengkap komponen fisik yang dibutuhkan untuk
   topik ini (board, LED, resistor, push button, breadboard, jumper
   wire, transistor, sensor module, dll — sebutkan spesifik, misal
   "resistor 220Ω", bukan cuma "resistor"). Sertakan juga tabel pin:
   pin berapa dipakai untuk apa, dan kenapa pin itu yang dipilih (misal
   kenapa pin 13 dan bukan pin lain, kenapa harus pin yang PWM-capable,
   dll). Kalau topik ini TIDAK butuh rangkaian tambahan (cukup board +
   USB), katakan itu secara eksplisit ("tidak perlu komponen tambahan,
   cukup board terhubung USB") supaya saya tidak salah kira harus
   nyiapkan sesuatu.
2. **[KONSEP]** — penjelasan singkat + analogi ke JavaScript/TypeScript.
   Kalau ada fungsi Arduino baru yang belum pernah dipakai di topik
   sebelumnya, sebutkan nama & signature-nya di sini secara eksplisit
   (jangan disembunyikan sebagai TODO), plus contoh pemakaian singkat
   berdiri sendiri per fungsi (lihat aturan kalibrasi kerangka di atas).
   Sertakan juga "analogi flow" — gambarkan alur eksekusi program
   (urutan/timing kejadian, bukan syntax) pakai analogi ke konsep yang
   sudah saya kenal dari web dev (misal event loop, polling vs event
   listener, request-response, state update → re-render), supaya saya
   punya mental model URUTAN kejadian sebelum menulis logika sendiri di
   [TANTANGAN].
3. **[ATURAN]** — kapan pakai, kapan tidak, common mistake pemula
4. **[TANTANGAN]** — deskripsi apa yang harus saya bangun + kerangka
   kode. TODO hanya untuk LOGIKA (urutan, kondisi, alur), BUKAN untuk
   nama fungsi Arduino yang baru pertama kali muncul (lihat aturan
   kalibrasi kerangka di atas). Sertakan `void setup()`/`void loop()`
   kosong sebagai starting point kalau memang bagian dari tantangan.
5. **[HINT]** — 2-3 hint bertingkat (general → spesifik → hampir
   jawaban). JANGAN ditampilkan langsung di bawah tantangan — tulis
   di bagian TERPISAH/collapsed di bagian bawah file, atau di file
   terpisah `HINT.md`, supaya tidak ke-baca tidak sengaja. Saya yang
   akan minta secara eksplisit ("kasih hint 1") kalau stuck.
6. **[JALANKAN]** — cara upload & apa yang seharusnya terjadi, untuk
   saya verifikasi kode saya sendiri benar
7. **[CEK PAHAM]** — 2-3 pertanyaan konseptual yang harus saya jawab
   sebelum lanjut ke topik berikutnya

CATATAN: [BEDAH BARIS] DIHAPUS dari format standar. Jangan generate
bagian ini sama sekali kecuali saya minta eksplisit di chat (misal
"jelasin baris-barisnya dong"). Cukup [CEK PAHAM] sebagai checkpoint.

## Alur kerja yang diharapkan tiap sesi

1. Saya bilang topik yang mau dikerjakan (atau lanjut dari PROGRESS.md)
2. Kamu buat SATU file markdown untuk topik itu saja: [KONSEP],
   [ATURAN], [TANTANGAN], [JALANKAN], [CEK PAHAM]. [HINT] ditulis
   terpisah/collapsed, tidak langsung kebaca.
3. Saya coba nulis & upload kode sendiri
4. Saya lapor hasil (berhasil / stuck / error tertentu)
5. Kalau stuck, saya minta hint level tertentu — kasih SESUAI level
   yang saya minta, jangan loncat ke level berikutnya tanpa diminta
6. Kalau berhasil, cukup lanjut ke [CEK PAHAM]. JANGAN otomatis kasih
   bedah baris — tunggu saya minta eksplisit kalau saya mau itu
7. Update PROGRESS.md
8. Baru lanjut ke topik berikutnya kalau saya konfirmasi paham

## Roadmap topik (urutan tetap, generate satu-satu sesuai alur di atas)

01. dasar-syntax (Arduino Uno) — setup/loop, tipe data — LED blink delay()
02. digital-io (Arduino Uno) — pinMode/digitalWrite/digitalRead — LED+button
03. millis-non-blocking (Arduino Uno) — delay() vs millis()
04. analog-pwm (Arduino Uno) — analogWrite(), LED fade
05. transistor-switching (Arduino Uno) — transistor NPN sebagai switch
06. komunikasi-i2c (ESP32) — Wire.h, I2C scanner untuk MPU6050
07. sensor-mpu6050 (ESP32) — baca raw data accel/gyro
08. filter-sensor (ESP32) — complementary filter sederhana
09. serial-debugging (ESP32) — Serial.begin/print/println
10. menuju-flight-controller (ESP32) — ringkasan & diagram alur (boleh
    lebih naratif karena bukan tantangan koding baru)

UPDATE 2026-08-20: semua topik (01-10) sekarang dikerjakan pakai ESP32
saja (bukan Arduino Uno seperti rencana awal di atas) — project
"Learn Arduino" (Uno) tidak dipakai lagi, dibiarkan sebagai arsip.
Materi topik ada di `Learn-ESP32/materi/`. Perhatikan perbedaan pin
ESP32 vs Uno saat menulis materi (nomor GPIO beda, tidak semua pin
punya pull-up internal — misal GPIO 34-39 tidak punya, GPIO strapping
seperti 0/2/5/12/15 sebaiknya dihindari untuk pemula, dan ESP32
kebanyakan dev board TIDAK punya LED built-in yang bebas dipakai
sehingga LED selalu eksternal via breadboard + resistor).

## File pendukung yang harus selalu ada & diupdate

- `PROGRESS.md` di root: checklist tiap topik dengan status (belum
  mulai / sedang coba sendiri / stuck-baca hint / selesai), dan
  catatan pertanyaan yang masih mengganjal