/*===================================================
//	Main function inchude the file of "*.h"
//	To reiterate external variable use "extern"
//	To reiterate external array use "static"
===================================================*/
#ifndef _DELAY_H_ 
#define _DELAY_H_   

#include <reg52.h>
#include <math.h>
#include <stdio.h>
#include <intrins.h>

#define UCHAR	unsigned char
#define UINT	unsigned int
#define ULONG	unsigned long 


void DELAY_NOP(UINT i);
void DELAY_MS(UINT i);
void DELAY_US(UINT i);


#endif




