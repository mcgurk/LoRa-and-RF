
#### wiring for ESP8266: LED used as LoRa-RST and I<sup>2</sup>C (D1(GPIO5)/D2(GPIO4)) useable
RFM95 | Direction | ESP8266/Wemos/NodeMCU | ESP-201
--- | --- | --- | ---
MISO/SDO (SPI) 🟤 | &leftarrow; | D6 (GPIO12) (SPI MISO) | IO12
MOSI/SDI (SPI) 🟠 | &rightarrow; | D7 (GPIO13) (SPI MOSI) | IO13
SCK/SCLK (SPI) 🟡 | &leftarrow; | D5 (GPIO14) (SPI SCLK) | IO14
NSS/SS/CS (SPI) 🟢 | &leftarrow; | D3 (GPIO0) | IO0
RESET 🔵 | &leftarrow; | D4 (GPIO2) | IO2
DIO0 (IRQ) 🔘 | &rightarrow; | D8 (GPIO15) | IO15
GND ⚫ | | G | GND
3.3V 🔴 | | 3V3 | 3.3V
ANA/ANT | | Antenna (86mm)

**Warning:** if DIO0 interrupt signal is triggered, ESP8266 doesn't boot up. This is safe wiring only if interrupt is not used.

**Warning:** If DIO1 is not utilized, RST cannot be GPIO0. This is Radiolib software limitation. https://github.com/jgromes/RadioLib/issues/305
