# Diagnostic firmware

These sketches are reconstructed from the project's documented interfaces and earlier diagnostic settings. They are not recorded test results. Each environment compiles only its selected sketch.

| Environment | Function | Usage |
| --- | --- | --- |
| `esp32_test` | Serial heartbeat and GPIO2 toggle | Open serial monitor |
| `mpu6050_test` | Raw IMU readings and complementary-filter pitch | Hold stationary at startup |
| `stepper_motor_test` | Motor 1 forward/reverse stepping | Lift wheels, send `t` |
| `dual_motor_test` | Mirrored direction control for both motors | Lift wheels, send `t` |

Example: `pio run -e mpu6050_test -t upload`, then `pio device monitor -b 115200`.

Disconnect motor power before wiring. Verify supply polarity, common ground, driver current limit and motor coil pairs. Never plug/unplug motors with VMOT energized. The shared EN line enables both drivers even during a single-motor test. Use a physical power disconnect for emergency stop.
