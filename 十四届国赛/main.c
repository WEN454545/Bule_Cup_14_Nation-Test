/*=============头文件声明区===========*/
#include <STC15F2K60S2.H>
#include "InitSys.h"
#include "Key.h"
#include "Nixie.h"
#include "Led.h"
#include "iic.h"
#include "onewire.h"
#include "Wave.h"
#include "Box.h"
//=====================================================================================

/*==============================变量声明区============================================*/
unsigned char i;		//循环变量
unsigned char Key_Val,Key_Down,Key_Up,Key_Old;			//按键变量
unsigned char Key_SlowDown;								//按键延时
unsigned char Nixie_Dat[8] = {10,10,10,10,10,10,10,10};		//数码管显示值
unsigned char Nixie_Point[8] = {0,0,0,0,0,0,0,0};
unsigned char Nixie_Pos;								//遍及参数
unsigned char Nixie_SlowDown;							//数码管延时
unsigned char Led_Enable[8] = {0,0,0,0,0,0,0,0};		//LED使能

unsigned char Nixie_Show_Mode = 0;		//主界面		0_测距界面	1_参数界面 2_工厂模式
unsigned char Nixie_Show_Vice = 0;		//副界面		

float Tem = 23.5;				//温度
unsigned int Wave_Len = 0;		//超时波测距
unsigned char Value_Set[2] = {40,30};		//10~90cm		0~80°C
char adjust_Value = 0;			//超声波校准值
unsigned int Wave_V = 340;	//声速		m/s
unsigned char DAC_Low_Value = 10;			//DAC下限值		真实*10

unsigned char Len_Record_Dat[30];
unsigned char Len_Record_Index = 0;

unsigned char Time_100MS = 0;
unsigned int Time_2S = 0;
unsigned int Time_6S = 0;
unsigned char Time_200MS = 0;

bit Len_record = 0;			//记录标志 1为开始
bit Len_record_Fin = 0;	//记录完成
bit Da_Out_Index = 0;		//输出标志

//=====================================================================================

//函数声明
void Nixie_Clear()
{
	for(i = 0;i<8;i++)
	{
		Nixie_Dat[i] = 10;
		Nixie_Point[i] = 0;
	}
}

/*==============================按键函数区================================================*/
void Key_PutO()
{

	if (Key_SlowDown <= 10) return;
	Key_SlowDown = 0;
	


	Key_Val = Key_Read();
	Key_Down = Key_Val & (Key_Val ^ Key_Old);
	Key_Up = ~Key_Val & (Key_Val ^ Key_Old);	//不能写成 ~(Key_Val & (Key_Val ^ Key_Old))
	Key_Old = Key_Val;

	if(Len_record == 1) return;
	
	switch (Key_Down)	//按键触发
	{
		case 4:
			if(++Nixie_Show_Mode >= 3) Nixie_Show_Mode = 0;
			Nixie_Show_Vice = 0;
			Time_100MS = 0;
			for(i = 0;i<8;i++)
			{
				Led_Enable[i] = 0;
			}
		break;
		
		case 5:
			if(Nixie_Show_Mode == 0 || Nixie_Show_Mode == 1)
			{
				if(++Nixie_Show_Vice >= 2) Nixie_Show_Vice = 0;
			}
			else if(Nixie_Show_Mode == 2)
			{
				if(++Nixie_Show_Vice >= 3) Nixie_Show_Vice = 0;
			}

		break;
		case 8:
			if(Nixie_Show_Mode == 1)
			{
					if(Nixie_Show_Vice == 0) Value_Set[0] += 10;
					else if(Nixie_Show_Vice == 1) Value_Set[1] += 1;
					
				if(Value_Set[0] >= 90)	Value_Set[0] = 90;
				if(Value_Set[1] >= 80)	Value_Set[1] = 80;
			}
			else if(Nixie_Show_Mode == 2)
			{
				switch(Nixie_Show_Vice)
				{
					case 0:		//校准
						adjust_Value += 5;
						if(adjust_Value >=90) adjust_Value = 90;
					break;
					case 1:		//介质
						Wave_V += 10;
						if(Wave_V >=9990) Wave_V = 9990;
					break;
					case 2:		//DAC
						DAC_Low_Value += 1;
						if(DAC_Low_Value >=20) DAC_Low_Value = 20;
					break;
				}
				
			}
			if(Nixie_Show_Mode == 0)		//记录开始
			{
				Len_record = 1;
				Len_Record_Index = Time_6S = Time_200MS = 0;		//重置相关辅助
			}
		break;
		case 9:
			if(Nixie_Show_Mode == 1)
			{
				if(Nixie_Show_Vice == 0) Value_Set[0] -= 10;
				else if(Nixie_Show_Vice == 1) Value_Set[1] -= 1;
				
				if(Value_Set[0] <= 10)	Value_Set[0] = 10;
				if(Value_Set[1] >= 200)	Value_Set[1] = 0;
			}
			else if(Nixie_Show_Mode == 2)
			{
				switch(Nixie_Show_Vice)
				{
					case 0:		//校准
						adjust_Value -= 5;
						if(adjust_Value <= -90) adjust_Value = -90;
					break;
					case 1:		//介质
						Wave_V -= 10;
						if(Wave_V <=10) Wave_V = 10;
					break;
					case 2:		//DAC
						DAC_Low_Value -= 1;
						if(DAC_Low_Value <=1) DAC_Low_Value = 1;
					break;
				}
				
			}
			if(Nixie_Show_Mode == 0)		//记录开始
			{
				Da_Out_Index = 1;
				Time_200MS = Len_Record_Index = 0;		//重置相关辅助
			}
			
		break;
			
	}



}

