#include<lpc21xx.h>
#include"support.c"
void delay(int);
void main(){
	
	int i,j;
	start();
	title();
	while(1){

	pass();
		
	while(((IOPIN0>>12)&1)==1);     //while(((IOPIN0>>12)&1)==0);
	IOCLR0|=1<<14; 		//IOSET0|=1<<14;
		
	train();
		
	IOSET0=1<<15;
	IOCLR0=1<<16;
	delay(5000);
	IOCLR0=1<<15;
	IOCLR0=1<<16;
		
	sms("AT\r\n");
		delay(30);
	sms("ATEO\r\n");
		delay(30);
	sms("AT+CMGF=1\r\n");
		delay(30);
	sms("AT+CMGS=\"+918825618838\"\r\n");
		delay(30);
	sms("TRAIN CROSSING GATE CLOSED");
	while(((U0LSR>>5)&1)==0);
	U0THR=0x1a;
	
	while(((IOPIN0>>13)&1)==1);     //while(((IOPIN0>>13)&1)==0);
	IOSET0|=1<<14;                  //IOCLR0|=1<<14;
	
	notrain();
	
	IOSET0=1<<16;
	IOCLR0=1<<15;
	delay(5000);
	IOCLR0=1<<16;
	IOCLR0=1<<15;
	
	sms("AT\r\n");
		delay(30);
	sms("ATEO\r\n");
		delay(30);
	sms("AT+CMGF=1\r\n");
		delay(30);
	sms("AT+CMGS=\"+918825618838\"\r\n");
		delay(30);
	sms("TRAIN PASSED GATE OPEN");
	while(((U0LSR>>5)&1)==0);
	U0THR=0x1a;
	
	for(i=0;i<500;i++)
		for(j=0;j<500;j++);
	}
}


