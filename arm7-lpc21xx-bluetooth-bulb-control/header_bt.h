
//header file 
#include<lpc21xx.h>

//leds
#define r1_bulb1 (1<<17)
#define r1_bulb2 (1<<18)
#define r2_bulb1 (1<<19)
#define r2_bulb2 (1<<20)

//switches
#define mode_sw ((IOPIN0>>12)&1)
#define r1_sw1 ((IOPIN0>>13)&1)
#define r1_sw2 ((IOPIN0>>14)&1)
#define r2_sw1 ((IOPIN0>>15)&1)
#define r2_sw2 ((IOPIN0>>16)&1)

//typedefs
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;

//function declarations
//uart
extern void delay_ms(u32 ms);
extern void uart_init(u32 baud);
extern void uart_tx(s8 data);
extern s8 uart_rx();
extern void uart_tx_string(s8 *s);

//bluetooth mode
extern void bluetooth_mode();
extern s8 room1();
extern s8 room2();

//manual mode
extern void manual_mode();
extern s8 check_mode_switch();


