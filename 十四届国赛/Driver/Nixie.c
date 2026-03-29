#include <STC15F2K60S2.H>
#include "Nixie.h"

unsigned char code Nixie_Num[] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,
                                 0x82,0xf8,0x80,0x90,0xff,0xbf,0x8e,0x8c};
																											// - F P
void Nixie_Disp(unsigned char pos,unsigned char dat,unsigned char point)    
{
    unsigned char temp = 0; 
    //消隐
    P0 = 0xff;
    temp = (P2 & 0x1f) | 0xe0;
    P2 = temp;
    temp &= 0x1f;
    P2 = temp;

    //位选端
    P0 = 0x01 << pos;
    temp = (P2 & 0x1f) | 0xc0;
    P2 = temp;
    temp &= 0x1f;
    P2 = temp;

    //段选端
    P0 = Nixie_Num[dat];
    if(point)
		{
        P0 &= 0x7f;
		}
    temp = (P2 & 0x1f) | 0xe0;
    P2 = temp;
    temp &= 0x1f;
    P2 = temp;


}


