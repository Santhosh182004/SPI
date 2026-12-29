// Task 2 - PIC-to-PIC SPI Communication for LED Control
// SPI Slave side program

#include <pic.h>
#define _XTAL_FREQ 20000000  

#define LED1 RD0              // LED 1-ah RD0-ku assign panrom
#define LED2 RD1              // LED 2-ah RD1-ku assign panrom

// SPI Slave configuration function
void spi_init()
{
    ADCON1 = 0x06;            // Analog pins-ah digital I/O-va maathurom

    TRISA5 = 1;               // RA5/SS pin-ah input-ah set panrom (Slave Select)
    TRISC3 = 1;               // SCK pin input (Master clock receive pannum)
    TRISC4 = 1;               // SDI pin input (Master SDO-la irundhu data varum)
    TRISC5 = 0;               // SDO pin output (Master SDI- ku data anuppum)

    SSPSTAT = 0x40;           // SMP = 0 (input mode-la clear irukkanum), CKE = 1
    SSPCON = 0x24;            // SSPEN = 1 (SPI enable), CKP = 0, Slave mode with /SS enabled
}

// SPI vazhiya oru byte receive panra function
unsigned char spi_receive()
{
    while(BF == 0);           // Full 8-bit byte receive aagura varaikum wait panrom
    return SSPBUF;            // Received byte return pannum; read pannumbothu BF clear aagum
}

void main()
{
    unsigned char data;

    TRISD0 = 0;               // LED 1 pin output
    TRISD1 = 0;               // LED 2 pin output
    LED1 = 0;                 // Initial-ah LED 1 OFF
    LED2 = 0;                 // Initial-ah LED 2 OFF

    spi_init();               // SPI Slave module initialize panrom

    while(1)
    {
        data = spi_receive(); // Master anuppura command byte-ah receive panrom

        if(data == '1')
        {
            LED1 = 1;         // LED 1 ON
            LED2 = 0;         // LED 2 OFF
        }
        else if(data == '2')
        {
            LED1 = 0;         // LED 1 OFF
            LED2 = 1;         // LED 2 ON
        }
        else if(data == '3')
        {
            LED1 = 1;         // Both LEDs ON
            LED2 = 1;
        }
        else if(data == '0')
        {
            LED1 = 0;         // Both LEDs OFF
            LED2 = 0;
        }
    }
}