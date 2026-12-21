//header file
#ifndef HEADER_H
#define HEADER_H
#include<lpc21xx.h>

//leds
#define led1 (1<<17)
#define led2 (1<<18)
#define led3 (1<<19)

//traffic signal leds
#define red (1<<17)
#define green (1<<18)
#define yellow (1<<19)

//buzzer
#define buzzer (1<<21)

//external interrupt 0
void eint0_init();
void config_vic_for_eint0();
void eint0_handler(void)__irq;

//external interrupt 1
void eint1_init();
void config_vic_for_eint1();
void eint1_handler(void)__irq;
//delay
void delay_ms(unsigned int ms);
void delay_sec(unsigned int sec);
//uart
void uart_init(unsigned int baud);
void uart_tx(unsigned  char ch);
char uart_rx();
void uart_tx_string(char *);
void uart_tx_binary(unsigned int);
void uart_tx_float(float);
//adc
void adc_init();
unsigned short int adc_read(unsigned char );

#endif