//Emergency traffic Signal System using EINT1

#include"header.h"
volatile unsigned int emg_flag=0;

int main(){
	IODIR0|= (red |yellow |green);
	IOSET0= (red |yellow |green);
	eint1_init();
	config_vic_for_eint1();
	uart_init(9600);
	while(1){
		if(emg_flag==0){
			IOCLR0=red;
			IOSET0=yellow|green;
			delay_ms(300);
		}
		if(emg_flag==0){
			IOCLR0=yellow;
			IOSET0=green|red;
			delay_ms(200);
		}
		if(emg_flag==0){
			IOCLR0=green;
			IOSET0=red|yellow;
		 delay_ms(300);
		}
		if(emg_flag==1){
			IOCLR0=red;
			IOSET0=green | yellow;
			uart_tx_string("Emergency: RED ON\r\n");
			while(emg_flag==1);    
		}else if(emg_flag>=2){
			emg_flag=0;
			uart_tx_string("Resumed: Normal Sequence\r\n");
		}
	}
}

void eint1_handler(void)__irq{
	emg_flag++;
	EXTINT=1<<1;
	VICVectAddr=0;
}
