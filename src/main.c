/*===================================================
//	Main function inchude the file of "*.h"
//	To reiterate external variable use "extern"
//	To reiterate external array use "static"
===================================================*/
#include <reg52.h>
#include <math.h>
#include <stdio.h>
#include <intrins.h>

#include "delay.h"
#include "LCD1602.h"

#define UCHAR	unsigned char
#define UINT	unsigned int
#define ULONG	unsigned long


//======================================================================
/*	I/O port definition */
//======================================================================
sbit ADC0832_CLK=P1^1;	//ADC0832的IO口定义
sbit ADC0832_DIO=P1^2;
sbit ADC0832_CS =P1^0;

sbit KEY_AUTO =P3^2;	//自动模式按键的IO口定义
sbit KEY_AADD =P3^3;	//自动阀值加按键的IO口定义
sbit KEY_AACC =P3^4;	//自动阀值减按键的IO口定义
sbit KEY_HAND =P3^5;	//手动模式按键的IO口定义
sbit KEY_HADD =P3^6;	//手动亮度加按键的IO口定义
sbit KEY_HACC =P3^7;	//手动亮度减按键的IO口定义
sbit KEY_OPEN =P2^0;	//开灯按键的IO口定义
sbit KEY_CLOSE=P2^1;	//关灯按键的IO口定义

sbit FMQ=P2^3;	//蜂鸣器的IO口定义
sbit LED=P2^2;	//LED灯板的IO口定义

sbit Trig=P1^3;		//超声波的发射引脚的IO口定义
sbit Echo=P1^4;		//超声波的接收引脚的IO口定义


//======================================================================
/*	Variable definition */
//======================================================================
UCHAR JDE_WORK=0;	//用于工作开始判断保存变量定义
UCHAR JDE_MODE=0;	//用于模式切换判断保存变量定义

ULONG DAT_TIME=0;	//用于超声波发射和接收时间间隔			保存变量定义
ULONG DAT_CSB=0;	//用于超声波测量的距离【单位：0.1CM】	保存变量定义
bit   flag=0;		//用于测量成功标志位					保存变量定义

ULONG DAT_LIGHT=0;		//用于光照强度保存变量定义
ULONG SET_LIGHT=5000;	//用于光照强度的阀值保存变量定义
UCHAR OUT_LIGHT=0;		//用于光照强度的PWM自动调节保存变量定义
UCHAR DAT_ZKB=50;		//用于占空比保存变量定义
UCHAR DAT_CYCLE=100;	//用于周期保存变量定义
UCHAR CNT_TIME=0;		//用于周期时间计数变量定义



//======================================================================
/*	Function declaration */
//======================================================================
//读取ADC的CH通道电压值
unsigned char ADC0832_Read(unsigned char ch)	
{
	unsigned char i;
	unsigned char ADC_buff=0;
	unsigned char temp=0;
	
	ADC0832_CS =1;
	ADC0832_DIO =1;				/*启动位*/
	ADC0832_CLK=0;
	ADC0832_CS =0;
	_nop_();
	
	ADC0832_CLK=1;
	_nop_();
	ADC0832_CLK=0;
	ADC0832_DIO =1; 			/*送 SGL/DIF 位 */
	_nop_();
	
	ADC0832_CLK=1;
	_nop_();
	ADC0832_CLK=0;
	
	if(ch==0){ADC0832_DIO=0;}	/*送转换通道值*/
	     else{ADC0832_DIO=1;}
	
	ADC0832_CLK=1;
	_nop_();
	ADC0832_CLK=0;
	_nop_();
	ADC0832_DIO=1; 				/*释放DIO端口，转由ADC控制*/
	_nop_();
	ADC0832_CLK=1;
	_nop_();
	
	for(i=0;i<8;i++)			/*准备读取8位数据*/
	{
		_nop_();
		ADC0832_CLK=0;
		_nop_();_nop_();
		ADC_buff=ADC_buff<<1;
		
		if(ADC0832_DIO==1){ADC_buff=ADC_buff+1;}	/*读取数据*/
		ADC0832_CLK=1;
	}
	
	for(i=0;i<8;i++)
	{
		temp=temp>>1;
		if(ADC0832_DIO==1){temp=temp|0x80;}			/*读取校验数据*/
		
		ADC0832_CLK=1; _nop_();
		ADC0832_CLK=0; _nop_();
	}
	ADC0832_CS=1;
	ADC0832_CLK=1;
	
	return ADC_buff; 								/*返回转换值*/
}

