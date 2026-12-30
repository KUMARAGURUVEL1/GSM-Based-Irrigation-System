#define LCD_d    0x0f<<2 //p0.2 to p0.5 as LCD data
#define RS       1<<6    //p0.6 as Register select for LCD
#define E        1<<7    //p0.7 as Enable for LCD
  
void LCD_COMMAND(unsigned char cmd)
{
	unsigned char cd = 0;
	cd = (cmd & 0xf0)>>4;
	IOCLR0=LCD_d;        //clear previous value in that pins
	IOSET0=cd<<2;	     //assign command byte MS nibble to data pins
	IOCLR0=RS;	         // Rs=0
	IOSET0=E;	         //E=1
	delay_ms(2);         //2 milli sec delay
	IOCLR0=E;	         //E=0

	cd = (cmd & 0x0f);
	IOCLR0=LCD_d;        //clear previous value in that pins
	IOSET0=cd<<2;	     // assign command byte LS nibble to data pins
	IOSET0=E;	         //E=1
	delay_ms(2);         //2 milli sec delay
	IOCLR0=E;	         //E=0
}

void LCD_DATA(unsigned char dat)
{
	unsigned char da = 0;
	da = (dat & 0xf0)>>4; //extracting upper nibble
	IOCLR0=LCD_d;         //clear previous value in that pins
	IOSET0=da<<2;         //assign command byte MS nibble to data pins
	IOSET0=RS;	          // Rs=1
	IOSET0=E;	          //E=1
	delay_ms(2);          // 2 milli sec delay
	IOCLR0=E;	          //E=0

	da = (dat & 0x0f);	  //extracting lower nibble
	IOCLR0=LCD_d;         //clear previous value in that pins
	IOSET0=da<<2;         //assign command byte LS nibble to data pins
	IOSET0=E;	          //E=1
	delay_ms(2);          // 2 milli sec delay
	IOCLR0=E;	          //E=0
}

void LCD_INIT(void)
{
	IODIR0 |= LCD_d|RS|E;
	LCD_COMMAND(0X01);    // clear the screen
	LCD_COMMAND(0X02);    // return cursor to home position
	LCD_COMMAND(0X0C);    //cursor OFF display ON 
	LCD_COMMAND(0X28);    //4 bit interface mode with both lines
}

void LCD_STRING(unsigned char *s)
{
	while(*s)
	{
		LCD_DATA(*s++);   //printing string character by character using pointer variable
	}
}

void LCD_BIG_STRING(unsigned char *s)
{
	char pos=0;
	while(*s)
	{
		LCD_DATA(*s++);   //printing string character by character using pointer variable
		pos++;
		if(pos==16)
		{
			LCD_COMMAND(0xc0);//next line address
		}
	}
}

