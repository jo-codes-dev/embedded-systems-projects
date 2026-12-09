
//drivers
#include"header_bt.h"

void delay_ms(u32 ms){
	T0PR=15000-1;
	T0PC=0;
	T0TC=0;
	T0TCR=0x01;
	while(T0TC<ms);
	T0TCR=0;
}
void uart_init(u32 baud){
	u32 result=0,pclk=0;
	if(VPBDIV==0)
		pclk=15000000;
	else if(VPBDIV==1)
		pclk=60000000;
	else if(VPBDIV==2)
		pclk=30000000;
	
	result=pclk/(16*baud);
	
	PINSEL0=0x05;
	U0LCR=0x83;
	U0DLL=(result&0xff);
	U0DLM=((result>>8)&0xff);
	U0LCR=0x03;
}
//uart tx
#define THRE ((U0LSR>>5)&1)
void uart_tx(s8 data){
	U0THR=data;
	while(THRE==0);
}
void uart_tx_string(s8 *s){
	while(*s){
		uart_tx(*s);
		s++;
	}
}
//uart rx
#define RDR ((U0LSR>>0)&1)
s8 uart_rx(){
	while(RDR==0){
		if(check_mode_switch()){
			return -1;
		}
	}
	return U0RBR;
}
