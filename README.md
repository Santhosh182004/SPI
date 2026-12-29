# SPI

Two PIC16F877A microcontrollers communicate over SPI in Proteus. In the first exercise, the receiver writes incoming characters to a 16×2 LCD. In the second, it interprets one byte at a time to control two LEDs.

| Task | Master sends | Receiver output |
| --- | --- | --- |
| [Spi_lcd](Spi_lcd/README.md) | A clear command followed by text | HELLO SPI and WELCOME on alternate transfers |
| [SPI_Led](SPI_Led/README.md) | ASCII digits 1, 2, 3 and 0 | Four combinations on RD0 and RD1 |

## Following a transfer

The master pulls RB0 low to select the receiver on RA5/SS. Writing to `SSPBUF` starts the clock. Both PICs poll the buffer-full flag `BF` and read `SSPBUF` after a byte arrives. The master discards its incoming byte. The receiver uses its byte to update the output.

| MSSP setting | Effect |
| --- | --- |
| Master `SSPCON = 0x22` | Enables SPI at Fosc/64. A 20 MHz clock gives a nominal SCK of 312.5 kHz. |
| Receiver `SSPCON = 0x24` | Enables SPI slave mode with hardware SS control. |
| Both `SSPSTAT = 0x40` | CKE is set. With CKP clear, SCK idles low and data changes on falling edges. |

Each folder has two C programs and an editable Proteus schematic. Build the programs separately because each defines its own `main`. The task guides map the original filenames to the correct PICs and describe expected behaviour from source inspection. No physical board test or new simulation run is claimed.

[Embedded portfolio](https://github.com/Santhosh182004/Santhosh182004/blob/main/PORTFOLIO.md) · [I²C](https://github.com/Santhosh182004/I2C) · [UART](https://github.com/Santhosh182004/UART)
