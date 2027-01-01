# Equipment Health Monitor 

An ESP32 device, simulated in Wokwi, that will sense vibration and temperature and raise an alarm when a machine looks unhealthy.

## Progress

- [x] Blink an LED and print to the serial monitor
- [x] Read the MPU6050 sensor
- [x] Add NORMAL, WARNING and ALARM states
- [x] Show the state on an OLED screen

## Alarm states

Readings are taken every 0.5 s.

| State | Condition | LED |
|---|---|---|
| NORMAL | vibration of 1.0 m/s² or less | off |
| WARNING | vibration above 1.0 m/s² | off |
| ALARM | 3 readings in a row above 3.0 m/s² | on |

Requiring 3 readings in a row stops a short bump from setting off the alarm.