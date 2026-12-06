#include <Arduino.h>

// ESP32-WROOM-32 UART2 loopback
constexpr int UART2_TX_PIN = 26;
constexpr int UART2_RX_PIN = 27;
constexpr uint32_t USB_SERIAL_BAUD = 115200; // Change to 9600 for baud-rate experiment
constexpr uint32_t UART2_BAUD = 9600;

unsigned long lastPing = 0;

void setup() {
  Serial.begin(USB_SERIAL_BAUD);
  Serial2.begin(UART2_BAUD, SERIAL_8N1, UART2_RX_PIN, UART2_TX_PIN);
  delay(500);
  Serial.println("\nUART2 loopback test started.");
  Serial.println("Connect GPIO26 (TX) to GPIO27 (RX).");
}

void loop() {
  if (millis() - lastPing >= 1000) {
    lastPing = millis();
    Serial2.write("PING");
    Serial.println("Sent: PING");
  }

  while (Serial2.available() > 0) {
    uint8_t received = Serial2.read();
    Serial.print("Received byte: 0x");
    if (received < 16) Serial.print('0');
    Serial.print(received, HEX);
    Serial.print(" (");
    if (received >= 32 && received <= 126) Serial.write(received);
    else Serial.print('.');
    Serial.println(")");
  }
}
