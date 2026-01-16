#include "STC15F2K60S2.H"        
#include "sys.H"                
#include "displayer.H" 
#include "key.h"
#include "hall.h"
#include "Vib.h"
#include "beep.h"
#include "music.h"
#include "adc.h"
#include "uart1.h"
#include "uart2.h"
#include "stepmotor.h"
#include "DS1302.h"
#include "M24C02.h"
#include "FM_Radio.h"	
#include "EXT.h"
#include "IR.h"  



code unsigned long SysClock=11059200L;
#ifdef _displayer_H_                        
code char decode_table[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x00,0x08,0x40,0x01, 0x41, 0x48, 

	                       0x3f|0x80,0x06|0x80,0x5b|0x80,0x4f|0x80,0x66|0x80,0x6d|0x80,0x7d|0x80,0x07|0x80,0x7f|0x80,0x6f|0x80,0x38,0x3f,0x39,0x74,0x76,0x79,0x38,0x38,0x3f,0x40,0x40,0x76,0x79,0x38,0x38,0x3f,0x40,0x40 };  
            
#endif



#include "song.c" 

xdata unsigned int temp=0,flash=0,flash2=0,temp2=0,flashp1,flash3;         //模式，位数
xdata unsigned int flag0=1,flag1=0,flag2=0,flag3=0,flag4=0,flag5=0,flag6=0;  //模式
xdata unsigned int m1=0,m2=0,m3=0;
struct_ADC tem;
unsigned char e1,e2,e3;
xdata unsigned char mid,left,right,ready=0,stop=0;
unsigned char locked=0;
struct_DS1302_RTC tt={0,0,0,0x30,0x08,0x03,0x23};
 xdata unsigned char a1,a2,a3,a4,a5,a6,a7,a8;
unsigned char Music_tone,Music_PM; 
unsigned char password;
xdata unsigned char num;
unsigned char tryy;
unsigned char submit;
xdata unsigned char set1,set2,set3;
unsigned char p1,p2;
unsigned char xx;
char ct100ms=10;
unsigned int i;
char buf[4];

void care()
{
	mid=GetKeyAct(enumKey2);
	right=GetKeyAct(enumKey1);
	if(right==enumKeyPress){temp2++;locked=1; tryy=0; buf[0]=11;Uart1Print(buf,1);      SetBeep(1000,20);}
	
	if(mid==enumKeyPress&&locked==0)temp++;
	if(temp%7==0)
	{
		flag0=1,flag1=0,flag2=0,flag3=0,flag4=0,flag5=0,flag6=0;
	}
	if(temp%7==1){
	flag0=0,flag1=1,flag2=0,flag3=0,flag4=0,flag5=flag6=0;
	}
	else if(temp%7==2){
	flag0=0,flag1=0,flag2=1,flag3=0,flag4=0,flag5=flag6=0;
	}
	else if(temp%7==3){
	flag0=0,flag1=0,flag2=0,flag3=1,flag4=0,flag5=flag6=0;
	}
	else if(temp%7==4){
	flag0=0,flag1=0,flag2=0,flag3=0,flag4=1,flag5=flag6=0;
	p1=NVM_Read(22)/10;
	p2=NVM_Read(22)%10;
	}
	else if(temp%7==5){
	flag0=0,flag1=0,flag2=0,flag3=0,flag4=0,flag5=1,flag6=0;
	xx=1;
	}
	else if(temp%7==6){
	flag0=0,flag1=0,flag2=0,flag3=0,flag4=0,flag5=0,flag6=1;
	}

}

