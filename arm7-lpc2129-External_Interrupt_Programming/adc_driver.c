//analog to digital driver

#include"header.h"

void adc_init(){
	PINSEL1 |= 15400000;
	ADCR = 0x00200400;
}	

unsigned short int adc_read(unsigned char ch_num){
	unsigned short int result=0;
	ADCR |=(1<<ch_num);
	ADCR|=(1<<24);
	while(((ADDR>>31)&1)==0);
	ADCR ^=(1<<24);
	ADCR ^=(1<<ch_num);
	result=(ADDR>>6)&0x3ff;
	return result;
	
	
}