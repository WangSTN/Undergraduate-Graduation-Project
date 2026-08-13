/*===================================================
//	Main function inchude the file of "*.h"
//	To reiterate external variable use "extern"
//	To reiterate external array use "static"
===================================================*/
#ifndef __LCD_H_
#define __LCD_H_

#include <reg52.h>
#include <math.h>
#include <stdio.h>
#include <intrins.h>

//---重定义关键词---//
#define uchar unsigned char 
#define uint  unsigned int


/**********************************
PIN口定义
**********************************/
#define LCD1602_DATAPINS P0
sbit LCD1602_E=P2^5;
sbit LCD1602_RW=P2^6;
sbit LCD1602_RS=P2^7;


/**********************************
函数声明
**********************************/
void LCD_DELAY_1MS(uint c);   	/*在51单片机12MHZ时钟下的延时函数  误差 0us*/
void LCD_WRITE_COM(uchar com);	/*LCD1602写入8位命令子函数*/
void LCD_WRITE_DATA(uchar dat);	/*LCD1602写入8位数据子函数*/	
void LCD_INIT();				/*LCD1602初始化子程序*/							  


#endif




