//external interrupt driver

#include"header.h"

//external interrupt 1 initialization
void eint0_init(){
	PINSEL1 |=(1<<0);
	EXTMODE =(1<<0);
	EXTPOLAR =0;
}
//external interrupt 1 configuration
void config_vic_for_eint0(){
	VICIntSelect = 0;
	VICVectCntl0 =(1<<5)|14;
	VICVectAddr0 =(unsigned int)eint0_handler;
	VICIntEnable =1<<14;
}