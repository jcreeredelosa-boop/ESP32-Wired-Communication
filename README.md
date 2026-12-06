# Laboratory Activity 8: Wired Communication
## ESP32 – UART, I²C, and SPI

**Platform:** ESP32-WROOM-32  
**Development Environment:** Visual Studio Code + PlatformIO  
**Framework:** Arduino  
**Serial Monitor Baud Rate:** 115200

---

## 1. Laboratory Objective

The objective of this laboratory activity is to verify the three wired communication interfaces available on the ESP32 microcontroller: UART, I²C, and SPI.

The activity uses loopback connections to test UART and SPI communication and an I²C OLED display to identify a connected device through its I²C address.

## 2. Materials Used

- ESP32-WROOM-32 development board
- USB data cable
- Breadboard
- Male-to-male jumper wires
- I²C OLED display (four-pin: VCC, GND, SCL, SDA)
- Computer with Visual Studio Code
- PlatformIO IDE extension
- Arduino framework

## 3. GPIO Pin Assignments

The following GPIO pins were used for the three communication interfaces.

| Signal | GPIO Used |
|---|---:|
| UART TX | GPIO 26 |
| UART RX | GPIO 27 |
| I²C SDA | GPIO 21 |
| I²C SCL | GPIO 22 |
| SPI SCK | GPIO 18 |
| SPI MOSI | GPIO 23 |
| SPI MISO | GPIO 19 |
| SPI CS | GPIO 27 |

**Note:** GPIO 27 is shared between the UART RX and SPI CS configurations because the tests are performed separately, not simultaneously.

## 4. Wiring Connections

### A. UART Loopback

UART was tested by connecting the transmitter (TX) directly to the receiver (RX) using a jumper wire.

| ESP32 Pin | Connection |
|---|---|
| GPIO 26 (TX) | GPIO 27 (RX) |

The ESP32 transmitted the message `PING` through UART2 at 9600 baud. The receiver read the transmitted bytes and displayed them in the Serial Monitor.

### B. I²C OLED Display

The OLED display was connected to the ESP32 using four jumper wires.

| OLED Pin | ESP32 Connection |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCL | GPIO 22 |
| SDA | GPIO 21 |

The I²C scanner checked device addresses from `0x01` to `0x7E` and identified the connected OLED display.

### C. SPI Loopback

SPI was tested by connecting the Master Out Slave In (MOSI) pin directly to the Master In Slave Out (MISO) pin.

| ESP32 Pin | Signal |
|---|---|
| GPIO 18 | SCK |
| GPIO 23 | MOSI |
| GPIO 19 | MISO |
| GPIO 27 | CS |

**Loopback connection:**

GPIO 23 (MOSI) → GPIO 19 (MISO)

The ESP32 transmitted the hexadecimal value `0xA5` and checked whether the same value was received.

### Wiring Diagram / Photographic Evidence

Insert your labeled wiring diagram or actual photographs here.

- UART loopback wiring
- I²C OLED wiring
- SPI loopback wiring

---

## 5. Test Results

### A. UART Loopback Test

**UART with jumper connected**

Expected Result: The ESP32 should transmit `PING` and receive the same message through the RX pin.

Observed Result: The ESP32 successfully transmitted and received all four characters of `PING`.

Serial Monitor Output:

```text
UART2 loopback test started.
Connect GPIO26 (TX) to GPIO27 (RX).
Sent: PING
Received byte: 0x50 (P)
Received byte: 0x49 (I)
Received byte: 0x4E (N)
Received byte: 0x47 (G)
Sent: PING
```

**UART without jumper**

Expected Result: The ESP32 should continue transmitting `PING`, but the receiver should no longer receive valid transmitted bytes because the TX and RX pins are disconnected.

Observed Result: [Insert your actual observation.]

### B. I²C Scanner Test

**I²C with OLED connected**

Expected Result: The scanner should detect the OLED display and print its I²C address.

Observed Result: The ESP32 successfully detected the OLED display at address `0x3C`.

Serial Monitor Output:

```text
I2C scanner starting...

Found device at 0x3C

Scan complete. Devices found: 1
```

**I²C without OLED connected**

Expected Result: The scanner should report that no I²C devices were found.

Observed Result: The scanner successfully reported that no I²C devices were found.

Serial Monitor Output:

