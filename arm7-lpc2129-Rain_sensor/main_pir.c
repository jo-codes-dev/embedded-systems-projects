//Automatic Rain Alert System
//FC-37  /  YL-83
//main

#include"header.h"
#define R_sense ((IOPIN0>>5)&1)		//PIR give the digital input for the microcontroller

int main(){
	int adc_val;
	float vtg;
	IODIR0=red |green | buzzer;
	IOSET0=red|green;
	IOCLR0=buzzer;
	//initializing peripherals
	uart_init(9600);
	lcd_init();
	adc_init();
	
	lcd_cmd(0x80);
	lcd_string("Rain Detection");
	uart_tx_string("Rain Detection\r\n");
	while(1){
		adc_val=adc_read(0);
		vtg=(adc_val*3.3)/1023;
		
		uart_tx_string("adc value: ");
		uart_tx_integer(adc_val);
		uart_tx_string(" | voltage:");
		uart_tx_float(vtg);
		uart_tx_string(" v \r\n");
		//rain detection threshold
		//D0 = 0 || A0 below threshold
		
		if( (R_sense==0) || (adc_val< 600)){
			uart_tx_string("Rain / Wet DETECTED\r\n");
			lcd_cmd(0xc0);
			lcd_string("RAIN DETECTED");
			
			IOCLR0=red;
			IOSET0=green|buzzer;
		}else{
			uart_tx_string("PLAT DRY\r\n");
			lcd_cmd(0xc0);
			lcd_string("NO RAIN        ");
			
			IOSET0=red;
			IOCLR0=green|buzzer;
		}
		delay_ms(100);
	}
}