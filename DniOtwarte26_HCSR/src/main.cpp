#include <Arduino.h>
#include <Ultrasonic.h>

Ultrasonic ultrasonic1(15, 14);	// An ultrasonic sensor HC-04
#define LED_PIN 3
#define BUZZER_PIN 2

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  unsigned int distance = ultrasonic1.read(); // Reads the distance in centimeters

  Serial.print("Sensor 01: ");
  Serial.print(distance); 
  Serial.println("cm");

  unsigned int delayms = distance * 8;

  digitalWrite(LED_PIN, HIGH); // Turn on the LED
  tone(BUZZER_PIN, 800); // Play a tone on the buzzer
  delay(100);
  noTone(BUZZER_PIN); // Stop the tone
  digitalWrite(LED_PIN, LOW); // Turn off the LED

  delay(5 + delayms);
  
}