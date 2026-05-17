#include <reg51.h>   // Include the 8051 special function register definitions
void delay(void);    // Function prototype
void main(void)
{
	  while(1)      // Infinite loop
    {
        P1 = 0xAA;   // Output 0xAA to Port 1
        delay();     // Call delay
        P1 = 0x55;   // Output 0x55 to Port 1
        delay();     // Call delay
    }
}

void delay(void)
{
    unsigned char i;
    for (i = 0; i < 50; i++);  // Software delay loop (do nothing, just waste time)
}
