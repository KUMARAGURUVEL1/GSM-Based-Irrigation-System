void UART0_CONFIG()
{
	PINSEL0 |= 0x05;  //P0.0 as Txd and p0.1 as Rxd
	U0LCR = 0X83;     //setting 8N1 formate frame
	U0DLL =	97;       //setting baud rate 9600	at upper nibble of Divisor Lach Register
	U0DLM = 0;        //lower nibble value is 0
	U0LCR = 0X03;     //OFF DLAB Bit to access U0THR & U0RBR
}


void UART0_TX(unsigned char txbyte)
{
	while(((U0LSR>>5)&1)==0);  // wait until thre becomes empty
	U0THR = txbyte;            //writing data into THR register

}

unsigned char UART0_RX(void)
{
	while((U0LSR&1)==0);  //wait until RDR is empty
	return U0RBR;         //returning recieved value
}

void UART0_STRING(unsigned char *s)
{
	while(*s)
	UART0_TX(*s++);
}
