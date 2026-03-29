#include <STC15F2K60S2.H>
#include "Box.h"



void Box_On()
{
	unsigned char temp = 0;
	
		P0 &= ~(0x40);
		P0 |= 0x10;
		temp = (P2 & 0x1f) | 0xa0;
		P2 = temp;
		temp &= 0x1f;
		P2 = temp;
	
}

void Box_Off()
{
	unsigned char temp = 0;
	
		P0 &= ~(0x40);
		P0 &= ~(0x10);
		temp = (P2 & 0x1f) | 0xa0;
		P2 = temp;
		temp &= 0x1f;
		P2 = temp;
	
	
}



