# Hint — Topik 05 (Transistor Switching)

## Hint 1 (general)
Ini secara kode HAMPIR IDENTIK dengan topik 01. Bedanya cuma nama
variabel pin dan konteks fisik di baliknya.

## Hint 2 (lebih spesifik)
Pola: HIGH ke base → delay → LOW ke base → delay → ulang.

## Hint 3 (hampir jawaban)
```cpp
void loop() {
  digitalWrite(PIN_TRANSISTOR_BASE, HIGH);
  delay(500);
  digitalWrite(PIN_TRANSISTOR_BASE, LOW);
  delay(500);
}
```
