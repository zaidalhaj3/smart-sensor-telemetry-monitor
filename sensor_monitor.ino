// Smart Multi-Sensor Telemetry & Threshold Monitor
// Reads analog temperature/displacement sensors, applies moving-average filtering,
// and outputs structured telemetry frames over Serial.

const int TEMP_SENSOR_PIN = A0;
const int POS_SENSOR_PIN  = A1;
const int ALERT_LED_PIN   = 13;

const int SAMPLE_COUNT = 10;
const float TEMP_THRESHOLD_C = 45.0;

float readFilteredAnalog(int pin) {
  long sum = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    sum += analogRead(pin);
    delay(5);
  }
  return (float)sum / SAMPLE_COUNT;
}

float convertToCelsius(float rawAdc) {
  float voltage = (rawAdc / 1023.0) * 5.0;
  return voltage * 100.0; // Linear scaling (e.g., LM35 / conditioned RTD)
}

float convertToDisplacementMm(float rawAdc) {
  return (rawAdc / 1023.0) * 50.0; // 0-50mm linear range (e.g., LVDT simulation)
}

void setup() {
  pinMode(ALERT_LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("timestamp_ms,temperature_c,displacement_mm,status");
}

void loop() {
  float rawTemp = readFilteredAnalog(TEMP_SENSOR_PIN);
  float rawPos  = readFilteredAnalog(POS_SENSOR_PIN);

  float tempC = convertToCelsius(rawTemp);
  float dispMm = convertToDisplacementMm(rawPos);

  bool isHighTemp = tempC >= TEMP_THRESHOLD_C;
  digitalWrite(ALERT_LED_PIN, isHighTemp ? HIGH : LOW);

  Serial.print(millis());
  Serial.print(",");
  Serial.print(tempC, 2);
  Serial.print(",");
  Serial.print(dispMm, 2);
  Serial.print(",");
  Serial.println(isHighTemp ? "ALERT" : "NORMAL");

  delay(500);
}