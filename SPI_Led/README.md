# Two-LED control over SPI

[Repository index](../README.md)

Select four output states on the receiving PIC using a single ASCII command per transfer.

## Firmware and circuit

- **Components** Two PIC16F877As and red and green LEDs.
- **Tools** Legacy MPLAB IDE, HI-TECH PICC with `pic.h`, and Proteus 8.
- **Editable schematic** [SPI_Led.pdsprj](SPI_Led.pdsprj)

| PIC role | Source | Proteus program file |
| --- | --- | --- |
| Master | [Spi_led_slave.c](Spi_led_slave.c) | `spi_led.hex` |
| Receiver | [spi_master_led.c](spi_master_led.c) | `SPI_master_led.hex` |

## Connections

| Signal | Master PIC | Receiver PIC |
| --- | --- | --- |
| Clock | RC3/SCK output | RC3/SCK input |
| MOSI | RC5/SDO | RC4/SDI |
| MISO | RC4/SDI | RC5/SDO |
| Active-low select | RB0 | RA5/SS |

The receiver sets `ADCON1 = 0x06` to use RA5 as a digital input. Both PICs use a 20 MHz clock. The master clocks data at Fosc/64 and waits 5 ms after each byte.

## Command sequence and expected output

The master asserts select separately for each command and waits about two seconds between commands. The receiver starts with both outputs low. It compares the received byte with ASCII digits.

| Command | Byte | RD0 / LED1 | RD1 / LED2 |
| --- | --- | --- | --- |
| `'1'` | `0x31` | ON | OFF |
| `'2'` | `0x32` | OFF | ON |
| `'3'` | `0x33` | ON | ON |
| `'0'` | `0x30` | OFF | OFF |

An unrecognized byte leaves the previous state in place. For example, binary `0x01` will miss the comparison with ASCII `0x31`.

## Source notes

The original filenames reverse the roles. `Spi_led_slave.c` drives RB0 and generates SCK. `spi_master_led.c` waits for incoming bytes on the receiver. The build table follows the original MPLAB source lists and the register settings. One stray `t` after the clock definition was removed from the master source to correct a syntax error.

## Reproducing the exercise

1. Create two PIC16F877A projects using HI-TECH PICC. Add one source per project as shown above and build each HEX separately.
2. Open the linked schematic. Assign the corresponding HEX to each PIC in its Program File field and set both clocks to 20 MHz.
3. Check for 31, 32, 33 and 30 in hexadecimal on MOSI, then compare RD0 and RD1 with the table. Confirm the master HEX is on the PIC driving the clock.

The output table is derived from the supplied firmware. A matching simulation capture was unavailable.