//超声波实测距离计算
void Conut(void)
{
	DAT_TIME=TH0*256+TL0;	//计算超声波发射和接收时间间隔
	TH0=0;					//定时器0重新赋值
	TL0=0;
	
	DAT_CSB=(DAT_TIME*17)/100;	//算出来是0.1CM
	
	if((DAT_CSB>=7000)||flag==1) //超出测量范围显示“-”，最大700.0CM
	{
		flag=0;					 //测量标准位清0
	}
}

//超声波测距启动
void StartModule(void)	//启动模块
{
	Trig=1;				//启动一次模块
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_();
	_nop_(); 
	_nop_(); 
	_nop_(); 
	_nop_();
	Trig=0;
}



/***********************************************************************/
//======================================================================
//	MAIN FUNCTION
//======================================================================
/***********************************************************************/
void main(void)
{
	/*===========================================================
    ===========================================================*/
	//上电，IO口初始化
	P0=P1=P2=P3=0xFF;	//IO口置高电平
	DELAY_MS(500);		//延时
	
    //上电，LCD1602初始化
	LCD_INIT();
	DELAY_MS(500);	//延时,等待液晶稳定
	
	//上电，定时器中断0初始化
	TMOD=0x11;	//设T0为方式1，GATE=1；
	TH0=0;		//晶振：11.0592MHZ
	TL0=0;      //定时时间：65MS
	TR0=0;      //关闭定时器中断0
	ET0=1;  	//允许T0中断
	
	//上电，定时器中断1初始化
	TMOD=0x11;  //设T1为方式1，GATE=1；
    TH1=0xFF;	//定时器赋初值:11.0592MHz
    TL1=0xA4;	//100US 定时时间
    ET1=1;   	//允许定时/计数器1中断
    TR1=1;  	//启动定时/计数器1中断
	EA=1;		//打开总中断
	
	
	/*===========================================================
    ===========================================================*/
	while(1)
	{
		/* 超声波发射和接收 */
		StartModule();	//发射超声波信号
		while(!Echo);	//当RX为零时等待
		TR0=1;			//开启计数
		while(Echo);	//当RX为1计数并等待
		TR0=0;			//关闭计数
		Conut();		//计算
		//DELAY_MS(100);//延时等待一段时间再发射一次超声波
		
		
		/* 距离报警判断 */
		if(DAT_CSB<300){FMQ=~FMQ;}	//测量的距离结果小于30.0CM，打开蜂鸣器报警
		else{FMQ=1;}				//测量的距离结果大于30.0CM，关闭蜂鸣器报警
		
		
		/* 读取关照强度的ADC数据 */
		DAT_LIGHT=ADC0832_Read(0);			//读取关照强度ADC数值
		if(DAT_LIGHT>128){DAT_LIGHT=0;}		//关照强度为0
		else
		{
			DAT_LIGHT=(128-DAT_LIGHT)*100;	//读取关照强度数值，并且计算关照强度
		}
		
		
		/* 液晶显示数据 */
		//液晶LCD1602第1行显示：Dis:000.0CM HAND/AUTO
		LCD_WRITE_COM(0x80); LCD_WRITE_DATA('D');	//D
		LCD_WRITE_COM(0x81); LCD_WRITE_DATA('i');	//i
		LCD_WRITE_COM(0x82); LCD_WRITE_DATA('s');	//s
		LCD_WRITE_COM(0x83); LCD_WRITE_DATA(':');	//:
		
		//测量距离正常
		if(DAT_CSB<2000)
		{
			LCD_WRITE_COM(0x84); LCD_WRITE_DATA(0x30+DAT_CSB%10000/1000);	//0
			LCD_WRITE_COM(0x85); LCD_WRITE_DATA(0x30+DAT_CSB%1000/100);		//0
			LCD_WRITE_COM(0x86); LCD_WRITE_DATA(0x30+DAT_CSB%100/10);		//0
			LCD_WRITE_COM(0x87); LCD_WRITE_DATA('.');						//.
			LCD_WRITE_COM(0x88); LCD_WRITE_DATA(0x30+DAT_CSB%10);			//0
			LCD_WRITE_COM(0x89); LCD_WRITE_DATA('C');						//C
			LCD_WRITE_COM(0x8A); LCD_WRITE_DATA('M');						//M
		}
		//超出测量范围
		else
		{
			LCD_WRITE_COM(0x84); LCD_WRITE_DATA('*');	//*
			LCD_WRITE_COM(0x85); LCD_WRITE_DATA('*');	//*
			LCD_WRITE_COM(0x86); LCD_WRITE_DATA('*');	//*
			LCD_WRITE_COM(0x87); LCD_WRITE_DATA('.');	//.
			LCD_WRITE_COM(0x88); LCD_WRITE_DATA('*');	//*
			LCD_WRITE_COM(0x89); LCD_WRITE_DATA('C');	//C
			LCD_WRITE_COM(0x8A); LCD_WRITE_DATA('M');	//M
		}
		
		//自动模式【AUTO】
		if(JDE_MODE==0)
		{
			LCD_WRITE_COM(0x8B); LCD_WRITE_DATA(0x20);	//NC
			LCD_WRITE_COM(0x8C); LCD_WRITE_DATA('A');	//A
			LCD_WRITE_COM(0x8D); LCD_WRITE_DATA('u');	//u
			LCD_WRITE_COM(0x8E); LCD_WRITE_DATA('t');	//t
			LCD_WRITE_COM(0x8F); LCD_WRITE_DATA('o');	//o
			
			/* 灯光的自动控制输出 */
			if(DAT_LIGHT<SET_LIGHT)
			{
				JDE_WORK=1;									//环境亮度小于设定的阀值，则开灯
				OUT_LIGHT=(UCHAR)(SET_LIGHT-DAT_LIGHT/128);	//自动计算占空比
			}
			else{JDE_WORK=0; LED=1;}						//环境亮度大于设定的阀值，则光灯
		}
		//手动模式【HAND】
		else
		{
			LCD_WRITE_COM(0x8B); LCD_WRITE_DATA(0x20);	//NC
			LCD_WRITE_COM(0x8C); LCD_WRITE_DATA('H');	//H
			LCD_WRITE_COM(0x8D); LCD_WRITE_DATA('a');	//a
			LCD_WRITE_COM(0x8E); LCD_WRITE_DATA('n');	//n
			LCD_WRITE_COM(0x8F); LCD_WRITE_DATA('d');	//d
		}
		
		//液晶LCD1602第2行显示：L:00000lx 
		LCD_WRITE_COM(0xC0); LCD_WRITE_DATA('L');							//L
		LCD_WRITE_COM(0xC1); LCD_WRITE_DATA(':');							//:
		LCD_WRITE_COM(0xC2); LCD_WRITE_DATA(0x30+DAT_LIGHT%100000/10000);	//0
		LCD_WRITE_COM(0xC3); LCD_WRITE_DATA(0x30+DAT_LIGHT%10000/1000);		//0
		LCD_WRITE_COM(0xC4); LCD_WRITE_DATA(0x30+DAT_LIGHT%1000/100);		//0
		LCD_WRITE_COM(0xC5); LCD_WRITE_DATA(0x30+DAT_LIGHT%100/10);			//0
		LCD_WRITE_COM(0xC6); LCD_WRITE_DATA(0x30+DAT_LIGHT%10);				//0
		LCD_WRITE_COM(0xC7); LCD_WRITE_DATA('L');							//L
		LCD_WRITE_COM(0xC8); LCD_WRITE_DATA('x');							//x
		LCD_WRITE_COM(0xC9); LCD_WRITE_DATA(' ');							//NC
		
		//自动模式【显示自动调光阀值】
		if(JDE_MODE==0)
		{
			LCD_WRITE_COM(0xCA); LCD_WRITE_DATA('S');							//S
			LCD_WRITE_COM(0xCB); LCD_WRITE_DATA(0x30+SET_LIGHT%100000/10000);	//0
			LCD_WRITE_COM(0xCC); LCD_WRITE_DATA(0x30+SET_LIGHT%10000/1000);		//0
			LCD_WRITE_COM(0xCD); LCD_WRITE_DATA(0x30+SET_LIGHT%1000/100);		//0
			LCD_WRITE_COM(0xCE); LCD_WRITE_DATA(0x30+SET_LIGHT%100/10);			//0
			LCD_WRITE_COM(0xCF); LCD_WRITE_DATA(0x30+SET_LIGHT%10);				//0
		}
		
		//手动模式【显示手动设置的占空比】
		else
		{
			LCD_WRITE_COM(0xCA); LCD_WRITE_DATA('Z');					//Z
			LCD_WRITE_COM(0xCB); LCD_WRITE_DATA(0x30+DAT_ZKB/100);		//0
			LCD_WRITE_COM(0xCC); LCD_WRITE_DATA(0x30+DAT_ZKB%100/10);	//0
			LCD_WRITE_COM(0xCD); LCD_WRITE_DATA(0x30+DAT_ZKB%10);		//0
			LCD_WRITE_COM(0xCE); LCD_WRITE_DATA('%');					//%
			LCD_WRITE_COM(0xCF); LCD_WRITE_DATA(' ');					//NC
		}
		
		
		/* 自动模式按键检测 */
		if(KEY_AUTO==0)								//按键1次检测
		{
			DELAY_MS(3);							//延时等待
			if(KEY_AUTO==0)							//按键2次检测
			{
				JDE_MODE=0;							//进入自动模式
				//while(KEY_AUTO==0){DELAY_MS(1);}	//等待按键松手
			}
		}
		
		/* 自动阀值加按键检测 */
		if(KEY_AADD==0)		//按键1次检测
		{
			DELAY_MS(3);	//延时等待
			if(KEY_AADD==0)	//按键2次检测
			{
				SET_LIGHT+=100;						 //自动阀值+100
				if(SET_LIGHT>10000){SET_LIGHT=10000;}//最大10000
				while(KEY_AADD==0){DELAY_MS(1);}	 //等待按键松手
			}
		}
		
		/* 自动阀值减按键检测 */
		if(KEY_AACC==0)		//按键1次检测
		{
			DELAY_MS(3);	//延时等待
			if(KEY_AACC==0)	//按键2次检测
			{
				if(SET_LIGHT<200){SET_LIGHT=200;}	 //最小100
				SET_LIGHT-=100;						 //自动阀值-100
				while(KEY_AACC==0){DELAY_MS(1);}	 //等待按键松手
			}
		}
		
		/* 手动模式按键检测 */
		if(KEY_HAND==0)								//按键1次检测
		{
			DELAY_MS(3);							//延时等待
			if(KEY_HAND==0)							//按键2次检测
			{
				JDE_MODE=1;							//进入手动模式
				//while(KEY_HAND==0){DELAY_MS(1);}	//等待按键松手
			}
		}
		
		/* 手动亮度加按键检测 */
		if(KEY_HADD==0)		//按键1次检测
		{
			DELAY_MS(3);	//延时等待
			if(KEY_HADD==0)	//按键2次检测
			{
				DAT_ZKB++;						 	//亮度值+1
				if(DAT_ZKB>100){DAT_ZKB=100;}		//最大100
				while(KEY_HADD==0){DELAY_MS(1);}	//等待按键松手
			}
		}
		
		/* 手动亮度减按键检测 */
		if(KEY_HACC==0)		//按键1次检测
		{
			DELAY_MS(3);	//延时等待
			if(KEY_HACC==0)	//按键2次检测
			{
				if(DAT_ZKB<1){DAT_ZKB=1;}		 	//最小0
				DAT_ZKB--;						 	//亮度值-1
				while(KEY_HACC==0){DELAY_MS(1);}	//等待按键松手
			}
		}
		
		/* 开灯按键检测 */
		if(KEY_OPEN==0)								//按键1次检测
		{
			DELAY_MS(3);							//延时等待
			if(KEY_OPEN==0)							//按键2次检测
			{
				LED=1;								//LED灯关闭
				JDE_WORK=1;							//开灯
				//while(KEY_OPEN==0){DELAY_MS(1);}	//等待按键松手
			}
		}
		
		/* 关灯按键检测 */
		if(KEY_CLOSE==0)							//按键1次检测
		{
			DELAY_MS(3);							//延时等待
			if(KEY_CLOSE==0)						//按键2次检测
			{
				LED=1;								//LED灯关闭
				JDE_WORK=0;							//关灯
				//while(KEY_CLOSE==0){DELAY_MS(1);}	//等待按键松手
			}
		}
	}
}



