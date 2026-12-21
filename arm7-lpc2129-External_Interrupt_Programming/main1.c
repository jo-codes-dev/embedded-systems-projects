//Emergency Alert System Using EINT1
#include"header.h"

volatile unsigned int flag=0;

int main(){
	//initializing the output pins
	IODIR0= led1|buzzer;
	IOSET0=led1;
	IOCLR0=buzzer;
	eint1_init();
	config_vic_for_eint1();
	while(1){
		if(flag==1){
			IOCLR0=led1;
			IOSET0=buzzer;
			flag=0;
		}
	}
}

void eint1_handler(void)__irq{
	flag++;
	EXTINT=(1<<1);
	VICVectAddr=0;
}
