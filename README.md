# Embedded Systems & Firmware Projects

A structured collection of bare-metal microcontroller drivers and embedded firmware projects built using Embedded C.

---

## Projects

| # | Project | Target MCU | Key Peripherals & Protocols | Directory |
| :- | :--- | :--- | :--- | :--- |
| 01 | **Dual-Mode Bluetooth & Manual Bulb Control** | NXP LPC2129 *(Simulated on LPC2138)* | UART0 (HC-05 / Serial Terminal), Active-LOW GPIO, Timer0 Switch Debouncing | [`lpc2129-bluetooth-bulb-control`](./lpc2129-bluetooth-bulb-control) |

---

## Repository Structure

```text
embedded-systems-projects/
├── README.md
├── .gitignore
└── lpc2129-bluetooth-bulb-control/
    ├── inc/
    │   └── header_bt.h
    ├── src/
    │   ├── main.c
    │   ├── drivers.c
    │   └── room_driver.c
    ├── hardware/
    │   └── schematic.png
    └── README.md
