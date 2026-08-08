/*
 * Microcontroller Telemetry Streamer for MATLAB HIL Dashboard
 * Target: ESP32 / Arduino Uno / Nano
 * Outputs CSV format: "Voltage,Current\n" at 10 Hz (100ms)
 */

#if defined(ESP32) || defined(ARDUINO_ARCH_ESP32)
  // ESP32 ADC1 Pins (GPIO 34 and GPIO 35 are input-only ADC pins)
  const int VOLTAGE_PIN = 34; // Connect Voltage Sensor / Potentiometer to GPIO 34
  const int CURRENT_PIN = 35; // Connect Current Sensor / Potentiometer to GPIO 35
  const float V_REF = 3.3;    // ESP32 3.3V Logic
  const int ADC_RES = 4095;   // 12-bit ADC Resolution
#else
  // Standard Arduino (Uno / Nano / Mega)
  const int VOLTAGE_PIN = A0; 
  const int CURRENT_PIN = A1; 
  const float V_REF = 5.0;    // Arduino 5.0V Logic
  const int ADC_RES = 1023;   // 10-bit ADC Resolution
#endif

// Sensor Calibration Factors
const float V_SCALE = 15.0;   // Scaling factor for voltage multiplier
const float I_SCALE = 10.0;   // Scaling factor for current multiplier

unsigned long lastSendTime = 0;
const unsigned long INTERVAL_MS = 100; // 10 Hz telemetry interval

void setup() {
  Serial.begin(115200);
  // Wait up to 3 seconds for serial connection
  while (!Serial && millis() < 3000) { ; }
}

void loop() {
  unsigned long currentTime = millis();
  
  if (currentTime - lastSendTime >= INTERVAL_MS) {
    lastSendTime = currentTime;

    // Read analog pin values
    int rawV = analogRead(VOLTAGE_PIN);
    int rawI = analogRead(CURRENT_PIN);

    // Convert raw ADC counts into real-world units (Volts, Amperes)
    float measuredVoltage = (rawV / (float)ADC_RES) * V_REF * V_SCALE;
    float measuredCurrent = (rawI / (float)ADC_RES) * V_REF * I_SCALE;

    // Fallback simulation value if pins are floating/unconnected during test
    if (measuredVoltage < 1.0) {
      measuredVoltage = 48.0 - (measuredCurrent * 0.12) + ((random(-10, 10)) * 0.01);
    }

    // Output over serial as CSV: "Voltage,Current"
    Serial.print(measuredVoltage, 2);
    Serial.print(",");
    Serial.println(measuredCurrent, 2);
  }
}