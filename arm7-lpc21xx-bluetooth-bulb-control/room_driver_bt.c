
//room driver
#include"header_bt.h"
//mode switchcheck
s8 check_mode_switch(){
	if(mode_sw==0){
		delay_ms(20);
		while(mode_sw==0);
		return 1;
	}
	return 0;
}
//manual mode
void manual_mode(){
	uart_tx_string("\r\n--- Manual Mode Activated ---\r\n");
	while(1){
		//mode switch check
		if(check_mode_switch()){
			return;
		}
	//mode switch
		if(mode_sw==0){
			while(mode_sw==0);
			return;
		}
	//room1 switch 1
		if(r1_sw1==0)
			IOSET0=r1_bulb1;
		else if(r1_sw1==1)
			IOCLR0=r1_bulb1;
	//room1 switch 2
		if(r1_sw2==0)
			IOSET0=r1_bulb2;
		else if(r1_sw2==1)
			IOCLR0=r1_bulb2;
	//room2 switch 1
		if(r2_sw1==0)
			IOSET0=r2_bulb1;
		else if(r2_sw1==1)
			IOCLR0=r2_bulb1;
	//room2 switch 2
		if(r2_sw2==0)
			IOSET0=r2_bulb2;
		else if(r2_sw2==1)
			IOCLR0=r2_bulb2;

	}
}
//bluetooth mode
void bluetooth_mode(){
	s8 op;
	uart_tx_string("\r\n--- Bluetooth Mode Activated ---\r\n");
	while(1){
		uart_tx_string("enter the option\r\n");
		uart_tx_string("1.Room 1\t2.Room 2\r\n");
		uart_tx_string("3.exit\r\n");
		op=uart_rx();
		//if mode switch is pressed 
		if(op==-1)
			return;
		switch(op){
			case '1':if(room1()==-1)return;break;
			case '2':if(room2()==-1)return;break;
			case '3':return;
			default:uart_tx_string("\r\nEnter the valid option\n\r");
		}
	}
}
s8 room1(){
	s8 op;
	IODIR0|=r1_bulb1|r1_bulb2;
	while(1){
		uart_tx_string("Room 1 switches\r\n\r\n");
		uart_tx_string("enter the option\n\r");
		uart_tx_string("1.Turn ON bulb 1\r\n");
		uart_tx_string("2.Turn OFF bulb 1\r\n");
		uart_tx_string("3.Turn ON bulb 2\r\n");
		uart_tx_string("4.Turn OFF bulb 2\r\n");
		uart_tx_string("5.go back\r\n");
		op=uart_rx();
		if(op==-1){
			return -1;
		}
		switch(op){
			case '1':IOSET0=r1_bulb1;uart_tx_string("bulb 1 TURNED ON\r\n");break;
			case '2':IOCLR0=r1_bulb1;uart_tx_string("bulb 1 TURNED OFF\r\n");break;
			case '3':IOSET0=r1_bulb2;uart_tx_string("bulb 2 TURNED ON\r\n");break;
			case '4':IOCLR0=r1_bulb2;uart_tx_string("bulb 2 TURNED OFF\r\n");break;
			case '5': return 0;
			default:uart_tx_string("\r\nEnter valid option\n\r");
		}
	}
}
s8 room2(){
	s8 op;
	while(1){
		uart_tx_string("Room 2 switches\r\n\r\n");
		uart_tx_string("enter the option\n\r");
		uart_tx_string("1.Turn ON bulb 1\r\n");
		uart_tx_string("2.Turn OFF bulb 1\r\n");
		uart_tx_string("3.Turn ON bulb 2\r\n");
		uart_tx_string("4.Turn OFF bulb 2\r\n");
		uart_tx_string("5.go back\r\n");
		op=uart_rx();
		if(op==-1){
			return -1;
		}
		switch(op){
			case '1':IOSET0=r2_bulb1;uart_tx_string("bulb 1 TURNED ON\r\n");break;
			case '2':IOCLR0=r2_bulb1;uart_tx_string("bulb 1 TURNED OFF\r\n");break;
			case '3':IOSET0=r2_bulb2;uart_tx_string("bulb 2 TURNED ON\r\n");break;
			case '4':IOCLR0=r2_bulb2;uart_tx_string("bulb 2 TURNED OFF\r\n");break;
			case '5': return 0;
			default:uart_tx_string("\r\nEnter valid option\n\r");
		}
	}
}


