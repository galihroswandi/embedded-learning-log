#include <Arduino.h>

const int PIN_LED = 13;
const int PIN_BUTTON = 7;

void setup()
{
  pinMode(13, OUTPUT);
  pinMode(7, INPUT_PULLUP);
}

void loop()
{
  int nilai = digitalRead(7);
  if (nilai == 0)
  {
    digitalWrite(13, HIGH);
  }
  else
  {
    digitalWrite(13, LOW);
  }
}