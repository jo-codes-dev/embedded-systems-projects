# 10-Bit ADC Analog Voltage Level Indicator & Telemetry (LPC2129)

A bare-metal Embedded C analog signal monitoring and multi-level LED indicator system built for the **NXP LPC2129 (ARM7TDMI-S)** microcontroller. The firmware samples an analog input voltage (such as a potentiometer or analog sensor) on **`AD0.2` (`P0.29`)** via the on-chip **10-bit ADC**, streams the raw decimal value, 32-bit binary representation, and calculated voltage over **`UART0`**, and drives three **Active-LOW status LEDs** (`P0.17`–`P0.19`) to indicate four voltage thresholds.

> **Simulation Note:** Proteus Design Suite does not include a native LPC2129 component model. This project is simulated using the **NXP LPC2138**, which shares the exact same ARM7TDMI-S core, memory map, `PINSEL0`, `ADC0` (`ADCR`/`ADDR`), `UART0`, `Timer0`, and GPIO registers.

---

## Key Features

* **Multi-Format UART0 Telemetry:** Samples `AD0.2` every `200 ms` and transmits:
  * Raw 10-bit ADC count (`0`–`1023`) via `uart_tx_integer()`
  * 32-bit binary representation via `uart_tx_bin()`
  * Calculated analog voltage ($V = \frac{\text{ADC} \times 3.3}{1023}$) via `uart_tx_float()` at `9600` bps (8-N-1)
* **4-Stage Active-LOW LED Bar Graph (`P0.17`–`P0.19`):**
  * **`0.0 V` (Zero Input):** All 3 LEDs **OFF** (`IOSET0 = led1 | led2 | led3`)
  * **`> 0.0 V` to `0.9 V` (Low Level):** **LED 1** (`P0.17`) **ON**; LED 2 & LED 3 OFF
  * **`0.9 V` to `2.3 V` (Mid Level):** **LED 1 & LED 2** (`P0.17`, `P0.18`) **ON**; LED 3 OFF
  * **`2.3 V` to `3.3 V` (High Level):** **All 3 LEDs** (`P0.17`–`P0.19`) **ON**
* **Hardware Timer0 Delay:** Uses `Timer0` (`T0PR = 15000 - 1` at 15 MHz `PCLK`) for accurate `200 ms` sampling intervals.

---

## Hardware Pinout (`LPC2129` / `LPC2138`)

| Signal / Component | Port Pin | Direction / Mode | Electrical & Logic Configuration |
| :--- | :--- | :--- | :--- |
| **`TXD0`** | `P0.0` | Output (`PINSEL0[1:0] = 01`) | UART0 Serial Transmit (to PC / Virtual Terminal `RXD`) |
| **`RXD0`** | `P0.1` | Input (`PINSEL0[3:2] = 01`) | UART0 Serial Receive (from PC / Virtual Terminal `TXD`) |
| **`led1`** (Level 1 LED) | `P0.17` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON when `0 < V ≤ 3.3 V`, `IOSET0` = OFF) |
| **`led2`** (Level 2 LED) | `P0.18` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON when `0.9 ≤ V ≤ 3.3 V`, `IOSET0` = OFF) |
| **`led3`** (Level 3 LED) | `P0.19` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON when `2.3 ≤ V ≤ 3.3 V`, `IOSET0` = OFF) |
| **`AD0.1`** | `P0.28` | Analog Input (`PINSEL0[23:22] = 01`) | Auxiliary 10-bit ADC Channel 1[cite: 1] |
| **`AD0.2`** (Analog Input) | `P0.29` | Analog Input (`PINSEL0[25:24] = 01`) | Connected to Potentiometer wiper / analog sensor (`0`–`3.3 V`) |
| **`AD0.3`** | `P0.30` | Analog Input (`PINSEL0[27:26] = 01`) | Auxiliary 10-bit ADC Channel 3[cite: 1] |

---

## Project Files

```text
arm7-lpc2129-adc-voltage-level-indicator/
├── header_pt.h       # LED pin macros, fixed-width typedefs, and ADC/UART prototypes
├── main.c            # ADC sampling loop, voltage conversion, binary/float print, LED thresholds
├── adc_driver.c      # 10-bit ADC0 initialization and single-channel conversion driver
├── uart_driver.c     # Timer0 delay_ms() and UART0 TX/RX + integer/float/binary formatting
├── schematic.png     # Proteus simulation schematic
└── README.md
