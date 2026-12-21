//password verification system using uart EINT0
#include"header.h"

volatile unsigned int pass_flag=0; 

void eint0_handler(void)__irq{
	pass_flag=1;
	EXTINT=(1<<0);
	VICVectAddr=0;
}

int main(){
	char s[50];
	IODIR0=red|green;
	uart_init(9600);
	eint0_init();
	config_vic_for_eint0();
	
	while(1){
		if(pass_flag==1){
		uart_tx_string("enter the password\r\n");
		uart_rx_string(s);
		if(strcmp(s,"1234")==0){
			uart_tx_string("Access Granted\r\n");
			IOCLR0=green;
			IOSET0=red;
			pass_flag=0;
		}else{
			uart_tx_string("Access Denied\r\n");
			IOCLR0=red;
			IOSET0=green;
		}
		}
	}
}
	
