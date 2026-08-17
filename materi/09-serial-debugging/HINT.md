# Hint — Topik 09 (Serial Debugging)

## Hint 1 (general)
Pola dasarnya persis seperti contoh "echo" di [KONSEP] — cuma
tambahkan percabangan `if/else if` berdasarkan nilai karakter yang
dibaca.

## Hint 2 (lebih spesifik)
Karakter dibandingkan pakai single quote: `if (karakter == '1')`,
bukan `"1"` (itu string, beda tipe dengan char).

## Hint 3 (hampir jawaban)
```cpp
void loop() {
  if (Serial.available() > 0) {
    char karakter = Serial.read();
    if (karakter == '1') {
      digitalWrite(PIN_LED, HIGH);
      Serial.println("LED nyala");
    } else if (karakter == '0') {
      digitalWrite(PIN_LED, LOW);
      Serial.println("LED mati");
    }
  }
}
```
