// MQ-2 Gas Sensor Monitoring
//main

#include"header_mq2.h"
#define threshold 500 //adjusting after calibrating

int main(){
	int temp;
	float v_adc,v_ao;
	
	IODIR0 |= red | green | buzzer;
	IOSET0 |= red | green ;
	IOCLR0 |=buzzer;
	
	uart_init(9600);
	adc_init();
	uart_tx_string("MQ2 GAS SENSOR MONITORING\r\n");
	while(1){
		temp=adc_read(2);
		uart_tx_string("ADC value:");
		uart_tx_integer(temp);
		// Calculate divided ADC input voltage (VREF = 3.3 V)
		v_adc=(temp*3.3)/1023;
		uart_tx_string("| adc voltage value:");
		uart_tx_float(v_adc);
		// Calculate original AO voltage (assuming 10k / 10k divider -> ratio = 2.0)
        // Change 2.0f to (Rtop + Rbottom) / Rbottom for your actual resistors
		v_ao=v_adc*2.0f;
		uart_tx_string("v | AO Voltager: ");
		uart_tx_float(v_ao);
		uart_tx_string("\r\n");
		if(temp>=threshold){
			// Gas Leakage Detected: Red ON, Green OFF, Buzzer ON
			IOSET0=buzzer | green;
			IOCLR0=red;
			uart_tx_string("| status: GAS LEAKADE DETECTED | green LED: OFF | red LED: ON | Buzzer: ON\r\n");
		}else{
			// Normal Condition: Green ON, Red OFF, Buzzer OFF
			IOCLR0=buzzer|green;
			IOSET0=red;
			uart_tx_string("| Status: NORMAL CONDITION | green LED: ON | red LED: OFF |buzzer: OFF\r\n");
		}
		delay_ms(500);
	}
	
}