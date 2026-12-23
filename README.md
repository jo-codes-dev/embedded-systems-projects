# Embedded Systems & Firmware Projects

A structured collection of bare-metal microcontroller drivers and embedded firmware projects built using Embedded C.

---

## Projects

| # | Project | Target MCU | Key Peripherals & Protocols | Directory |
| :- | :--- | :--- | :--- | :--- |
| 01 | **Dual-Mode Bluetooth & Manual Bulb Control** | NXP LPC2129 *(Simulated on LPC2138)* | UART0 (HC-05 / Serial Terminal), GPIO, Timer0 Switch Debouncing | [`arm7-lpc21xx-bluetooth-bulb-control`](./arm7-lpc21xx-bluetooth-bulb-control) |
| 02 | **Real-Time Temperature Monitoring & Alert System** | NXP LPC2129 *(Simulated on LPC2138)* | 10-Bit ADC (`AD0.2` / MCP9700), UART0 Telemetry, GPIO LEDs & Buzzer, Timer0 | [`arm7-lpc2129-temperature-alert-system`](./arm7-lpc2129-temperature-alert-system) |
| 03 | **Ambient Light Intensity Monitoring System (LDR)** | NXP LPC2129 *(Simulated on LPC2138)* | 10-Bit ADC (`AD0.0` / LDR), UART0 Telemetry, Active-LOW GPIO LEDs, Timer0 | [`arm7-lpc2129-ldr-light-monitoring`](./arm7-lpc2129-ldr-light-monitoring) |
| 04 | **10-Bit ADC Analog Voltage Level Indicator** | NXP LPC2129 *(Simulated on LPC2138)* | 10-Bit ADC (`AD0.2` / Potentiometer), UART0 Binary/Float Telemetry, Active-LOW LEDs | [`arm7-lpc2129-adc-voltage-level-indicator`](./arm7-lpc2129-adc-voltage-level-indicator) |
| 05 | **External Interrupt Programming Assignments (EINT0 / EINT1)** | NXP LPC2129 *(Simulated on LPC2138)* | VIC, EINT0/EINT1, UART0, 10-Bit ADC (`AD0.2`), Timer0, GPIO LEDs & Buzzer | [`arm7-lpc2129-external-interrupts`](./arm7-lpc2129-external-interrupts) |
| 06 | **Motion-Based Security Alert System (HC-SR501 PIR)** | NXP LPC21xx | Digital GPIO (`P0.5` / HC-SR501), 16x2 LCD (4-Bit Mode), UART0 Telemetry, GPIO LEDs & Buzzer, Timer0 | [`arm7-lpc21xx-pir-motion-alert`](./arm7-lpc21xx-pir-motion-alert) |
| 07 | **Automatic Rain Alert System (FC-37 / YL-83)** | NXP LPC21xx | Dual-Mode (`P0.5` Digital / `AD0.0` 10-Bit ADC), 16x2 LCD (4-Bit Mode), UART0 Telemetry, GPIO LEDs & Buzzer, Timer0 | [`arm7-lpc21xx-rain-alert-system`](./arm7-lpc21xx-rain-alert-system) |

---

## Repository Structure

```text
embedded-systems-projects/
├── README.md
├── LICENSE
├── arm7-lpc2129-adc-voltage-level-indicator/
│   ├── header_pt.h
│   ├── main.c
│   ├── adc_driver.c
│   ├── uart_driver.c
│   ├── schematic.png
│   └── README.md
├── arm7-lpc2129-external-interrupts/
│   ├── header.h
│   ├── delay.c
│   ├── uart_driver.c
│   ├── adc_driver.c
│   ├── eint0_driver.c
│   ├── eint1_driver.c
│   ├── main1.c
│   ├── main3.c
│   ├── main4_password.c
│   ├── main5.c
│   ├── schematic.png
│   └── README.md
├── arm7-lpc2129-ldr-light-monitoring/
│   ├── header_ldr.h
│   ├── main.c
│   ├── adc_driver.c
│   ├── uart_driver.c
│   ├── schematic.png
│   └── README.md
├── arm7-lpc2129-temperature-alert-system/
│   ├── header_tp.h
│   ├── main.c
│   ├── adc_driver.c
│   ├── uart_driver.c
│   ├── schematic.png
│   └── README.md
├── arm7-lpc21xx-bluetooth-bulb-control/
│   ├── header_bt.h
│   ├── main.c
│   ├── drivers.c
│   ├── room_driver.c
│   ├── schematic.png
│   └── README.md
├── arm7-lpc21xx-pir-motion-alert/
│   ├── header.h
│   ├── main_pir.c
│   ├── lcd_driver.c
│   ├── uart_driver.c
│   ├── adc_driver.c
│   └── README.md
└── arm7-lpc21xx-rain-alert-system/
    ├── header.h
    ├── main_pir.c
    ├── lcd_driver.c
    ├── uart_driver.c
    ├── adc_driver.c
    └── README.md
