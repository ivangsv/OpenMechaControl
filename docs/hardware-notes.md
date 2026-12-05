# Hardware notes

This project does not assume one universal wiring diagram. Arduino and ESP32 boards, H-bridges, motors, and sensors have different electrical requirements.

## Before wiring

- Identify the exact board, motor driver, motor rated voltage, and motor stall current.
- Check the driver's logic-supply and motor-supply requirements in its datasheet.
- Never connect a motor directly to a microcontroller GPIO.
- Confirm the driver's enable, direction, and PWM logic levels.
- Connect grounds as required by the driver documentation.
- Use suitable power protection and keep a physical disconnect accessible.

## Feedback and units

A potentiometer, voltage sensor, encoder, and tachometer measure different quantities. Calibrate the sensor and convert its reading into the physical variable used as the PID measurement (for example, RPM). Do not treat an analog voltage or ADC count as RPM without a documented calibration.

## First power-up

1. Disconnect the motor while checking logic signals.
2. Verify direction and PWM behavior at a low duty cycle.
3. Connect the motor with a conservative output limit.
4. Stop if the driver, motor, wiring, or supply overheats or behaves unexpectedly.
5. Tune PID gains gradually. Example gains are placeholders, not recommended values.
