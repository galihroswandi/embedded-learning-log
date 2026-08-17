# Hint — Topik 02 (Digital I/O)

Jangan buka sebelum coba sendiri dulu. Minta level tertentu kalau stuck.

## Hint 1 (general)
Ingat: `digitalRead()` mengembalikan nilai `int` (HIGH atau LOW). Kamu
bisa simpan hasilnya ke variabel dulu sebelum dipakai untuk memutuskan
apa yang dilakukan ke LED.

## Hint 2 (lebih spesifik)
Karena pakai `INPUT_PULLUP`, kondisi "tombol ditekan" itu nilainya
`LOW`, bukan `HIGH`. Perhatikan kondisi if kamu — jangan sampai
logikanya kebalik.

## Hint 3 (hampir jawaban)
```cpp
int statusTombol = digitalRead(PIN_BUTTON);
if (statusTombol == LOW) {
  digitalWrite(PIN_LED, HIGH);
} else {
  digitalWrite(PIN_LED, LOW);
}
```
