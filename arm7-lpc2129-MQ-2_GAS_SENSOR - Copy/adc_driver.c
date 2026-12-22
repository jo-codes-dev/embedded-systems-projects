//Analog to Digital [ADC] Drivers

#include"header_mq2.h"

void adc_init(){
	PINSEL0 |= 0x15400000;
	ADCR=0x00200400;
}
#define start (1<<24)
u16 adc_read(u8 ch_num){
	u16 result=0;
	ADCR |= (1<<ch_num);
	ADCR |= start;
	while(((ADDR>>31)&1)==0);
	ADCR ^= start;
	ADCR ^=(1<<ch_num);
	result =(ADDR>>6)&0x3ff;
	return result;
	
}
