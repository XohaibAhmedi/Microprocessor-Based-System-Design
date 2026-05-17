#include <reg51.h> 
#define lcd P3  // LCD data lines connected to Port 0 
 
// Control pins 
sbit rs = P2^6;  // Register Select 
sbit rw = P2^5;  // Read/Write 
sbit en = P2^7;  // Enable 
 
// Function declarations 
void delay(unsigned int ms); 
void lcd_cmd(unsigned char cmd); 
void lcd_data(unsigned char dat); 
void lcd_str(char *s); 
void lcd_init(void); 
 
// Delay function 
void delay(unsigned int ms) { 
    unsigned int i, j; 
    for(i = 0; i < ms; i++) 
        for(j = 0; j < 1275; j++); 
} 
 
// Send command to LCD 
void lcd_cmd(unsigned char cmd) { 
    lcd = cmd; 
    rs = 0;   // Command mode
    rw = 0;   // Write mode 
    en = 1; 
    delay(2); 
    en = 0; 
    delay(2); 
}
 
// Send data (character) to LCD 
void lcd_data(unsigned char dat) { 
    lcd = dat; 
    rs = 1;   // Data mode 
    rw = 0;   // Write mode 
    en = 1; 
    delay(2); 
    en = 0; 
    delay(2); 
} 
 
// Send full string to LCD 
void lcd_str(char *s) { 
    while(*s) { 
        lcd_data(*s++); 
    } 
} 
 
// Initialize LCD 
void lcd_init(void) { 
    lcd_cmd(0x38); // 8-bit, 2-line, 5x7 dots 
    delay(5); 
    lcd_cmd(0x0C); // Display ON, Cursor OFF 
    delay(5); 
    lcd_cmd(0x01); // Clear display 
    delay(5); 
    lcd_cmd(0x80); // Cursor to first line 
} 
 
void main(void) { 
    lcd_init(); 
    lcd_str("My Name is");      // First line
    lcd_cmd(0xC0);              // Move to second line
    lcd_str("Shaheer");         // Second line
    while(1); // Infinite loop to keep display on 
}
