#include <reg51.h>

// 7-segment patterns for digits 0–9 (common cathode)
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

// Timer-based 1-second delay (using 20 × 50ms)
void delay_1s() {
    unsigned int i;
    for(i = 0; i < 20; i++) {
        TH0 = 0x3C; // High byte for 50ms
        TL0 = 0xB0; // Low byte for 50ms
        TF0 = 0;    // Clear overflow flag
        TR0 = 1;    // Start timer
        while(TF0 == 0); // Wait for overflow
        TR0 = 0;    // Stop timer
    }
}

void main() {
    unsigned char number = 0;
    TMOD = 0x01; // Timer0 Mode 1 (16-bit)

    while(1) {
        P0 = seg_pattern[number];
        delay_1s();
        number++;
        if(number > 9) number = 0;
    }
}