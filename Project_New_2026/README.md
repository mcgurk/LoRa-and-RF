## Bridge
#### wiring for ESP8266: I<sup>2</sup>C (D1(GPIO5)/D2(GPIO4)) is not useable
RFM95 | Direction | ESP8266/Wemos/NodeMCU
--- | --- | --- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | D6 (GPIO12) (SPI MISO)
MOSI/SDI (SPI) 🟠 | &rightarrow; | D7 (GPIO13) (SPI MOSI)
SCK/SCLK (SPI) 🟡 | &leftarrow; | D5 (GPIO14) (SPI SCLK)
NSS/SS/CS/SEL (SPI) 🟢 | &leftarrow; | D8 (GPIO15)
RESET 🔵 | &leftarrow; | D3 (GPIO0)
DIO0 (IRQ) 🔘 | &rightarrow; | D2 (GPIO4)
GND ⚫ | | G | GND
3.3V 🔴 | | 3V3 | 3V3
ANA/ANT | | Antenna (86mm) |

## Client with I<sup>2</sup>C
#### wiring for ESP8266: LED (D4/GPIO2) used as LoRa-RST and I<sup>2</sup>C (D1(GPIO5)/D2(GPIO4)) useable
RFM95 | Direction | ESP8266/Wemos/NodeMCU
--- | --- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | D6 (GPIO12) (SPI MISO)
MOSI/SDI (SPI) 🟠 | &rightarrow; | D7 (GPIO13) (SPI MOSI)
SCK/SCLK (SPI) 🟡 | &leftarrow; | D5 (GPIO14) (SPI SCLK)
NSS/SS/CS/SEL (SPI) 🟢 | &rightarrow; | D8 (GPIO15)
RESET 🔵 | &leftarrow; | D4 (GPIO2)
DIO0 (IRQ) 🔘  | &leftarrow; | D3 (GPIO0)
GND ⚫ | | G
3.3V 🔴 | | 3V3
ANA/ANT | | Antenna (86mm)

**Warning:** if DIO0 interrupt signal is triggered, ESP8266 doesn't boot up. This is safe wiring only if interrupt is not used.

**Warning:** If DIO1 is not utilized, RST cannot be GPIO0. This is Radiolib software limitation. https://github.com/jgromes/RadioLib/issues/305


#### wiring for ESP-201?ESP8266: I<sup>2</sup>C (D1(GPIO5)/D2(GPIO4)) is not useable
RFM95 | Direction | ESP8266/Wemos/NodeMCU | ESP-201
--- | --- | --- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | D6 (GPIO12) (SPI MISO) | GPIO19 (VSPI MISO) | IO12
MOSI/SDI (SPI) 🟠 | &rightarrow; | D7 (GPIO13) (SPI MOSI) | GPIO23 (VSPI MOSI) | IO13
SCK/SCLK (SPI) 🟡 | &leftarrow; | D5 (GPIO14) (SPI SCLK) | GPIO18 (VSPI SCLK) | IO14
NSS/SS/CS (SPI) 🟢 | &leftarrow; | D3 (GPIO0) | GPIO22 | IO0
RESET 🔵 | &leftarrow; | D8 (GPIO15) | GPIO5 | IO15
DIO0 (IRQ) 🔘 | &rightarrow; | D2 (GPIO4) | GPIO21 | IO4
GND ⚫ | | G | GND | GND
3.3V 🔴 | | 3V3 | 3V3 | 3.3V
ANA/ANT | | Antenna (86mm) |
