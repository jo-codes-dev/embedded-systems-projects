//Binary Pattern Display Using EINT1 
#include"header.h"

volatile unsigned int flag=0,count=0;;

int main(){
	//initializing the output pins
	IODIR0=led1|led2|led3|buzzer;
	IOSET0=led1|led2|led3;
	IOCLR0=buzzer;
	eint1_init();
	config_vic_for_eint1();
	uart_init(9600);
	while(1){
		if(flag==1){
			flag=0;
			IOSET0=led1|led2|led3;
			IOCLR0=(count<<17);
			uart_tx_string("binary:");
			uart_tx_binary(count);
			uart_tx_string("\r\n");
			if(count==7)count=0;
		}
	}
}
void eint1_handler(void)__irq{
	flag=1;
	count++;
	EXTINT=(1<<1);
	VICVectAddr=0;
}
