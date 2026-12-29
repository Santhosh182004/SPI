// Task 1 – PIC-to-PIC SPI Communication with LCD Display and SPI Debugger Monitoring
// SPI Master side program

#include <pic.h>
#define _XTAL_FREQ 20000000   

#define CS RB0                // Chip Select (Slave Select) pin-ah RB0-ku assign panrom

// SPI Master configuration function
void spi_init()
{
    TRISC3 = 0;               // SCK (Clock) pin-ah output-ah set panrom
    TRISC4 = 1;               // SDI (Data In) pin-ah input-ah set panrom
    TRISC5 = 0;               // SDO (Data Out) pin-ah output-ah set panrom

    CS = 1;                   // Initial-ah slave-ah deselect (HIGH) panni vaikkurom
    TRISB0 = 0;               // CS pin-ah output-ah set panrom

    SSPSTAT = 0x40;           //0100 0000, Here 7th bit-->SMP = 0 (Middle sampling), 6th bit--->CKE = 1 (Active-to-Idle clock transition)
    SSPCON = 0x22;            //0010 0010, Here 5th bit--> SSPEN = 1 (SPI Enable), Here bits(3-0) confiuration is SPI Master mode, Clock = Fosc/64, Here 4th bit-->CKP = 0 means Clock Idle State is Low 
}

// Single byte data-va SPI vazhiya send panra function
void spi_send(unsigned char data)
{
    unsigned char dummy;

    SSPBUF = data;       // Load data and initiate SPI transfer

    while(BF == 0);      // Wait for transmission and reception completion

    dummy = SSPBUF;      // Dummy read panni BF flag-ah clear panrom

    __delay_ms(5);       // Allow slave to process data and update LCD
}

// Full string-ah character by character-ah anuppura function
void spi_string(const char *str)
{
    while(*str != '\0')       // String-oda end ('\0') varra varaikum loop run aagum
    {
        spi_send(*str);       // Ovvoru character-ah SPI-la send panrom
        str++;                // Next character-ku pointer-ah move panrom
    }
}

void main()
{
    unsigned char i;

    spi_init();               // SPI Master module-ah initialize panrom

    // Slave microcontroller-oda LCD initialize aagura varaikum 200ms wait panrom
    for(i = 0; i < 20; i++)
    {
        __delay_ms(10);
    }

    while(1)
    {
        // --- Message 1: HELLO SPI ---
        CS = 0;                   // CS LOW panni Slave-ah select panrom
        spi_send(0x0D);           // Custom control byte (0x0D) anuppi Slave LCD-ah clear panrom
        spi_string("HELLO SPI");  // "HELLO SPI" string-ah transmit panrom
        CS = 1;                   // Transmission mudinjathum CS HIGH panni Slave-ah deselect panrom

        // 2 seconds delay (200 x 10ms)
        for(i = 0; i < 200; i++)
        {
            __delay_ms(10);
        }

        // --- Message 2: WELCOME ---
        CS = 0;                   // Marubadiyum Slave-ah select panrom
        spi_send(0x0D);           // LCD-ah clear panna 0x0D anuppurom
        spi_string("WELCOME");    // "WELCOME" string-ah transmit panrom
        CS = 1;                   // Slave-ah deselect panrom

        // 2 seconds delay (200 x 10ms)
        for(i = 0; i < 200; i++)
        {
            __delay_ms(10);
        }
    }
}