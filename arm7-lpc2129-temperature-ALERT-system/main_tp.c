//temperature alert system
//main

#include"header_tp.h"

int main(){
	int i;
	u16 sum=0,tempr=0;
	float vtg;
	IODIR0 |= red | green | buzzer;
	IOSET0 = red | green;
	IOCLR0 = buzzer;
	uart_init(9600);
	adc_init();
	while(1){
		sum=0;
		for(i=0;i<20;i++){
			sum+=adc_read(2);
		}
		sum=sum/20;
		vtg=(sum*3.3)/1023;
		tempr=(vtg-0.5)*100;//for MCP9700
		//tempr=(vtg*100);//for LM35
		if(tempr>45){
			uart_tx_string("TEMPERATURE:");
			uart_tx_integer(tempr);
			uart_tx_string("'C\r\n");
			uart_tx_string("status:HIGH TEMPERATURE\n\r");
			IOSET0=green|buzzer;
			IOCLR0=red;
		}
		uart_tx_string("TEMPERATURE:");
			uart_tx_integer(tempr);
			uart_tx_string("'C\r\n");
			uart_tx_string("status:NORMAL TEMPERATURE\n\r");
			IOCLR0=green|buzzer;
			IOSET0=red;
		delay_ms(200);
	}
	
}