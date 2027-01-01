import pandas as pd
import matplotlib.pyplot as plt

data = pd.read_csv("readings.csv")
seconds = data["time_ms"] / 1000

plt.plot(seconds, data["vibration"])
plt.axhline(1.0, color="gold", linestyle="--", label="Warning (1.0)")
plt.axhline(3.0, color="red", linestyle="--", label="Alarm (3.0)")
alarm = data["state"] == "ALARM"
plt.scatter(seconds[alarm], data["vibration"][alarm], 
                    color = "red", label = "ALARM state", zorder = 3)
plt.legend()
plt.xlabel("Time (s)")
plt.ylabel("Vibration (m/s^2)")
plt.title("Equipment Vibration")
plt.savefig("vibration_plot.png")
plt.show()