#include <Arduino.h>

const int IR_PIN     = 0;   // TSOP48 data pin (active LOW)
const int BUZZER_PIN = 14;  // Buzzer pin
const int LED_PIN = 15;  // LED pin

void setup() {
  pinMode(IR_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // TSOP48 output is active LOW: pulls LOW when an IR signal is received
  if (digitalRead(IR_PIN) == LOW) {
    digitalWrite(LED_PIN, HIGH); // turn on LED
    tone(BUZZER_PIN, 600, 80);
    delay(80);
    tone(BUZZER_PIN, 1000, 80);
    delay(80);
    digitalWrite(LED_PIN, LOW);  // turn off LED

    noTone(BUZZER_PIN);
    delay(80);  

    digitalWrite(LED_PIN, HIGH); // turn on LED
    tone(BUZZER_PIN, 600, 80);
    delay(80);
    tone(BUZZER_PIN, 1000, 80);
    delay(80); 
    digitalWrite(LED_PIN, LOW);  // turn off LED     
    delay(100);            
  } else {
    noTone(BUZZER_PIN);       // silence when no signal
    digitalWrite(LED_PIN, LOW);  // turn off LED
  }
}