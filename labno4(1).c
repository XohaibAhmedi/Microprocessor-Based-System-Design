#include <reg51.h>
void main(void)
{
  unsigned int s;
  while(1)
  {
    P1 = 0x55;
	for (s=0; s<40000; s++);
	
	P1=0xAA;
	for(s=0;s<40000;s++);
	}
}