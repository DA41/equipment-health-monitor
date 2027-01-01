# Equipment Health Monitor 

An ESP32 device, simulated in Wokwi, that will sense vibration and temperature and raise an alarm when a machine looks unhealthy.

## Progress

- [x] Blink an LED and print to the serial monitor
- [x] Read the MPU6050 sensor
- [x] Add NORMAL, WARNING and ALARM states
- [x] Show the state on an OLED screen
- [x] Log readings as CSV and plot them in Python

## Alarm states

Readings are taken every 0.5 s.

| State | Condition | LED |
|---|---|---|
| NORMAL | vibration of 1.0 m/s² or less | off |
| WARNING | vibration above 1.0 m/s² | off |
| ALARM | 3 readings in a row above 3.0 m/s² | on |

Requiring 3 readings in a row stops a short bump from setting off the alarm.

## Vibration plot

![Vibration readings with warning and alarm thresholds](vibration_plot.png)

The ALARM state starts after 3 high readings in a row, not at the first one.

To recreate the plot:

```
py -m pip install pandas matplotlib
py plot_readings.py
```