//Analog to Digital [ADC] Drivers

#include"header_ldr.h"

void adc_init(){
	//Configure the analog pins
	PINSEL0 |= 0x15400000;
	ADCR=0x00200400;
}
#define start (1<<24)
u16 adc_read(u8 ch_num){
	u16 result=0;
	//select channel number
	ADCR |= (1<<ch_num);
	//start adc
	ADCR |= start;
	//wait while transmitting
	while(((ADDR>>31)&1)==0);
	//stor ADC
	ADCR ^= start;
	//deselect the channe;l number
	ADCR ^=(1<<ch_num);
	//extract the 16 bit result
	result =(ADDR>>6)&0x3ff;
	return result;
	
}
