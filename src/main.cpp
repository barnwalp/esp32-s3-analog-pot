#include <Arduino.h>

const int potPin = 18;  // GPIO 18 for potentiometer (analog input)
const int ledPin = 5;   // GPIO 5 for LED (PWM output)

// LEDC configuration
const int ledChannel = 0;
const int freq = 5000;
const int resolution = 8;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  
  // Setup LEDC for PWM
  ledcSetup(ledChannel, freq, resolution);
  ledcAttachPin(ledPin, ledChannel);
}

void loop() {
  int potValue = analogRead(potPin);

  // Map the potentiometer value to LED brightness (0-255)
  int brightness = map(potValue, 0, 4095, 0, 255);
  
  // Calculate voltage (assuming 3.3V reference)
  float voltage = (potValue / 4095.0) * 3.3;
  
  // Print readings to serial monitor
  Serial.print("Pot Value: ");
  Serial.print(potValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 2);  // 2 decimal places
  Serial.print("V | Brightness: ");
  Serial.println(brightness);
  
  // Set the LED brightness using LEDC PWM
  ledcWrite(ledChannel, brightness);
  
  // Small delay for stability
  delay(100);  // Increased delay for readable serial output
}