# Ambient Light Intensity Monitoring System (LPC2129)

A bare-metal Embedded C ambient light monitoring and threshold indicator system built for the **NXP LPC2129 (ARM7TDMI-S)** microcontroller. The firmware samples an **LDR (Light Dependent Resistor)** voltage-divider circuit via the on-chip **10-bit ADC (`AD0.0`)**, converts the digital reading into an analog voltage, streams live telemetry over **`UART0`**, and drives status LEDs to indicate **Bright** or **Dark** ambient conditions.

> **Simulation Note:** Proteus Design Suite does not include a native LPC2129 component model. This project is simulated using the **NXP LPC2138**, which shares the exact same ARM7TDMI-S core, memory map, `PINSEL0`, `ADC0` (`ADCR`/`ADDR`), `UART0`, `Timer0`, and GPIO registers.

---

## Key Features

* **10-Bit Analog Light Sensing (`AD0.0`):** Samples the LDR voltage divider (`0`–`1023`) via `adc_read(0)` and converts the reading to voltage ($V = \frac{\text{ADC} \times 3.3}{1023}$).
* **Threshold-Based Ambient Detection (`1.65 V` Midpoint):**
  * **Bright Condition (`V < 1.65 V`):** Indicates higher illumination (lower LDR resistance/voltage drop), turns **ON** the **Green LED** (`P0.18`), turns **OFF** the **Red LED** (`P0.17`), and logs `Light Condition: BRIGHTER`.
  * **Dark Condition (`V ≥ 1.65 V`):** Indicates low light (higher LDR resistance/voltage drop), turns **ON** the **Red LED** (`P0.17`), turns **OFF** the **Green LED** (`P0.18`), and logs `Light Condition: DARK`.
* **UART0 Serial Telemetry:** Streams real-time raw ADC values, calculated output voltages, light conditions, and LED states over `UART0` at `9600` bps (8-N-1).

---

## Hardware Pinout (`LPC2129` / `LPC2138`)

| Signal / Component | Port Pin | Direction / Mode | Function & Electrical Configuration |
| :--- | :--- | :--- | :--- |
| **`TXD0`** | `P0.0` | Output (`PINSEL0[1:0] = 01`) | UART0 Serial Transmit (to PC / Virtual Terminal `RXD`) |
| **`RXD0`** | `P0.1` | Input (`PINSEL0[3:2] = 01`) | UART0 Serial Receive (from PC / Virtual Terminal `TXD`) |
| **`red`** (Dark Status LED) | `P0.17` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON when `V ≥ 1.65 V`, `IOSET0` = OFF) |
| **`green`** (Bright Status LED) | `P0.18` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON when `V < 1.65 V`, `IOSET0` = OFF) |
| **`AD0.0`** (LDR Sensor) | `P0.27` | Analog Input (`ADC0` Ch `0`) | Connected to LDR + resistor voltage divider (`0`–`3.3V`) |

---

## Project Files

```text
arm7-lpc2129-ldr-light-monitoring/
├── header_ldr.h      # Pin macros, fixed-width typedefs, and ADC/UART prototypes
├── main.c            # LDR ADC sampling, voltage calculation, and LED threshold logic
├── adc_driver.c      # 10-bit ADC0 initialization and single-channel conversion driver
├── uart_driver.c     # Timer0 delay_ms() and UART0 TX/RX + integer/float/binary formatting
├── schematic.png     # Proteus simulation schematic
└── README.md
