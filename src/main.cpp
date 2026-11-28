#include <Arduino.h>

// Pin definitions for NodeMCU (ESP8266)
// Using D1, D2, D5, D6 avoids boot-strapping pins (D3, D4, D8) and GPIO16 (D0).
const uint8_t RED_LED_PIN    = D1; // GPIO5
const uint8_t YELLOW_LED_PIN = D2; // GPIO4
const uint8_t GREEN_LED_PIN  = D5; // GPIO14
const uint8_t BUTTON_PIN     = D6; // GPIO12 (wired between D6 and GND)

enum TrafficState {
  STATE_RED,
  STATE_GREEN,
  STATE_YELLOW
};

TrafficState currentState = STATE_RED;

// Button debounce variables
const unsigned long DEBOUNCE_DELAY_MS = 50;
int lastReading = HIGH;
int stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;

void updateTrafficLights(TrafficState state) {
  digitalWrite(RED_LED_PIN,    state == STATE_RED    ? HIGH : LOW);
  digitalWrite(YELLOW_LED_PIN, state == STATE_YELLOW ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN,  state == STATE_GREEN  ? HIGH : LOW);

  switch (state) {
    case STATE_RED:
      Serial.println("Traffic Light: RED");
      break;
    case STATE_GREEN:
      Serial.println("Traffic Light: GREEN");
      break;
    case STATE_YELLOW:
      Serial.println("Traffic Light: YELLOW");
      break;
  }
}

void advanceState() {
  switch (currentState) {
    case STATE_RED:
      currentState = STATE_GREEN;
      break;
    case STATE_GREEN:
      currentState = STATE_YELLOW;
      break;
    case STATE_YELLOW:
      currentState = STATE_RED;
      break;
  }
  updateTrafficLights(currentState);
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\nESP8266 Traffic Signal Ready");

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Internal pull-up: unpressed = HIGH, pressed = LOW

  updateTrafficLights(currentState);
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      // Trigger only on button press (HIGH -> LOW)
      if (stableButtonState == LOW) {
        advanceState();
      }
    }
  }

  lastReading = reading;
}
