# OpenMechaControl

Open-source, low-cost tools for learning and prototyping DC motor control with Arduino and ESP32.

The project is being developed as a practical collection of reusable examples for PWM motor drivers, speed feedback, and digital PID control. It is intended for educational prototypes; hardware compatibility and safety must be checked for each setup.

## Project status

**Early development.** The PID utility and example below are an initial foundation. They have not yet been validated across different boards or motor drivers.

## Planned features

- Reusable discrete PID controller
- PWM examples for common H-bridge motor drivers
- Encoder-based speed measurement
- Serial monitoring and data logging
- MATLAB/Simulink workflow examples

## Repository layout

- `src/PIDController.h`: lightweight PID controller
- `examples/BasicPID/BasicPID.ino`: illustrative Arduino integration template
- `docs/`: wiring and setup notes

## Getting started

1. Clone or download this repository.
2. Include `PIDController.h` in your Arduino sketch.
3. Configure the PID gains, sample time, and output limits for your own plant.
4. Connect a suitable motor driver and feedback sensor.
5. Tune conservatively and verify the motor driver's voltage/current ratings before powering the motor.

See [docs/hardware-notes.md](docs/hardware-notes.md) before connecting hardware.

## Important safety notes

- Do not power a motor directly from an Arduino or ESP32 GPIO pin.
- Use a motor driver rated for the motor's supply voltage and stall current.
- Use a suitable external motor supply; connect grounds as required by the driver.
- Start with a low PWM limit and keep an accessible power disconnect.
- This project is educational software, not a certified safety controller.

## Contributing

Issues, corrections, test results, and pull requests are welcome. Please include the board, driver, motor, supply, and feedback sensor used when reporting results.

## License

MIT. See [LICENSE](LICENSE).
