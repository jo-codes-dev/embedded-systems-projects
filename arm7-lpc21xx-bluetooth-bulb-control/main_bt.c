//BULB CONTROL USING BLUETOOTH 
#include"header_bt.h"

int main(){
	IODIR0 |= (r1_bulb1 | r1_bulb2 | r2_bulb1 | r2_bulb2);
	IOCLR0 |= (r1_bulb1 | r1_bulb2 | r2_bulb1 | r2_bulb2);
	uart_init(9600);
	while(1){
		bluetooth_mode();
		manual_mode();
	}
}

