void lcd(unsigned char c,unsigned char d );	
void delay(int n){
	
	T0PR=15000-1;
	T0TCR=1;			 
	while(T0TC<n);
	T0TCR=3;                      
	T0TCR=0;
}
	int i;
	unsigned char s[]="RAIL GUARD:INTELLIGENT GSM BASED AUTOMATIC RAILWAY GATE SYSTEM.";
	unsigned char p[]="NO TRAIN CROSS THE ROAD";
	unsigned char t[]="TRAIN CROSSING GATE CLOSED";
	unsigned char o[]="TRAIN PASSED GATE OPEN";
	unsigned char* pt;
	
void start(){
	
	PINSEL0|=0x5;
	//IODIR0=(7<<14);
	//IOSET0=(7<<14);
	
	IODIR0=(3<<10)|(0xff<<2)|(7<<14);
	IOSET0=(3<<10)|(0xff<<2)|(7<<14);
	IOCLR0=(3<<10)|(0xff<<2)|(3<<15);
	
	lcd(0x0e,0);
	lcd(0x0c,0);
	lcd(0x38,0);
	lcd(0x80,0);
	
	U0LCR=0x83;
	U0DLL=97;
	U0DLM=0;
	U0LCR=0x03;
}

void title(){
	
	pt=s;
	while(i++<=40)
		lcd(*pt++,1);
	i=1;
	while(i++<=40){
		lcd(0x18,0);
		delay(300);
		}
	
	pt=pt-8;
	i=1;
	lcd(0x01,0);
	lcd(0x80,0);
	while(i++<=30)
		lcd(*pt++,1);
	i=1;

	while(i++<=30){
		lcd(0x18,0); 
		delay(300);
		}
}
	
void pass(){
	i=1;
	pt=p;
	lcd(0x01,0);
	lcd(0x80,0);
	
	while(i++<=9)
		lcd(*pt++,1);
	lcd(0xc0,0);
	
	i=1;
	while(i++<=14)
		lcd(*pt++,1);
}

void train(){
	i=1;
	pt=t;
	lcd(0x01,0);
	lcd(0x80,0);
	
	while(i++<=15)
		lcd(*pt++,1);
	lcd(0xc0,0);
	
	i=1;
	while(i++<=11)
		lcd(*pt++,1);
}

void notrain(){
	i=1;
	pt=o;
	lcd(0x01,0);
	lcd(0x80,0);
	
	while(i++<=13)
		lcd(*pt++,1);
	lcd(0xc0,0);
	
	i=1;
	while(i++<=9)
		lcd(*pt++,1);
}
	
void lcd(unsigned char c,unsigned char d ){
	
	int i,j;
	if(d==1)
		IOSET0=1<<10;
	IOSET0=c<<2;
	IOSET0=1<<11;
	for(i=0;i<500;i++)
	for(j=0;j<500;j++);
	IOCLR0=1<<11;
	IOCLR0=(3<<10)|(0xff<<2);
	
}

void sms(char* pt){
	
	while(*pt){
	while(((U0LSR>>5)&1)==0);
	U0THR=*pt++;
	}
}

	