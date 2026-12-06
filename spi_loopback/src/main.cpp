#include <Arduino.h>
#include <SPI.h>

// ESP32-WROOM-32 SPI pins
constexpr int SPI_SCK_PIN  = 18;
constexpr int SPI_MISO_PIN = 19;
constexpr int SPI_MOSI_PIN = 23;
constexpr int SPI_CS_PIN   = 27;

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(SPI_CS_PIN, OUTPUT);
  digitalWrite(SPI_CS_PIN, HIGH); // Deselect device while idle

  SPI.begin(SPI_SCK_PIN, SPI_MISO_PIN, SPI_MOSI_PIN, SPI_CS_PIN);
  Serial.println("\nSPI loopback test started.");
  Serial.println("Connect GPIO23 (MOSI) to GPIO19 (MISO).");
}

void loop() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));

  digitalWrite(SPI_CS_PIN, LOW);
  uint8_t received = SPI.transfer(0xA5);
  digitalWrite(SPI_CS_PIN, HIGH);

  SPI.endTransaction();

  Serial.print("Sent 0xA5, received 0x");
  if (received < 0x10) Serial.print('0');
  Serial.println(received, HEX);

  delay(1000);
}
