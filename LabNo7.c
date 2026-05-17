#include <reg51.h>

#define seg P0

sbit DISP1 = P2^0;
sbit DISP2 = P2^1;

unsigned char code digit_codes[] = {
    0x3F, 0x06, 0x5B, 0x4F,
    0x66, 0x6D, 0x7D, 0x07,
    0x7F, 0x6F
};

unsigned char count1 = 0;
unsigned char count2 = 0;
unsigned int ms = 0;
unsigned char active_display = 0;  // 1 or 2

void delay(unsigned int ms_val) {
    unsigned int i, j;
    for (i = 0; i < ms_val; i++)
        for (j = 0; j < 127; j++);
}

void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC;  // Reload for 1ms
    TL0 = 0x18;
    ms++;
    if (ms >= 1000) {
        ms = 0;
        if (active_display == 1) {
            count1 = (count1 + 1) % 10;
        } else if (active_display == 2) {
            count2 = (count2 + 1) % 10;
        }
    }
}

// External Interrupt 0 (INT0 - P3.2)
void ext_int0_ISR(void) interrupt 0 {
    active_display = 1;
}

// External Interrupt 1 (INT1 - P3.3)
void ext_int1_ISR(void) interrupt 2 {
    active_display = 2;
}

void show_display(unsigned char value, unsigned char disp_num) {
    if (disp_num == 1) {
        DISP1 = 0;
        DISP2 = 1;
    } else {
        DISP1 = 1;
        DISP2 = 0;
    }
    seg = digit_codes[value];
    delay(5);
}

void main() {
    TMOD = 0x11;  // Timer0 mode 1, INT0/INT1 on falling edge
    TH0 = 0xFC;
    TL0 = 0x18;
    
    IT0 = 1;  // INT0 edge triggered
    IT1 = 1;  // INT1 edge triggered
    EX0 = 1;  // Enable INT0
    EX1 = 1;  // Enable INT1

    ET0 = 1;  // Enable Timer0 interrupt
    EA = 1;   // Global interrupt enable
    TR0 = 1;  // Start Timer0

    while (1) {
        if (active_display == 1)
            show_display(count1, 1);
        else if (active_display == 2)
            show_display(count2, 2);
    }
}
