#include<LPC21XX.H>

void delay_s(int sec) 
{
	T0PR=15000000-1;
	T0TCR=0X01;
	while(T0TC<sec);
	T0TCR=0X3;
	T0TCR=0X00;
}

void delay_ms(int msec)
{
	T0PR=15000-1;
	T0TCR=0X01;
	while(T0TC<msec);
	T0TCR=0X3;
	T0TCR=0X00;
}
