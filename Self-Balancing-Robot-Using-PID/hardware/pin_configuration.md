# Pin configuration

| Module | Signal | ESP32 / net |
| --- | --- | --- |
| MPU6050 | SDA / SCL | GPIO21 / GPIO22 |
| MPU6050 | INT | GPIO19 |
| A4988 #1 | STEP / DIR | GPIO26 / GPIO27 |
| A4988 #2 | STEP / DIR | GPIO33 / GPIO32 |
| Both A4988 | EN | GPIO25 (active low) |
| Logic supply | VCC / VDD | 3.3 V |
| All modules | GND | Common GND |

Both drivers: MS1/MS2/MS3 low (full step), RESET/SLEEP high, EN shared with 10 kΩ pull-up to 3.3 V. Each VMOT rail has a 100 µF / 50 V capacitor to GND. LM2596 provides regulated 5 V to ESP32 VIN; all grounds common. Confirm the actual supply and current limit before power-up. Motors are mirrored; firmware inverts DIR2.
