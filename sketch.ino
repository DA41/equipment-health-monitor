#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

const int LED_PIN = 26;
const float GRAVITY = 9.81;
Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115299);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Health monitor starting... ");

  if (!mpu.begin()) {
    Serial.println("Sensor not found. Check the wiring. ");
    while (true) {
      delay(10);
    }
  }
  Serial.println("Sensor ready");
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  float x = accel.acceleration.x;
  float y = accel.acceleration.y;
  float z = accel.acceleration.z;

  float total = sqrt(x * x + y * y + z * z);
  float vibration = fabs(total - GRAVITY);

  Serial.print("Vibration: ");
  Serial.print(vibration);
  Serial.print("  Temp: ");
  Serial.println(temp.temperature);

  delay(500);
}