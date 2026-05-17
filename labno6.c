#include <reg51.h>

// 7-segment display patterns (0-9) for common cathode
code unsigned char seg_pattern[] = {
    0x3F,  // 0
    0x06,  // 1
    0x5B,  // 2
    0x4F,  // 3
    0x66,  // 4
    0x6D,  // 5
    0x7D,  // 6
    0x07,  // 7
    0x7F,  // 8
    0x6F   // 9
};

unsigned char number = 0;
unsigned int timer_count = 0;

void timer0_isr() interrupt 1 {
    TH0 = 0xFC;  // Reload values for 1ms interrupt
    TL0 = 0x18;
    timer_count++;
    
    if(timer_count == 1000) {  // Update every second (1000ms)
        number++;
        if(number > 9) number = 0;
        
        P0 = seg_pattern[number];  // Display on 7-segment
        timer_count = 0;
    }
}

void main() {
    // Timer 0 initialization
    TMOD = 0x01;  // Timer 0, mode 1 (16-bit)
    TH0 = 0xFC;   // Initial values for 1ms interrupt
    TL0 = 0x18;
    ET0 = 1;      // Enable Timer 0 interrupt
    EA = 1;       // Global interrupt enable
    TR0 = 1;      // Start timer

    P0 = seg_pattern[0];  // Initial display

    while(1);  // Infinite loop
}