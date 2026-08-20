# Hint — Topik 04 (Analog PWM)

## Hint 1 (general)
Kamu butuh dua `for` loop di dalam `loop()`: satu untuk naik (0→255),
satu untuk turun (255→0). Variabel loop-nya langsung bisa dipakai
sebagai value ke `analogWrite()`.

## Hint 2 (lebih spesifik)
```cpp
for (int i = 0; i <= 255; i++) {
  // analogWrite di sini, pakai i sebagai value
  // delay kecil, misal 5-10ms
}
```
Loop turun mirip tapi arah sebaliknya (`i--` mulai dari 255 ke 0).

## Hint 3 (hampir jawaban)
```cpp
void loop() {
  for (int i = 0; i <= 255; i++) {
    analogWrite(PIN_LED, i);
    delay(10);
  }
  for (int i = 255; i >= 0; i--) {
    analogWrite(PIN_LED, i);
    delay(10);
  }
}
```
