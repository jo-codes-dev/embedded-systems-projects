//header file

#ifndef HEADER_H
#define HEADER_H


//header file 
#include<lpc21xx.h>

//leds
#define red (1<<17)
#define green (1<<18)
#define buzzer (1<<21)

//typedefs
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short int u16;
typedef signed short int s16;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

//function declarations
//uart
extern void delay_ms(u32 ms);
extern void uart_init(u32 baud);
extern void uart_tx(s8 data);
extern s8 uart_rx();
extern void uart_tx_string(s8 *s);
extern void uart_tx_integer(s32 num);
extern void uart_tx_float(f32 num);
extern void uart_tx_bin(s32 num);

//adc declaration
extern void adc_init();
extern u16 adc_read(u8 ch_num);

//lcd declaration
extern void lcd_init();
extern void lcd_cmd(unsigned char cmd);
extern void lcd_data(unsigned char data);
extern void lcd_string(char *s);


#endif