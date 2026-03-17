#include <Arduino.h>
#include <Ultrasonic.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Ultrasonic ultrasonic1(0,1);	// An ultrasonic sensor HC-04
#define LED_PIN 3
#define BUZZER_PIN 2
#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.setSDA(I2C_SDA_PIN);
  Wire.setSCL(I2C_SCL_PIN);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("SSD1306 init failed");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("SSD1306 ready");
  display.display();
  delay(1000);
}

int previousDistance = 0;

void loop() {
  int distance = ultrasonic1.read(); // Reads the distance in centimeters
  int delta = distance - previousDistance;
  float speed = -((float)delta / 0.050); // Speed in cm/s (distance change over time)
  previousDistance = distance;

  Serial.print("Speed: ");
  Serial.print(speed, 2);
  Serial.println(" cm/s");

  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("d: ");
  display.print(distance);
  display.println(" cm");
  display.println("v: ");
  display.print(speed, 1);
  display.println(" cm/s");
  display.display();

  delay(50);
}