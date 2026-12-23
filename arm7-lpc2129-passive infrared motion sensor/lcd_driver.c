//lcd_driver
#include"header.h"

#define lcd_pins (0x7f<<17)

#define rs (1<<17)
#define rw (1<<18)
#define en (1<<19)

void lcd_init(){
	IODIR1=lcd_pins;
	lcd_cmd(0x02);
	lcd_cmd(0x28);
	lcd_cmd(0x0e);
	lcd_cmd(0x01);
}
unsigned int temp;
void lcd_cmd(unsigned char cmd){
	//higher nibble
	IOCLR1=lcd_pins;
	temp=((cmd&0xf0)<<16);
	IOSET1=temp;
	IOCLR1=rs;
	IOCLR1=rw;
	IOSET1=en;
	delay_ms(2);
	IOCLR1=en;
	//higher nibble
	IOCLR1=lcd_pins;
	temp=((cmd&0x0f)<<20);
	IOSET1=temp;
	IOCLR1=rs;
	IOCLR1=rw;
	IOSET1=en;
	delay_ms(2);
	IOCLR1=en;
}
void lcd_data(unsigned char data){
		//higher nibble
	IOCLR1=lcd_pins;
	temp=((data&0xf0)<<16);
	IOSET1=temp;
	IOSET1=rs;
	IOCLR1=rw;
	IOSET1=en;
	delay_ms(2);
	IOCLR1=en;
	//higher nibble
	IOCLR1=lcd_pins;
	temp=((data&0x0f)<<20);
	IOSET1=temp;
	IOSET1=rs;
	IOCLR1=rw;
	IOSET1=en;
	delay_ms(2);
	IOCLR1=en;
}

void lcd_string(char *s){
	while(*s){
		lcd_data(*s);
		s++;
	}
}