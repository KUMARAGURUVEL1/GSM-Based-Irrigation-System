#include<LPC21XX.H>
#include<string.h>
#include "delay.h"
#include "LCD_funs.h"
#include "UART.c"
#include "GSM.c"
#define MOT_ON   1<<8  //p0.8 set for motor on clockwise
#define LED_G    1<<9  //p0.9 for green LED
#define LED_R    1<<10 //p0.10 for red LED
#define BUZZ     1<<11 //p0.11 as buzzer 
#define MOI_SEN  12    //p0.12 as moisture sensor
