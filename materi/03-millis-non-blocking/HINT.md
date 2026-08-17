# Hint — Topik 03 (millis Non-Blocking)

Jangan buka sebelum coba sendiri dulu. Minta level tertentu kalau stuk.

## Hint 1 (general)
Struktur besarnya: satu `if` di dalam `loop()` yang mengecek selisih
waktu. Semua yang terjadi (ganti status, tulis ke pin) ada DI DALAM
`if` itu, bukan di luar.

## Hint 2 (lebih spesifik)
`statusLED` itu `bool` — pakai untuk melacak apakah LED sedang nyala
atau mati. Untuk "membalik" nilai boolean, kamu bisa pakai operator
negasi (`!`) yang sudah kamu kenal dari C++/Qt.

## Hint 3 (hampir jawaban)
```cpp
void loop() {
  if (millis() - waktuTerakhir >= INTERVAL) {
    waktuTerakhir = millis();
    statusLED = !statusLED;
    digitalWrite(PIN_LED, statusLED ? HIGH : LOW);
  }
}
```
