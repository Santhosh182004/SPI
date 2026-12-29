# PIC-to-PIC SPI with a 16×2 LCD

[Repository index](../README.md)

Send a complete message under one chip-select pulse and let the second PIC handle the LCD timing.

## Firmware and circuit

- **Components** Two PIC16F877As and an LM016L character LCD.
- **Tools** Legacy MPLAB IDE, HI-TECH PICC with `pic.h`, and Proteus 8.
- **Editable schematic** [Spi_lcd.pdsprj](Spi_lcd.pdsprj)

| PIC role | Source | Proteus program file |
| --- | --- | --- |
| Master | [spi_lcd.c](spi_lcd.c) | `SPI_LCD.hex` |
| Receiver | [SPI_Slave_lcd.c](SPI_Slave_lcd.c) | `spi_lcd_slave.hex` |

## Connections

| Signal | Master PIC | Receiver PIC |
| --- | --- | --- |
| Clock | RC3/SCK output | RC3/SCK input |
| MOSI | RC5/SDO | RC4/SDI |
| MISO | RC4/SDI | RC5/SDO |
| Active-low select | RB0 | RA5/SS |

The receiver sets `ADCON1 = 0x06` to use RA5 as a digital input. Both PICs use a 20 MHz clock. The master clocks data at Fosc/64 and waits 5 ms after each byte.

The receiver connects RD0–RD7 to LCD D0–D7 in 8-bit mode. RC0 drives RS, RC1 drives R/W and RC2 pulses E.

## Message format and expected output

The master waits about 200 ms at startup so the receiver can initialize the LCD. It then holds select low for an entire message. Each message begins with `0x0D`. The receiver translates this byte into the LCD clear instruction `0x01` and writes subsequent bytes as characters.

| SPI bytes in hexadecimal | Expected first row |
| --- | --- |
| `0D 48 45 4C 4C 4F 20 53 50 49` | HELLO SPI |
| `0D 57 45 4C 43 4F 4D 45` | WELCOME |

The master pauses about two seconds between messages. Clearing the LCD removes the trailing characters of the longer message before the shorter one appears.

## Reproducing the exercise

1. Create two PIC16F877A projects using HI-TECH PICC. Add one source per project as shown above and build each HEX separately.
2. Open the linked schematic. Assign the corresponding HEX to each PIC in its Program File field and set both clocks to 20 MHz.
3. Use the SPI debugger to check for the leading 0x0D and compare the following bytes with the LCD row. If the first message is correct but old characters remain, check the clear-command branch.

The output table is derived from the supplied firmware. A matching simulation capture was unavailable.