unsigned char test;
void care_100msting()
{
	LedPrint(NVM_Read(22));
	//ct100ms--;
	if(--ct100ms==0)ct100ms=10;

	if(locked==1)
	{
			a1=a5=26;
			a2=a6=27;
			a3=a7=28;
			a4=a8=29;
			Seg7Print(a1,a2,a3,a4,12,tryy/10,tryy%10,12);
		//	LedPrint(tryy);
			
	}
	else if(locked==0&&flag0==1)
	{
			Seg7Print(10,10,30,31,32,33,34,10);
	}
	else if(locked==0&&flag5==1)
	{
		if(xx==1)
		 Seg7Print(12,12,12,12,12,12,12,12);
	}
	else if(locked==0&&flag6==1)
	{
			tem=GetADC();
      e1=tem.Rt/100;
			tem.Rt/=100;
			e2=tem.Rt/10;
			e3=tem.Rt%10;
			Seg7Print(10,10,10,e1,e2,e3,10);
	}
	else if(locked==0&&flag4==1)
	{
		a7=p1,a8=p2;
		if(flash3)
		{
			if(ct100ms<=2)
			{
					if(flash3==2)a8=10;
					if(flash3==1)a7=10;
			}
				}

				Seg7Print(10,10,10,10,10,10,a7,a8);				

	}
	else if(locked==0&&flag4==0)
{

//	if(--ct100ms==0)ct100ms=10;
	if(flag1==1)
	{
		

		if(flash==0)tt=RTC_Read();
		a1=tt.year>>4;
		a2=tt.year&0x0f;
	//	if(a2>9)a2-=9,a1++;	
		a3=12;
		a4=tt.month>>4;
		a5=tt.month&0x0f;
		a6=12;
		a7=tt.day>>4;
		a8=tt.day&0x0f;
		}
		else if(flag2==1)
		{
			if(flash==0)tt=RTC_Read();
			a1=tt.hour>>4;
			a2=tt.hour&0x0f;
			a3=12;
			a4=tt.minute>>4;
			a5=tt.minute&0x0f;
			a6=12;
			a7=tt.second>>4;
			a8=tt.second&0x0f;
		}
		
		else if(flag3==1)
		{
			if(ready)
			{
				if(m3==0)
				{
					if(m2!=0)
					{
						m3=10;
						m2-=1;
					}	
					else if(m2==0&&m1!=0)
					{
						m1-=1;
						m2+=59,m3+=10;
					}
						else if(m2==0&&m1==0)
						{
						stop=1;
						SetMusic(Music_PM, Music_tone, &song, sizeof(song), enumMscDrvSeg7);
						}
				
					}
					if(stop==0)m3--;
			}
			a1=m1/10;
			a2=m1%10;
			a3=12;
			a4=m2/10;
			a5=m2%10;
			a6=12;
			a7=m3;
			a8=0xc;
			
		}
		
		
		if(ct100ms<=2)
		{
			if(flash)
			{
				if(flash==1)a1=a2=10;
				else if(flash==2)a4=a5=10;
				else if(flash==3)a7=a8=10;
				}
				else if(flash2)
			{
				if(flash2==1)a1=a2=10;
				else if(flash2==2)a4=a5=10;
				else if(flash2==3)a7=a8=10;
				}
				}
		
		Seg7Print(a1,a2,a3,a4,a5,a6,a7,a8);
}		
}


