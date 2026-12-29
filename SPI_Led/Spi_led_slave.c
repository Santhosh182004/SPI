// Task 2 - PIC-to-PIC SPI Communication for LED Control
// SPI Master side program

#include <pic.h>
#define _XTAL_FREQ 20000000 
    
#define CS RB0                // Macros mapping of Chip Select pin

// SPI Master configuration function
void spi_init()
{
    TRISC3 = 0;               // SCK pin output (Master clock generate pannum)
    TRISC4 = 1;               // SDI pin input (Slave SDO-la irundhu data varum)
    TRISC5 = 0;               // SDO pin output (Slave SDI-ku data anuppum)

    TRISB0 = 0;               // CS pin-ah output-aa set panrom
    CS = 1;                   // Initial-ah Slave-ah deselect (HIGH) vaikkurom

    SSPSTAT = 0x40;           // SMP = 0 (mid-bit sample), CKE = 1 (active-to-idle edge)
    SSPCON = 0x22;            // SSPEN = 1 (SPI enable), CKP = 0 (idle LOW), Master Fosc/64
}

// Single byte data-va transmit panra function
void spi_send(unsigned char data)
{
    unsigned char dummy;

    SSPBUF = data;            // Byte-ah SSPBUF-la load panni transfer start panrom
    while(BF == 0);           // 8-bit transfer complete aagura varaikum wait panrom
    dummy = SSPBUF;           // SSPBUF read panni BF flag-ah clear panrom
    __delay_ms(5);            // Slave byte process panna small buffer delay
}

void main()
{
    unsigned char i;

    spi_init();               // SPI Master initialization
    __delay_ms(20);           // Slave initialization delay

    while(1)
    {
        CS = 0;               // Slave-ah select panrom
        spi_send('1');        // LED 1 ON, LED 2 OFF
        CS = 1;               // Slave-ah deselect panrom

        for(i = 0; i < 200; i++)
        {
            __delay_ms(10);   // 2 seconds delay
        }

        CS = 0;
        spi_send('2');        // LED 1 OFF, LED 2 ON
        CS = 1;

        for(i = 0; i < 200; i++)
        {
            __delay_ms(10);
        }

        CS = 0;
        spi_send('3');        // Both LEDs ON
        CS = 1;

        for(i = 0; i < 200; i++)
        {
            __delay_ms(10);
        }

        CS = 0;
        spi_send('0');        // Both LEDs OFF
        CS = 1;

        for(i = 0; i < 200; i++)
        {
            __delay_ms(10);
        }
    }
}