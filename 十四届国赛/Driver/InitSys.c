#include "InitSys.h"
#include <STC15F2K60S2.H>

void InitSystem()
{
	unsigned char temp = 0;
	//LED灯关闭
	P0 = 0xff;
	temp = (P2 & 0x1f) | 0x80;
	P2 = temp;
	temp &= 0x1f;
	P2 = temp;

	//蜂鸣器和继电器关闭
	P0 = 0x00;
	temp = (P2 & 0x1f) | 0xa0;
	P2 = temp;
	temp &= 0x1f;
	P2 = temp;
	
	
}


