//LIGHT DEPENDENT RESISTOR
//main

#include"header_ldr.h"
int main(){
	u16 adc_val=0;
	f32 vtg=0,RLDR=0;
	
	//led configure
	IODIR0 |=red|green;
	IOSET0 = (red |green);
	
	uart_init(9600);
	adc_init();
	uart_tx_string("LDR VOLTAGE MONITORING\r\n");
	while(1){
		//adc value receved
		adc_val = adc_read(0);
		//voltage calculated
		vtg= (adc_val*3.3f)/1023;
		//printing values on serial terminal
		uart_tx_string("ADC Value: ");
		uart_tx_integer(adc_val);
		uart_tx_string("\r\n");
		uart_tx_string("Output Voltage:");
		uart_tx_float(vtg);
		uart_tx_string("\r\n");
		uart_tx_string("Light Condition:");
		//The ligh condition is depended on the resistance and flow of voltage
		if(vtg<1.65){
			uart_tx_string("BRIGHTER\r\n");//resistance increased and voltage decreased
			IOCLR0=green;//less voltage more light
			uart_tx_string("GREEN LED: ON\r\n");//resistance decreased and voltage increased
			IOSET0=red;//more voltage less light
			uart_tx_string("RED LED: OFF\r\n");
		}
		else{
			uart_tx_string("DARK\r\n");
		IOCLR0=red;
			uart_tx_string("RED LED: ON\r\n");
			IOSET0=green;
			uart_tx_string("GREEN LED: OFF\r\n");
		}
		
	}
}