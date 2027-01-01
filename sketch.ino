#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int LED_PIN = 26;
const float GRAVITY = 9.81;
const float VIBRATION_ALARM = 3.0; // in m/s^2
const float VIBRATION_WARNING =  1.0; //in m/s^2
const int READINGS_NEEDED = 3;
int highCount = 0;

Adafruit_MPU6050 mpu;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Health monitor starting... ");

  if (!mpu.begin()) {
    Serial.println("Sensor not found. Check the wiring. ");
    while (true) {
      delay(10);
    }
  }
  Serial.println("Sensor ready");

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Screen not found.");
    while (true) { 
      delay(10);
    }
  }
  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Health monitor");
  display.display();
  Serial.println("time_ms,vibration,temperature,state");
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  float x = accel.acceleration.x;
  float y = accel.acceleration.y;
  float z = accel.acceleration.z;

  float total = sqrt(x * x + y * y + z * z);
  float vibration = fabs(total - GRAVITY);

  if (vibration > VIBRATION_ALARM) {
    highCount++;
  } else {
    highCount = 0;
  }

  String state;
  if (highCount >= READINGS_NEEDED) {
    state = "ALARM";
    digitalWrite(LED_PIN, HIGH);
  } else if (vibration > VIBRATION_WARNING) {
    state = "WARNING";
    digitalWrite(LED_PIN, LOW);
  } else {
    state = "NORMAL";
    digitalWrite(LED_PIN, LOW);
  }

  Serial.print(millis());
  Serial.print(",");
  Serial.print(vibration);
  Serial.print(",");
  Serial.print(temp.temperature);
  Serial.print(",");
  Serial.println(state);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println(state);
  display.display();

  delay(500);
}