/***********************************************************************/
//======================================================================
//	INNER INTERRUPT: TIMER0
//======================================================================
/***********************************************************************/
void TIMER0(void) interrupt 1
{
	//T0中断用来计数器溢出,超过测距范围
    flag=1;	//中断溢出标志
}



/***********************************************************************/
//======================================================================
//	INNER INTERRUPT: TIMER0
//======================================================================
/***********************************************************************/
void TIMER1(void) interrupt 3
{
	/*=====定时器1重新赋值=====*/
	TH1=0xFF;	//定时器赋初值:11.0592MHz
    TL1=0xA4;	//100US 定时时间
	
	
	/*=====【手动模式】=====*/
	if(JDE_MODE==1)
	{
		/* 进行PWM调光 */
		CNT_TIME++;					//计数+1
		CNT_TIME%=DAT_CYCLE;		//计数周期为100
		if(CNT_TIME<(DAT_ZKB+1))	//PWM调光
		{
			if(JDE_WORK){LED =0;}	//LED灯开启
		}
		else{LED=1;}				//LED灯关闭
	}
	
	
	/*=====【自动模式】=====*/
	else
	{
		/* 进行PWM调光 */
		CNT_TIME++;					//计数+1
		CNT_TIME%=DAT_CYCLE;		//计数周期为100
		if(CNT_TIME<(100+1))		//PWM调光
		{
			if(JDE_WORK){LED =0;}	//LED灯开启
		}
		else{LED=1;}				//LED灯关闭
	}
}




