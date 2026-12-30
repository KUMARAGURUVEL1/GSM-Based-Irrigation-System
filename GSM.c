void GSM_INIT(void)
{
	UART0_STRING("AT+CMGF=1\r\n");                 //enter text mode
	delay_s(1);
	UART0_STRING("AT+CNMI=2,2,0,0,0\r\n");         //forward new text to uart
	delay_s(1);
}

void GSM_send(unsigned char flag)
{
	UART0_STRING("AT+CMGF=1\r\n");                  //entering text mode
	delay_s(1);
	UART0_STRING("AT+CMGS=\"+91XXXXXXXXXX\"\r\n");	//indicating the number that has to recieve msg
	delay_s(1);
	if(flag == 0)									//sending status of soil and pump 
	UART0_STRING("SOIL WET PUMP OFF");				//corresponding to flag status
	else
	UART0_STRING("SOIL DRY PUMP ON");
	delay_s(1);
	UART0_TX(26);									//end it by ctrl+z sennding it's ascii value
	delay_s(1);
}
