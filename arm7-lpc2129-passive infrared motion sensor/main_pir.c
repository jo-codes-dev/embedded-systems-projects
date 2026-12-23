//Motion based Security alert system
//HC-SR501
//main

#include"header.h"
#define M_sense ((IOPIN0>>5)&1)		//PIR give the digital input for the microcontroller

int main(){
	IODIR0 |= red |green |buzzer;
	IOSET0 = red |green;
	IOCLR0 = buzzer;
	uart_init(9600);
	lcd_init();
	lcd_cmd(0x80);
	lcd_string("Monitor Detection");
	uart_tx_string("Motion detector sensor\r\n");
	while(1){
		if(M_sense){
			lcd_cmd(0x01);
			uart_tx_string("MOTION DETECTED\r\n");
			uart_tx_string("INTRUDER / MOTION ALERT\r\n");
			lcd_cmd(0x80);
			lcd_string("MOTION DETECTED");
			IOCLR0=red;
			IOSET0=green|buzzer;
			lcd_cmd(0xc0);
			lcd_string("red LED ON");
			uart_tx_string("status: red LED:ON | green LED:OFF | buzzer : ON\r\n");
		}else{
			lcd_cmd(0x01);
			uart_tx_string("NO MOTION\r\n");
			uart_tx_string("AREA CLEAR\r\n");
			lcd_cmd(0x80);
			lcd_string("NO MOTION");
			IOCLR0=green|buzzer;
			IOSET0=red;
			lcd_cmd(0xc0);
			lcd_string("green LED ON");
			uart_tx_string("status: red LED:OFF | green LED:ON | buzzer : OFF\r\n");
		}
		delay_ms(100);
	}
}