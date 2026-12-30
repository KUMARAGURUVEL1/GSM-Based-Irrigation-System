#include "header.h"
unsigned char motor_flag=0; 		    //to see the status of motor
void EINT0_CONFIG(void);
void UART0_INT_CONFIG(void);
void EINT0_ISR(void) __irq
{
	EXTINT = 1<<0;                      //clear EINT0 interrupt flag

	/*Special code*/
	motor_flag=1;
	IOSET0 |= MOT_ON;                   //Motor on(clockwise)

	VICVectAddr = 0;                    //indicating the end of ISR
}

int main()
{
	char stat[10];                       //to store	the recieved string from GSM
	unsigned char i;                    //for indexing stat array
	unsigned char rxbytes;              //to recieve data byte by byte from RBR
	IODIR0  |= MOT_ON|LED_G|LED_R|BUZZ; //setting p0.2, P0.132, P0.14, p0.15, P0.17 as GPO
	IOSET0 |= BUZZ;	                    //initially buzzer OFF
	UART0_CONFIG();
	EINT0_CONFIG();
	LCD_INIT();
	LCD_COMMAND(0X80);
	LCD_BIG_STRING("GSM BASED SMART IRRIGATION SYS");
	delay_s(1);                         //display project title for 2 sec
	GSM_INIT();
	LCD_COMMAND(0x01);                  
	LCD_COMMAND(0x80);
	LCD_STRING("SOIL STAT:");
	LCD_COMMAND(0xC0);
	LCD_STRING("PUMP STAT:");
	if(((IOPIN0>>MOI_SEN)&1)==0)
	{
		IOSET0 = LED_G;
		LCD_COMMAND(0x8A);
		LCD_STRING("WET");
		LCD_COMMAND(0xCA);
		LCD_STRING("OFF");
	}
	else
	{
		IOSET0 = LED_R;
		LCD_COMMAND(0x8A);
		LCD_STRING("DRY");
		LCD_COMMAND(0xCA);
		LCD_STRING("ON ");
	}

	while(1)
	{
		if((U0LSR&1)==1)               //checking if any data recieved at UART Rx
		{
			for(i=0;i<10;i++)
			{
				rxbytes = UART0_RX();
				if(rxbytes == '*')     //in *STATUS# skip *
				{
					i=0;
					continue;
				}
				if(rxbytes == '#')     //end of string so add '\0' and exit
				{ 
					stat[i] = '\0';
					break;
				}
				stat[i] = rxbytes;	
			}
			if(strcmp(stat,"STATUS")==0) 
			GSM_send(motor_flag);      //sending pump and soil status						
		}

		if(motor_flag == 0)
		{
			if(((IOPIN0>>MOI_SEN)&1)==1)
			{
				IOCLR0 = BUZZ;
				motor_flag = 1;
				IOCLR0 = LED_G;
				IOSET0 = LED_R;
				LCD_COMMAND(0x8A);
				LCD_STRING("DRY");
				LCD_COMMAND(0xCA);
				LCD_STRING("ON ");
				IOSET0 = MOT_ON;       //Motor ON
				GSM_send(motor_flag);   //sending status through GSM	
			}
		}
		else if(motor_flag==1)
		{
			while(((IOPIN0>>MOI_SEN)&1)==1);// delay to flow water
			IOSET0 = BUZZ;
			motor_flag = 0;
			IOCLR0 = MOT_ON;           //Motor OFF
			IOCLR0 = LED_R;
			IOSET0 = LED_G;
			LCD_COMMAND(0x8A);
			LCD_STRING("WET");
			LCD_COMMAND(0xCA);
			LCD_STRING("OFF");
			GSM_send(motor_flag);      //sending status through GSM
		}
		
	}	 	
}

void EINT0_CONFIG(void)
{
	PINSEL1 |= 1<<0;                  //P0.16 as EINT0
	VICIntSelect = 0;                 //selecting all interrupts as IRQ
	/*enabling slot-0 for EINT0 in vectored IRQ block*/
	VICVectCntl0 = (1<<5)|14;
	VICVectAddr0 = (unsigned long)EINT0_ISR;
	/************************************************/
	EXTMODE = 0x0;                    //level sensitive
	EXTPOLAR = 0x0;                   //low level
	VICIntEnable = 1<<14; 
}