```text
I2C scanner starting...

No I2C devices found
```

### C. SPI Loopback Test

**SPI with jumper connected**

Expected Result: The ESP32 should transmit `0xA5` through MOSI and receive the same value through MISO.

Observed Result: [Insert your actual observation.]

Expected Serial Monitor Output:

```text
SPI loopback test started.

Sent 0xA5, received 0xA5
Sent 0xA5, received 0xA5
Sent 0xA5, received 0xA5
```

**SPI without jumper**

Expected Result: The received value should no longer reliably match `0xA5` because MOSI and MISO are disconnected.

Observed Result: [Insert your actual observation.]

### D. Baud Rate Experiment

The baud rate of the USB Serial connection was changed from 115200 to 9600 while keeping the Serial Monitor at different baud rates.

**USB Serial at 9600, Serial Monitor at 115200**

Expected Result: The Serial Monitor should display unreadable or garbled characters because the baud rates do not match.

Observed Result: [Insert your actual observation.]

**USB Serial at 9600, Serial Monitor at 9600**

Expected Result: The Serial Monitor should display readable output because both baud rates match.

Observed Result: [Insert your actual observation.]

---

## 6. Expected Versus Observed Results Summary

| Test | Expected | Observed |
|---|---|---|
| UART with jumper | PING received | Successfully received P, I, N, G |
| UART without jumper | No valid PING received | [Insert observation] |
| I²C with module | OLED address detected | Found device at 0x3C |
| I²C without module | No I²C devices found | No I2C devices found |
| SPI with jumper | Received 0xA5 | [Insert observation] |
| SPI without jumper | Different or unstable value | [Insert observation] |
| USB 9600 / Monitor 115200 | Garbled output | [Insert observation] |
| USB 9600 / Monitor 9600 | Readable output | [Insert observation] |

---

## 7. Guide Questions

### 1. Why does UART need both sides to use the same baud rate, while SPI uses a clock line?

UART does not have a separate clock signal, so both the transmitter and receiver must use the same baud rate to correctly interpret the transmitted bits. SPI uses a dedicated clock line (SCK) to synchronize communication and determine when data should be transmitted and received.

### 2. Why can two devices with the same address not share one I²C bus?

I²C uses device addresses to identify which device should respond to a communication request. If two devices have the same address, both may respond simultaneously, resulting in communication conflicts or ambiguous data. Different addresses or an I²C multiplexer are needed to avoid this problem.

### 3. Why is CS set HIGH between SPI transfers?

CS (Chip Select) is set HIGH to deselect the SPI device between communication transactions. This prevents the device from interpreting subsequent clock signals and data as part of an active transaction.

---

## 8. Conclusion

This laboratory activity demonstrated the three wired communication interfaces of the ESP32: UART, I²C, and SPI.

The UART loopback test successfully transmitted and received the message `PING` using GPIO 26 and GPIO 27. The I²C scanner successfully detected the OLED display at address `0x3C` and confirmed that no devices were present when the OLED was disconnected.

The SPI loopback test was used to examine data transmission and reception through the MOSI and MISO pins. The baud-rate experiment also demonstrated the importance of matching communication speeds between serial devices.

Overall, the activity provided practical experience in configuring GPIO pins, establishing wired communication, and verifying data transmission using the ESP32 and PlatformIO.

---

## 9. Repository Structure

```text
Lab-Activity-8-Wired-Communication/
│
├── uart_loopback/
│   ├── platformio.ini
│   └── src/
│       └── main.cpp
│
├── i2c_scanner/
│   ├── platformio.ini
│   └── src/
│       └── main.cpp
│
├── spi_loopback/
│   ├── platformio.ini
│   └── src/
│       └── main.cpp
│
├── evidence/
│   ├── wiring_uart.jpg
│   ├── wiring_i2c.jpg
│   ├── wiring_spi.jpg
│   ├── uart_with_jumper.png
│   ├── uart_without_jumper.png
│   ├── i2c_with_module.png
│   ├── i2c_without_module.png
│   ├── spi_with_jumper.png
│   ├── spi_without_jumper.png
│   ├── baud_mismatch.png
│   └── baud_match.png
│
└── README.md
```

**Submitted by:** [Your Name]  
**Laboratory Activity:** 8 – Wired Communication  
**Platform:** ESP32-WROOM-32 with PlatformIO
