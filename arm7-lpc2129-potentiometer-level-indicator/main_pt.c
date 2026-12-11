//temperature alert system
//main

#include"header_pt.h"


int main(){
	int temp;
	float vtg;
	
	IODIR0 |= led1 | led2 | led3;
	
	uart_init(9600);
	adc_init();
	while(1){
		temp=adc_read(2);
		uart_tx_string("ADC value:");
		uart_tx_integer(temp);
		uart_tx_string("\r\nBinary:");
		uart_tx_bin(temp);
		uart_tx_string("\r\n");
		vtg=(temp*3.3)/1023;
		uart_tx_string("voltage value:");
		uart_tx_float(vtg);
		uart_tx_string("\r\n");
		if(vtg==0){
			IOSET0=led1|led2|led3;
		}else if(vtg<=0.9 && vtg>0){
			IOCLR0=led1;
			IOSET0=led2|led3;
		}else if(vtg<=2.3 && vtg>=0.9){
			IOCLR0=led1 | led2;
			IOSET0=led3;
		}else if(vtg<=3.3 && vtg>=2.3){
			IOCLR0=led1|led2|led3;
		}
		delay_ms(200);
	}
	
}