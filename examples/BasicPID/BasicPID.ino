#include <Arduino.h>
#include "../../src/PIDController.h"

// TEMPLATE ONLY. Adapt the pins, sensor conversion, direction control,
// and output scaling to your exact board and motor driver before use.

const uint8_t PWM_PIN = 5;
const uint8_t FEEDBACK_PIN = A0;

const float SETPOINT = 300.0f;  // Example target in calibrated sensor units
const float MAX_PWM = 80.0f;    // Conservative example limit (0..255)

PIDController pid(0.8f, 0.2f, 0.01f, 0.0f, MAX_PWM, 50);

unsigned long lastPrintMs = 0;

void setup() {
  pinMode(PWM_PIN, OUTPUT);
  Serial.begin(115200);
  pid.reset();
}

void loop() {
  // Replace this placeholder with a calibrated speed measurement.
  // An ADC count or voltage reading is not automatically an RPM value.
  const float measuredValue = analogRead(FEEDBACK_PIN);

  const float output = pid.compute(SETPOINT, measuredValue);
  const uint8_t pwm = (uint8_t)constrain(output, 0.0f, 255.0f);
  analogWrite(PWM_PIN, pwm);

  if (millis() - lastPrintMs >= 200) {
    lastPrintMs = millis();
    Serial.print("setpoint=");
    Serial.print(SETPOINT);
    Serial.print(", measurement=");
    Serial.print(measuredValue);
    Serial.print(", pwm=");
    Serial.println(pwm);
  }
}
