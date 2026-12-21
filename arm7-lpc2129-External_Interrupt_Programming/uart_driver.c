//uart driver
#include"header.h"

void uart_init(unsigned int baud){
	unsigned int result=0,pclk;
	if(VPBDIV==0)
		pclk=15000000;
	else if(VPBDIV==1)
		pclk=60000000;
	else if(VPBDIV==2)
		pclk=30000000;
	
	result=pclk/(16*baud);
	
	PINSEL0 |= 0x05;
	U0LCR=0x83;
	U0DLL=(result&0xff);
	U0DLM=(result>>8)&0xff;
	U0LCR=0x03;
}

#define THRE ((U0LSR>>5)&1)
void uart_tx(unsigned char ch){
	U0THR=ch;
	while(THRE==0);
}
void uart_tx_string(char *s){
	while(*s){
		uart_tx(*s);
		s++;
	}
}
void uart_tx_binary(unsigned int num){
	for(int i=3;i>=0;i--){
		uart_tx(((num>>i)&1)+'0');
	}
}

void uart_tx_float(float num){
	char buf[20];
	sprintf(buf,"%f",num);
	uart_tx_string(buf);
}

#define RDR ((U0LSR)&1)
char uart_rx(){
	while(RDR==0);
	return U0RBR;
}

char *uart_rx_string(char *s){
	int i=0;
	while(1){
		while(RDR==0);
		if(U0RBR=='\r'){
			s[i]='\0';
			return s;
		}else{
			s[i++]=U0RBR;
			uart_tx(U0RBR);
		}
		
	}
	
}