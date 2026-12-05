#pragma once

#include <Arduino.h>

// Discrete PID controller for educational motor-control projects.
// Call compute() regularly; the controller enforces its sample interval.
class PIDController {
public:
  PIDController(float kp, float ki, float kd,
                float outputMin, float outputMax,
                unsigned long sampleTimeMs = 20)
    : kp_(kp), ki_(ki), kd_(kd),
      outputMin_(outputMin), outputMax_(outputMax),
      sampleTimeMs_(sampleTimeMs) {}

  void setTunings(float kp, float ki, float kd) {
    kp_ = kp; ki_ = ki; kd_ = kd;
  }

  void setOutputLimits(float minimum, float maximum) {
    if (minimum >= maximum) return;
    outputMin_ = minimum;
    outputMax_ = maximum;
    integral_ = constrain(integral_, outputMin_, outputMax_);
  }

  void setSampleTime(unsigned long sampleTimeMs) {
    if (sampleTimeMs > 0) sampleTimeMs_ = sampleTimeMs;
  }

  void reset(float measuredValue = 0.0f) {
    integral_ = 0.0f;
    previousMeasurement_ = measuredValue;
    lastComputeMs_ = millis();
    lastOutput_ = 0.0f;
    initialized_ = true;
  }

  float compute(float setpoint, float measurement) {
    const unsigned long now = millis();
    if (!initialized_) {
      reset(measurement);
      return 0.0f;
    }

    const unsigned long elapsed = now - lastComputeMs_;
    if (elapsed < sampleTimeMs_) return lastOutput_;

    const float dt = elapsed / 1000.0f;
    const float error = setpoint - measurement;
    const float p = kp_ * error;
    const float d = -kd_ * (measurement - previousMeasurement_) / dt;

    const float candidateIntegral = integral_ + ki_ * error * dt;
    const float candidateOutput = p + candidateIntegral + d;

    // Conditional integration helps limit integral windup.
    if ((candidateOutput >= outputMin_ && candidateOutput <= outputMax_) ||
        (candidateOutput > outputMax_ && error < 0.0f) ||
        (candidateOutput < outputMin_ && error > 0.0f)) {
      integral_ = candidateIntegral;
    }

    lastOutput_ = constrain(p + integral_ + d, outputMin_, outputMax_);
    previousMeasurement_ = measurement;
    lastComputeMs_ = now;
    return lastOutput_;
  }

private:
  float kp_, ki_, kd_;
  float outputMin_, outputMax_;
  float integral_ = 0.0f;
  float previousMeasurement_ = 0.0f;
  float lastOutput_ = 0.0f;
  unsigned long sampleTimeMs_;
  unsigned long lastComputeMs_ = 0;
  bool initialized_ = false;
};
