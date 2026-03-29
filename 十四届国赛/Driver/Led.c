#include <STC15F2K60S2.H>
#include "Led.h"


//void LED_Disp(unsigned char pos,unsigned char enable)
//{
//    unsigned char temp = 0;
//    unsigned char led = 0x00;
//    static unsigned char led_Old = 0xff;    //¸¨ÖúÅĞ¶Ï

//    if(enable)
//        led |= 0x01 << pos;
//    else 
//        led &= ~(0x01 << pos);

//    if(led != led_Old)
//    {
//        P0 = ~led;
//        temp = (P2 & 0x1f) | 0x80;
//        P2 = temp;
//        temp &= 0x1f;
//        P2 = temp;

//        led_Old = led;
//    }
//    
//}


void Led_Disp(unsigned char* Led_Show, unsigned char enable)
{
	unsigned char temp = 0;
	unsigned char led = 0x00;
	unsigned char led_Old = 0xff;
	
	led = (Led_Show[0] << 0) | (Led_Show[1] << 1) | (Led_Show[2] << 2) | (Led_Show[3] << 3) | 
					(Led_Show[4] << 4) | (Led_Show[5] << 5) | (Led_Show[6] << 6) | (Led_Show[7] << 7);
	
	if(!enable) led = 0x00;
	
	if(led != led_Old)
	{
		P0 = ~led;
		temp = (P2 & 0x1f) | 0x80;
		P2 = temp;
		temp &= 0x1f;
		P2 = temp;

		led_Old = led;
	}
	
}