void navi()
{

	tt=RTC_Read();
	if(GetAdcNavAct(enumAdcNavKeyLeft)==enumKeyPress)
	{
	if(locked==0)
	{
		if(flag1==1||flag2==1)
		{
		if(flash>1&&flash!=0)flash--;}
		if(flag3==1)
		{
			if(flash2>1&&flash2!=0)flash2--;
		}
		if(flag4==1)
		{
				if(flash3==2)flash3=1;
		}
		if(flag5==1)
		{
		if(Music_PM >= 60)   Music_PM -=10;
		buf[0]=10,buf[1]=Music_PM;
		Uart1Print(buf,2);
		}
	}
	}		
	else if(GetAdcNavAct(enumAdcNavKeyRight)==enumKeyPress)
	{
	if(locked==0)
	{
		if(flag1==1||flag2==1)
	{	if(flash<3&&flash!=0)flash++;}
		if(flag3==1)
		{		if(flash2<3&&flash2!=0)flash2++;}
		
		if(flag4==1)
		{
				if(flash3==1)flash3=2;
		}
		if(flag5==1)
		{
			if(Music_PM <= 210)  Music_PM +=10;
				buf[0]=10,buf[1]=Music_PM;
		Uart1Print(buf,2);
		}
	}
	}
	
	
	
	
	else if(GetAdcNavAct(enumAdcNavKeyUp)==enumKeyPress)
	{
		if(locked==1)
	{
		tryy++;
		submit=0;
	}
		else
	{
		if(flash==1&&flag1==1)
		{

		set1=tt.year/16*10+tt.year%16;  
//		if((++set1) >=100) set1 =0; 
set1++;
		if(set1>=100)set1=0;
		tt.year=set1/10*16+set1%10;
		test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		}
		if(flash==1&&flag2==1)
		{
	set1=tt.hour/16*10+tt.hour%16;  
//		if((++set1) >=100) set1 =0; 
set1++;
if(set1>=24)set1=0;
		tt.hour=set1/10*16+set1%10;
	//	test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
				
		}
		if(flash==2&&flag1==1)
		{
		set1=tt.month/16*10+tt.month%16;  
//		if((++set1) >=100) set1 =0;

set1++;
		if(set1>=13)set1=1;
		tt.month=set1/10*16+set1%10;
		//test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		
		}
		if(flash==2&&flag2==1)
		{
				set1=tt.minute/16*10+tt.minute%16;  
//		if((++set1) >=100) set1 =0; 
set1++;
if(set1>=60)set1=0;
		tt.minute=set1/10*16+set1%10;

		RTC_Write(tt);
			SetBeep(1000,20);
		}
		if(flash==3&&flag1==1)
		{
	set1=tt.day/16*10+tt.day%16;
	set2=tt.month/16*10+tt.month%16;
	set3=tt.year/16*10+tt.year%16;

		set1++;
		if(set2==1||set2==3||set2==5||set2==7||set2==8||set2==10||set2==12)
		{if(set1>31)set1=1;}
		else if(set2==4||set2==6||set2==9||set2==11)
		{if(set1>30)set1=1;}
		else if(set2==2)
		{
				if(set3%4==0)
				{
					if(set1>29)set1=1;
				}
				else 
				{
					if(set1>28)set1=1;
				}
		}
		tt.day=set1/10*16+set1%10;
	//	test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		}
		if(flash==3&&flag2==2)
		{
		set1=tt.second/16*10+tt.second%16;  
//		if((++set1) >=100) set1 =0; 
set1++;
		tt.year=set1/10*16+set1%10;
		test=tt.second;
		RTC_Write(tt);
			SetBeep(1000,20);
		}	
//计时器
			if(flag3==1&&flash2==3)
			{
				m3++;
				if(m3>=10)m3-=10;
			}
			if(flag3==1&&flash2==2)
			{
				m2++;
				if(m2>60)m2-=60;
				}
				if(flag3==1&&flash2==1)
				{
					m1++;
					if(m1>=100)m1-=100;
				}	
				
				
//密码
			if(flag4==1&&flash3==2)
			{
				p2++;
				if(p2>=10)p2-=10;
			}
			if(flag4==1&&flash3==1)
			{
					p1++;
					if(p1>=10)p1-=10;
			}
			
			if(flag5==1)
			{	
				if(Music_tone < 0xFF) Music_tone++;
			}
}
}
	else if(GetAdcNavAct(enumAdcNavKeyDown)==enumKeyPress)
	{
		if(locked==1)
	{
		tryy--;
		submit=0;
	}
		else 
	{
		if(flash==1&&flag1==1)
		{
		
	set1=tt.year/16*10+tt.year%16;  
//		if((++set1) >=100) set1 =0; 
if(set1==0)set1=100;
set1--;

		tt.year=set1/10*16+set1%10;
		test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		}
		if(flash==1&&flag2==1)
		{
	set1=tt.hour/16*10+tt.hour%16;  
//		if((++set1) >=100) set1 =0; 
			if(set1==0)set1=24;
set1--;
		tt.hour=set1/10*16+set1%10;
	//	test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
				
		}
		if(flash==2&&flag1==1)
		{
		set1=tt.month/16*10+tt.month%16;  
//		if((++set1) >=100) set1 =0; 
set1--;
	if(set1<=0)set1=12;
		tt.month=set1/10*16+set1%10;
		//test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		
		}
		if(flash==2&&flag2==1)
		{
				set1=tt.minute/16*10+tt.minute%16;  
//		if((++set1) >=100) set1 =0;
				if(set1==0)set1=60;
			set1--;
		tt.minute=set1/10*16+set1%10;
	//	test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		}
			if(flash==3&&flag1==1)
		{
	set1=tt.day/16*10+tt.day%16; 
	set2=tt.month/16*10+tt.month%16;
	set3=tt.year/16*10+tt.year%16;	
//		if((++set1) >=100) set1 =0; 
     set1--;
	if(set2==1||set2==3||set2==5||set2==7||set2==8||set2==10||set2==12)
		{if(set1==0)set1=31;}
		else if(set2==4||set2==6||set2==9||set2==11)
		{if(set1==0)set1=30;}
		else if(set2==2)
		{
				if(set3%4==0)
				{
					if(set1==0)set1=29;
				}
				else 
				{
					if(set1==0)set1=28;
				}
		}		 
		tt.day=set1/10*16+set1%10;
	//	test=tt.year;
		RTC_Write(tt);
			SetBeep(1000,20);
		}
		if(flash==3&&flag2==2)
		{
			set1=tt.second/16*10+tt.second%16;
			if(--set1<0)set1=59;
			tt.second=set1/10*16+set1&10;
		}		
		
//计时器		
		if(flash2==3&&flag3==1)
		{
			if(m3==0)m3=10;
			m3--;
		}
		
		if(flash2==2&&flag3==1)
		{
				if(m2==0)m2=61;
				m2--;
		}
		if(flash2==2&&flag3==1)
		{
			if(m1==0)m1=100;
			m1--;
			}
//密码
			if(flag4==1&&flash3==2)
			{
				
				if(p2==0)p2+=10;
				p2--;
			}
			if(flag4==1&&flash3==1)
			{
					
					if(p1==0)p1+=10;
					p1--;
			}
			if(flag5==1)
			{	
				if(Music_tone > 0xF9) Music_tone--;
			}
	}
}
else if(GetAdcNavAct(enumAdcNavKeyCenter)==enumKeyPress)
{
				if(flag2==1||flag1==1)
				{
					
					if(flash==0)flash=3;
					else if(flash!=0)
					{
						if(flag1==1)
						{
							if(flash==3)
							{
								buf[0]=3,buf[1]=set1;
								Uart1Print(buf,2);
							}
							else if(flash==2)
							{
								buf[0]=2,buf[1]=set1;
								Uart1Print(buf,2);
							}
							else if(flash==1)
							{
								buf[0]=1,buf[1]=set1;
								Uart1Print(buf,2);
							}
						}
						else if(flag2==1)
						{
							if(flash==1)
								{
									buf[0]=4,buf[1]=set1;
									Uart1Print(buf,2);
								}
							if(flash==2)
								{
								buf[0]=5,buf[1]=set1;
									Uart1Print(buf,2);
								}
								
						}
						RTC_Write(tt);
						flash=0;
						}
						}
				if(flag3==1)
				{
					if(flash2==0)
					{
					flash2=3;
					ready=0;
				}
					else
					{
					buf[0]=7,buf[1]=m1,buf[2]=m2,buf[3]=m3;
					Uart1Print(buf,4);
					flash2=0;
					ready=1;
					stop=0;
					}
				
				}	
				if(flag4==1)
				{
					if(flash3==0)
					{
							flash3=2;	SetBeep(1000,20);
					}
					else
					{
							flash3=0;
						num=NVM_Write(22,p1*10+p2);
						
										buf[0]=8,buf[1]=p1*10+p2;
				Uart1Print(buf,2);
						
					}
				}
				if(flag5==1)
				{
						if (GetPlayerMode() == enumModePlay){ SetPlayerMode(enumModePause);
					
						}       
													else 
														{ if (GetPlayerMode() == enumModeStop) SetMusic(Music_PM, Music_tone, &song, sizeof(song), enumMscDrvSeg7);
															SetPlayerMode(enumModePlay);
																buf[0]=9;
																Uart1Print(buf,1);
															xx=0;
														}	
				}
				if(locked==1)
				{
					buf[0]=12,buf[1]=tryy;Uart1Print(buf,2);
					if(NVM_Read(22)==tryy){buf[0]=13;Uart1Print(buf,1);locked=0;}
				}
				
}




}


















int main(){
	DisplayerInit();
	KeyInit(); 	
	AdcInit(ADCincEXT);
	DS1302Init(tt);
	SetDisplayerArea(0,7);
	BeepInit();
 MusicPlayerInit();
 
 Uart1Init(2400);
 
     Music_PM=90;
		Music_tone=0xFC;
 
	SetEventCallBack(enumEventSys100mS,care_100msting);
	SetEventCallBack(enumEventKey,care);
	
	SetEventCallBack(enumEventNav,navi);

	
	MySTC_Init();
	while(1)
		MySTC_OS();
}
