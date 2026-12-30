const int LED_PIN = 26;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Health monitor starting...");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  Serial.println("LED on");
  delay(100);

  digitalWrite(LED_PIN, LOW);
  Serial.println("LED off");
  delay(100);
}