/*==============================数码管显示函数区================================================*/
void Nixie_PutO()
{
	//数据获取区
	switch(Nixie_SlowDown)
	{
		case 40:
			Tem = rd_Temperature();
		break;
		case 70:
			Wave_Len = ( Wave_V / 1000.0f * rd_Wave_Time() / 0.17f  / 2.0f) + adjust_Value;
		break;
		
	}
	
	if(Nixie_SlowDown <= 100) return;
	Nixie_SlowDown = 0;


	//显示区
	switch(Nixie_Show_Mode)
	{
		case 0:			//测距
			Nixie_Clear();
			Nixie_Dat[0] = (unsigned char)(Tem * 10 /100) % 10;
			Nixie_Dat[1] = (unsigned char)(Tem * 10 /10) % 10;
			Nixie_Dat[2] = (unsigned char)((unsigned int)(Tem * 10) % 10);
		
			Nixie_Point[1] = 1;
			Nixie_Dat[3] = 11;
		
			if(Nixie_Show_Vice)		//米
			{
				i = 4;
				Nixie_Dat[4] = (unsigned char)(Wave_Len /1000) % 10;
				Nixie_Dat[5] = (unsigned char)(Wave_Len /100) % 10;
				Nixie_Dat[6] = (unsigned char)(Wave_Len /10) % 10;
				Nixie_Dat[7] = (unsigned char)(Wave_Len % 10);
				
				Nixie_Point[5] = 1;
				
				while(Nixie_Dat[i] == 0)
				{
					Nixie_Dat[i] = 10;
					if(++i == 5) break;
				}
				break;
			}
			else 
			{
				i = 4;
				Nixie_Dat[4] = (unsigned char)(Wave_Len /1000) % 10;
				Nixie_Dat[5] = (unsigned char)(Wave_Len /100) % 10;
				Nixie_Dat[6] = (unsigned char)(Wave_Len /10) % 10;
				Nixie_Dat[7] = (unsigned char)(Wave_Len % 10);
				
				while(Nixie_Dat[i] == 0)
				{
					Nixie_Dat[i] = 10;
					if(++i == 7) break;
				}
				break;
			}
		
		case 1:			//参数
			Nixie_Clear();
			Nixie_Dat[0] = 13;
			Nixie_Dat[1] = Nixie_Show_Vice + 1;
		
			Nixie_Dat[6] = Value_Set[Nixie_Show_Vice] / 10 % 10;
			Nixie_Dat[7] = Value_Set[Nixie_Show_Vice] % 10;
		
		break;
		
		case 2:			//工厂
			Nixie_Clear();
			Nixie_Dat[0] = 12;
			Nixie_Dat[1] = Nixie_Show_Vice + 1;
		
			switch(Nixie_Show_Vice)
			{
				case 0:		//校准值
					if(-adjust_Value >= 10)	Nixie_Dat[5] = 11 ;
					
					Nixie_Dat[6] = (adjust_Value >= 0) ? (unsigned char)adjust_Value / 10 % 10 : ( ((unsigned char)(-adjust_Value) >= 10) ? (unsigned char)(-adjust_Value) / 10 % 10 : 11 );
					Nixie_Dat[7] = (adjust_Value > 0) ? (unsigned char)adjust_Value % 10 : (unsigned char)(-adjust_Value) % 10 ;
					if(Nixie_Dat[6] == 0) Nixie_Dat[6] = 10;
				break;
				
				case 1:		//传输速度
					i = 4;
					Nixie_Dat[4] = (unsigned char)(Wave_V /1000) % 10;
					Nixie_Dat[5] = (unsigned char)(Wave_V /100) % 10;
					Nixie_Dat[6] = (unsigned char)(Wave_V /10) % 10;
					Nixie_Dat[7] = (unsigned char)(Wave_V % 10);
					while(Nixie_Dat[i] == 0)
					{
						Nixie_Dat[i] = 10;
						if(++i >= 7) break;
					}
				break;
				
				case 2:		//DAC下限
					Nixie_Dat[6] = DAC_Low_Value / 10 % 10;
					Nixie_Dat[7] = DAC_Low_Value % 10;
				
					Nixie_Point[6] = 1;
				break;
				
			}
		
		break;
		
		
	}
}

