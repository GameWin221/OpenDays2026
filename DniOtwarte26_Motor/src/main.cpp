#include <Arduino.h>

constexpr uint8_t IN1_PIN = 0;
constexpr uint8_t IN2_PIN = 1;

constexpr float OSC_HZ = 0.5f;          // one full speed wave every 5 seconds
constexpr uint16_t PWM_MAX = 255;

void setup() {
	pinMode(IN1_PIN, OUTPUT);
	pinMode(IN2_PIN, OUTPUT);	
}

void loop() {
	const float t = millis() / 1000.0f;

	const float duty11 = sinf(2.0f * PI * OSC_HZ * t);
  const float duty01 = abs(duty11);
	const uint16_t pwm = static_cast<uint16_t>(duty01 * PWM_MAX);

  if (duty11 >= 0.0f) {
    analogWrite(IN1_PIN, pwm);
    analogWrite(IN2_PIN, 0);
  } else {
    analogWrite(IN1_PIN, 0);
    analogWrite(IN2_PIN, pwm);
  }

	delay(10);
}