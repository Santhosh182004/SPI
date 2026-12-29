// Task 1 – PIC-to-PIC SPI Communication with LCD Display and SPI Debugger Monitoring
// SPI Slave Side Program:

#include <pic.h>
#define _XTAL_FREQ 20000000   

// LCD control pins PORTC-la connect pannirukkom
#define RS RC0                // Register Select: 0 = Command, 1 = Data
#define RW RC1                // Read/Write: 0 = Write mode
#define EN RC2                // Enable pin: High-to-Low pulse LCD-la latch pannum

// LCD-ku command anuppura function
void lcd_cmd(unsigned char cmd)
{
    PORTD = cmd;              // Command byte-ah PORTD (D0-D7) data lines-la podurom
    RS = 0;                   // Command register select panrom
    RW = 0;                   // Write operation select panrom

    EN = 1;                   // Enable pin-ah HIGH aakkurom
    __delay_ms(1);            // Setup time-ku chinna delay
    EN = 0;                   // Enable pin-ah LOW aakki command-ah LCD-kulla latch panrom

    __delay_ms(2);            // Command execute aaga LCD-ku time kudukkurom
}

// LCD-la single character display panna use aagura function
void lcd_data(unsigned char data)
{
    PORTD = data;             // ASCII character code-ah PORTD-la podurom
    RS = 1;                   // Data register select panrom
    RW = 0;                   // Write operation select panrom

    EN = 1;                   // Enable pin-ah HIGH aakkurom
    __delay_ms(1);            // Setup time delay
    EN = 0;                   // Enable pin-ah LOW aakki character-ah LCD-la latch panrom

    __delay_ms(2);            // Character write aaga delay
}

// 16x2 LCD initialization sequence
void lcd_init()
{
    TRISD = 0x00;             // PORTD pins ellathaiyum output-ah set panrom (LCD D0-D7)

    TRISC0 = 0;               // RS pin output
    TRISC1 = 0;               // RW pin output
    TRISC2 = 0;               // EN pin output

    EN = 0;                   // Initial-ah Enable pin LOW
    __delay_ms(20);           // Power-up stabilization delay (20ms)
    __delay_ms(20);           // Extra stabilization delay (total 40ms)

    lcd_cmd(0x38);            // 8-bit mode, 2 lines, 5x8 dots
    lcd_cmd(0x08);            // Display OFF
    lcd_cmd(0x01);            // Clear LCD display
    lcd_cmd(0x06);            // Cursor auto-increment
    lcd_cmd(0x0C);            // Display ON, Cursor OFF
    lcd_cmd(0x80);            // First row, first column
 }

// SPI Slave configuration function
void spi_init()
{
    ADCON1 = 0x06;            // PORTA analog pins-ah digital I/O-va maathurom (RA5/SS-kku mukkiyam)	  

    TRISA5 = 1;               // RA5/SS pin-ah input-ah set panrom (Slave Select mode-la input-aa irukkanum)

    TRISC3 = 1;               // SCK pin-ah input-ah set panrom (Slave clock-ah Master-kitta irunthu vaangum)
    TRISC4 = 1;               // SDI pin-ah input-ah set panrom (Master SDO-la irunthu varra data-va vaangum)
    TRISC5 = 0;               // SDO pin-ah output-ah set panrom (SPI module active-aagumbothu drive aagum)

    SSPSTAT = 0x40;           // SMP = 0 (Slave mode-la mandatory-ah 0 irukkanum), CKE = 1 (Master-oda match aaganum)
    SSPCON = 0x24;            // SSPEN = 1 (SPI enable), SSPM = 0100 (SPI Slave mode with /SS pin enabled)
}

// SPI vazhiya oru byte receive panra function
unsigned char spi_receive()
{
    while(BF == 0);           // 8 bits full-ah receive aagi SSPBUF-la vara varaikum wait panrom

    return SSPBUF;            // Received data-va return panrom (SSPBUF read aagumbothu BF auto-clear aagum)
}

void main()
{
    unsigned char data;

    lcd_init();               // Slave-oda LCD-ah initialize panrom
    spi_init();               // SPI Slave module-ah initialize panrom

    while(1)
    {
        data = spi_receive(); // Master anuppura byte-ah receive panrom

        if(data == 0x0D)      // Custom LCD clear control byte
        {
            lcd_cmd(0x01);    // LCD display-ah clear panrom
        }
        else
        {
            lcd_data(data);   // Received character-ah LCD-la display panrom
        }
    }
}