#include <Arduino.h>
#include <DHT.h>

#define DHT_PIN 0
#define TONE_PIN 1
#define DHT_TYPE DHT11

#define HUMIDITY_THRESHOLD 64.0
#define TEMPERATURE_THRESHOLD 27.0

DHT dht(DHT_PIN, DHT_TYPE);
bool alarmActive = false;

void setup() {
  Serial.begin(115200);
  delay(100);
  
  pinMode(TONE_PIN, OUTPUT);
  digitalWrite(TONE_PIN, LOW);
  
  Serial.println("DHT11 Thermometer starting...");
  dht.begin();
}

void loop() {
  delay(1000); // DHT11 needs ~2s between readings
  
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11!");
    return;
  }
  
  Serial.printf("Temperature: %.1f°C, Humidity: %.1f%%\n", temperature, humidity);
  
  // Trigger alarm tone if humidity or temperature exceeds threshold
  if (humidity > HUMIDITY_THRESHOLD || temperature > TEMPERATURE_THRESHOLD) {
    if (!alarmActive) {
      Serial.println("ALERT!");
      alarmActive = true;
    }
    tone(TONE_PIN, 800, 800); 
  } else {
    if (alarmActive) {
      Serial.println("normal");
      alarmActive = false;
    }
    noTone(TONE_PIN);
  }
}