//=====================================================================================

/*==============================其他显示函数区================================================*/
void other_PutO()
{
	
	
	
	//led
	if(Nixie_Show_Mode == 0)
	{
		
		if(Wave_Len < 255)
		{
			for(i = 0;i<8;i++)
			{
				Led_Enable[i] = (Wave_Len >> i) & 0x01;
				
			}
		}
		else 
		{
			for(i = 0;i<8;i++)
			{
				Led_Enable[i] = 1;
				
			}
		}
	}
	else if(Nixie_Show_Mode == 1)
	{
		Led_Enable[7] = 1;
	}
	
	//Box
	if(Wave_Len >= Value_Set[0] - 5 && Wave_Len <= Value_Set[0] + 5 && Tem <= Value_Set[1])
		Box_On();
	else 
		Box_Off();

}

//=====================================================================================
/********************************定时器1处理***********************************************/
void Timer1Init(void)		//1毫秒@12.000MHz
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TL1 = 0x18;		//设置定时初值
	TH1 = 0xFC;		//设置定时初值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时

	EA = 1;
	ET1 = 1;
}
void Timer1Server () interrupt 3
{
	Key_SlowDown++;
	Nixie_SlowDown++;
	
	//重启判断
	if(Len_record == 0)
	if(Key_Val == 89)
	{
		if(++Time_2S >= 2000)
		{
			Time_2S = 0;
			if(Key_Val == 89)		//重启
			{
				Value_Set[0] = 40;
				Value_Set[1] = 30;
				adjust_Value = 0;
				Wave_V = 340;
				DAC_Low_Value = 10;
				Nixie_Show_Mode = 0;
				Nixie_Show_Vice = 0;
			}
		}
	}
	
	
	if(Len_record && ++Time_200MS >= 200)
	{
		Time_200MS = 0;
		Len_Record_Dat[Len_Record_Index] = Wave_Len;
		if(++Len_Record_Index >= 30) Len_Record_Index = 29;
		
	}
	
	if(Len_record && ++Time_6S >= 6000)
	{
		Len_record = 0;
	}		
	
	
	if(Da_Out_Index)
	{
		++Time_200MS;
		//DA输出1
		if(Da_Out_Index && Time_200MS >= 200)
			{
			Time_200MS = 0;
			if(Len_Record_Dat[Len_Record_Index] <= 10)
			{
				da_Write((float)DAC_Low_Value / 10.0f);
			}
			else if(Len_Record_Dat[Len_Record_Index] >= 90)
			{
				da_Write(5);
			}
			else
			{
				//da_Write(5 - (DAC_Low_Value/10.0f) / 80.0f * (Len_Record_Dat[Len_Record_Index] - 10) + (DAC_Low_Value/10.0f));
				da_Write((5 - ((float)DAC_Low_Value / 10.0)) / 80.0 * ((int)Len_Record_Dat[Len_Record_Index] - 10.0) + ((float)DAC_Low_Value / 10.0));
				
				
			}
			if(++Len_Record_Index >= 30) Da_Out_Index = 0;
		}
	}

	if(Nixie_Show_Mode == 2 && ++Time_100MS >= 100)
	{
		Time_100MS = 0;
		Led_Enable[0] ^= 1;
	}
	
	
	if(++Nixie_Pos >= 8) Nixie_Pos = 0;
	Nixie_Disp(Nixie_Pos,Nixie_Dat[Nixie_Pos],Nixie_Point[Nixie_Pos]);
	Led_Disp(Led_Enable,1);


}


//=====================================================================================


//主函数区

void main()
{
	InitSystem();
	while(rd_Temperature() == 85.0);
	Timer1Init();
	
	while(1)
	{
		Key_PutO();
		Nixie_PutO();
		other_PutO();
		
	}
	
	
}


