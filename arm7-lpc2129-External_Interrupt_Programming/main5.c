//Interrupt based on ADC  Data Acquisition Using eint1
#include"header.h"

volatile unsigned int adc_flag=0,temp=0; 

void eint0_handler(void)__irq{
	adc_flag=1;
	EXTINT=(1<<0);
	VICVectAddr=0;
}

int main(){
	uart_init(9600);
	eint0_init();
	config_vic_for_eint0();
	adc_init();
	uart_tx_string("Use Interrupt pin 14 to get sensor data\r\n");
	while(1){
		if(adc_flag==1){
			uart_tx_string("adc_value=");
			temp=adc_read(2);
			uart_tx_float(temp);
			uart_tx_string("\r\n");
			adc_flag=0;
		}
	}
}
	
