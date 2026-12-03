## Receiver / Bridge
#### Wiring for ESP8266 (I<sup>2</sup>C (D1(GPIO5)/D2(GPIO4)) is not useable)
RFM95 | Direction | ESP8266/Wemos/NodeMCU
--- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | D6 (GPIO12) (SPI MISO)
MOSI/SDI (SPI) 🟠 | &rightarrow; | D7 (GPIO13) (SPI MOSI)
SCK/SCLK (SPI) 🟡 | &leftarrow; | D5 (GPIO14) (SPI SCLK)
NSS/SS/CS/SEL (SPI) 🟢 | &leftarrow; | D8 (GPIO15)
RESET 🔵 | &leftarrow; | D3 (GPIO0)
DIO0 (IRQ) ⚪ | &rightarrow; | D2 (GPIO4)
GND ⚫ | | G | GND
3.3V 🔴 | | 3V3 | 3V3
ANA/ANT | | Antenna (86mm) |
**LED:** | |
LED | &rightarrow; | D4 (GPIO2)

## Transmitter / Client with I<sup>2</sup>C
#### Wiring for ESP8266 (I<sup>2</sup>C (D1(GPIO5)/D2(GPIO4)) useable)
RFM95 | Direction | ESP8266/Wemos/NodeMCU
--- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | D6 (GPIO12) (SPI MISO)
MOSI/SDI (SPI) 🟠 | &rightarrow; | D7 (GPIO13) (SPI MOSI)
SCK/SCLK (SPI) 🟡 | &leftarrow; | D5 (GPIO14) (SPI SCLK)
NSS/SS/CS/SEL (SPI) 🟢 | &leftarrow; | D8 (GPIO15)
RESET 🔵 | &leftarrow; | D3 (GPIO0)
DIO0 (IRQ) ⚪ | &rightarrow; | - (not connected, not needed)
GND ⚫ | | G
3.3V 🔴 | | 3V3
ANA/ANT | | Antenna (86mm)
**Sensors (I<sup>2</sup>C):** | |
SCL (I<sup>2</sup>C) | &leftrightarrow; | D1 (GPIO5)
SDA (I<sup>2</sup>C) | &leftrightarrow; | D2 (GPIO4)
**Deepsleep:** | |
D0 (GPIO16) | &rightarrow; | RST
**LED:** | |
LED | &rightarrow; | D4 (GPIO2)

#### Wiring for ESP-201
RFM95 | Direction | ESP-201
--- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | IO12 (SPI MISO)
MOSI/SDI (SPI) 🟠 | &rightarrow; | IO13 (SPI MOSI)
SCK/SCLK (SPI) 🟡 | &leftarrow; | IO14 (SPI SCLK)
NSS/SS/CS/SEL (SPI) 🟢 | &leftarrow; | IO0
RESET 🔵 | &leftarrow; | IO2
DIO0 (IRQ) ⚪ | &rightarrow; | - (not connected, not needed)
GND ⚫ | | G
3.3V 🔴 | | 3V3
ANA/ANT | | Antenna (86mm)
**Sensors 1-wire:** | |
1-wire | &leftrightarrow; | IO5
**Deepsleep:** | |
XPD (GPIO16) | &rightarrow; | RST
**LED:** | |
LED | &rightarrow; | TX(GPIO1)

**INFO**: Bootpins: D3(GPIO0), D4(GPIO2)/LED, D8(GPIO15)
**ESP-201**: Blue LED TX(GPIO1). Deepsleep XPD(GPIO16)->RST. Booting: GPIO15->GND, 3.3V->CHIP_EN. Flashmode: GPIO0->GND.
