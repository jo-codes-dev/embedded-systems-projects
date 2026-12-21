//external interrupt driver

#include"header.h"

//external interrupt 1 initialization
void eint1_init(){
	PINSEL0 |=(2<<28);
	EXTMODE =(1<<1);
	EXTPOLAR =0;
}
//external interrupt 1 configuration
void config_vic_for_eint1(){
	VICIntSelect = 0;
	VICVectCntl0 =(1<<5)|15;
	VICVectAddr0 =(unsigned int)eint1_handler;
	VICIntEnable =1<<15;
}