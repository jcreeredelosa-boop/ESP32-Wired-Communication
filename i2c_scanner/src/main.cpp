#include <Arduino.h>
#include <Wire.h>

constexpr int I2C_SDA_PIN = 21;
constexpr int I2C_SCL_PIN = 22;

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("\nI2C scanner starting...");
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  int found = 0;

  for (uint8_t address = 0x01; address <= 0x7E; address++) {
    Wire.beginTransmission(address);
    uint8_t error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Found device at 0x");
      if (address < 0x10) Serial.print('0');
      Serial.println(address, HEX);
      found++;
    }
  }

  if (found == 0) {
    Serial.println("No I2C devices found");
  } else {
    Serial.print("Scan complete. Devices found: ");
    Serial.println(found);
  }
}

void loop() {
  // Scan runs once at startup.
}
