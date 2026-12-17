# Self Balancing Robot Using PID Controller

ESP32-based two-wheeled robotic platform designed around a conventional proportional–integral–derivative (PID) controller, MPU6050 inertial sensing and A4988-driven NEMA17 stepper motors.

**ECE mini-project · CMR Institute of Technology · 2026–2027**

## Overview

A two-wheeled robot behaves like an inverted pendulum: its centre of mass lies above the wheel axis, making the upright position inherently unstable. The controller estimates pitch, compares it with an upright reference and generates corrective wheel commands. This project brings together embedded C++, sensor interfacing, digital feedback control and stepper motor actuation.

![Inverted pendulum principle](docs/inverted_pendulum.png)

## Objectives

- Interface the MPU6050 with the ESP32 and estimate the chassis pitch.
- Apply conventional PID control to the angular error.
- Generate STEP/DIR signals for two A4988 motor drivers.
- Document the circuit, control architecture and subsystem verification methodology.

## System architecture

![System block diagram](hardware/block_diagram.png)

The MPU6050 supplies acceleration and angular-rate measurements over I2C. The ESP32 combines them using a complementary filter, calculates PID correction and commands the two motors. Wheel motion changes the chassis inclination, closing the feedback loop.

## Hardware

| Component | Quantity | Function |
| --- | ---: | --- |
| ESP32 | 1 | Controller and GPIO interface |
| MPU6050 | 1 | Accelerometer and gyroscope |
| A4988 | 2 | Step/direction motor drivers |
| NEMA17 stepper motor | 2 | Wheel actuation |
| LM2596 regulator module | 1 | Regulated logic supply |
| 100 µF / 50 V capacitor | 2 | VMOT decoupling |
| 10 kΩ resistor | 1 | Enable pull-up |
| Battery pack, wheels and chassis | As required | Power and mechanical assembly |

See [component list](hardware/components_list.md) and [pin configuration](hardware/pin_configuration.md).

## Circuit diagram

![Circuit schematic](hardware/circuit_diagram.png)

| Signal | ESP32 GPIO |
| --- | --- |
| MPU6050 SDA / SCL / INT | 21 / 22 / 19 |
| A4988 #1 STEP / DIR | 26 / 27 |
| A4988 #2 STEP / DIR | 33 / 32 |
| Shared active-low EN | 25 |

Both A4988 logic supplies use 3.3 V, with RESET/SLEEP high and MS1–MS3 low (full-step mode per the final report). Motor supply voltage depends on the actual battery pack and component ratings. All grounds are common. The motors are mounted in opposite orientations, so the second DIR signal is inverted.

## Control algorithm

### Complementary filter

`theta[k] = alpha * (theta[k-1] + omega[k] * dt) + (1-alpha) * theta_acc[k]`

![Complementary filter](docs/complementary_filter.png)

The accelerometer provides a gravity-based inclination estimate, while the gyroscope provides short-term angular motion. The filter blends these measurements to limit drift and noise.

### PID controller

`e[k] = theta_ref - theta[k]`

`I[k] = I[k-1] + e[k] * dt`

`D[k] = (e[k] - e[k-1]) / dt`

`u[k] = Kp * e[k] + Ki * I[k] + Kd * D[k]`

![Closed-loop PID diagram](docs/pid_control_diagram.png)

The proportional term acts on current error, integral action addresses persistent error, and derivative action responds to error changes. The sign of the output selects the corrective direction after accounting for mounting; its magnitude determines the commanded step rate.

### Execution flow

![Algorithm flowchart](docs/algorithm_flowchart.png)

## Repository layout

```text
src/main.cpp             Reference balancing firmware
include/                 Pin configuration, IMU and motor helpers
hardware/                Circuit, block diagram and connections
testing/                 Independent diagnostic sketches
docs/                    Report, review slides, diagrams and references
images/                  Location for actual prototype photographs
platformio.ini           ESP32 build environments
```

## Build and upload

Requirements: VS Code with PlatformIO, or PlatformIO Core; ESP32 development board and USB data cable. The reference code uses the Arduino framework and built-in Wire library.

```bash
pio run -e esp32dev
pio run -e esp32dev -t upload
pio device monitor -b 115200
```

The firmware is a reference reconstruction based on the documented project design. Actual tuned gains were not available; `include/config.h` intentionally defaults to zero gains and disables arming. The example filter coefficient, timing and safety limits are configuration defaults, not experimental values. Verify sensor mounting, direction convention, current limit and supply before supervised tuning. Only after safe verification, configure gains and set `GAINS_CONFIGURED` to true. Hold the chassis upright during startup calibration; send `a` to arm, `x` to disarm. Keep wheels raised during initial tests and use a physical power disconnect. This is not safety-certified motor control firmware.

## Subsystem diagnostics

Run a selected environment, for example:

```bash
pio run -e dual_motor_test -t upload
pio device monitor -b 115200
```

See [diagnostic instructions](testing/README.md) for the four test programs.

## Documentation

- [Technical project report (PDF)](docs/Project_Report.pdf)
- [Final review presentation (PDF)](docs/Project_Presentation.pdf)
- [References](docs/references.md)

## Scope and evaluation

The repository documents the electrical architecture, PID formulation, reference firmware and verification methodology. The report describes evaluation criteria such as balance duration, tilt error, settling time and disturbance recovery; it does not supply measured closed-loop performance values. The included diagrams are design illustrations, not experimental measurements.

## Future scope

Refine gain tuning, improve wiring and power reliability, evaluate repeatable disturbance recovery, and investigate wheel-position feedback as a possible extension.

## Team

- A H Shakthiram
- Abhishek Holeyappa Gojanur
- Ramprasad

**Project guide:** Dr. Anju Das, Associate Professor, Department of ECE, CMRIT.

## References

See the [full bibliography](docs/references.md), covering PID control, wheeled inverted pendulum systems, sensor fusion and hardware documentation.
