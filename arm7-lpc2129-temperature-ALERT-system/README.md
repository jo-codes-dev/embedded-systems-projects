# Bare-Metal 10-Bit ADC & UART0 Drivers (LPC2129)

Reusable bare-metal peripheral drivers written in Embedded C for the **NXP LPC2129 (ARM7TDMI-S)** microcontroller. This module provides register-level drivers for the **10-bit Successive Approximation ADC (`ADC0`)**, **Timer0 millisecond delays**, and **UART0 serial communication** with formatted integer and floating-point output.

> **Simulation Note:** Proteus Design Suite does not include a native LPC2129 model. This driver package is verified on the **NXP LPC2138**, which shares the exact same ARM7TDMI-S core, memory map, `PINSEL0`, `ADC0` (`ADCR`/`ADDR`), `UART0`, and `Timer0` registers.

---

## Driver Capabilities

* **10-Bit Analog-to-Digital Converter (`adc_driver.c`):**
  * Configures `PINSEL0` (`0x15400000`) to enable analog input channels `AD0.1` (`P0.28`), `AD0.2` (`P0.29`), and `AD0.3` (`P0.30`).
  * Initializes `ADCR` (`0x00200400`) in operational mode (`PDN = 1`) with a `CLKDIV` of `4` for ADC clock generation.
  * `adc_read(u8 ch_num)` selects the target channel, triggers single-conversion start (`START = 1` at bit 24), polls the `DONE` flag (bit 31 of `ADDR`), clears the channel/start bits, and returns the 10-bit digital result (`0`–`1023`).
* **UART0 Serial & Formatted Print Driver (`uart_driver.c`):**
  * Automatically calculates baud rate divisor latches (`U0DLL`, `U0DLM`) based on the peripheral clock (`VPBDIV` at 15 MHz, 30 MHz, or 60 MHz) for 8-N-1 communication.
  * Supports character (`uart_tx`), blocking receive (`uart_rx`), string (`uart_tx_string`), signed integer (`uart_tx_integer`), and floating-point (`uart_tx_float`) transmission over serial terminal.
* **Timer0 Blocking Delay (`delay_ms`):**
  * Uses `Timer0` with prescaler `T0PR = 15000 - 1` (1 ms tick at 15 MHz `PCLK`) for accurate millisecond timing.

---

## Hardware Pinout (`LPC2129` / `LPC2138`)

| Signal / Peripheral | Port Pin | Register Configuration | Function |
| :--- | :--- | :--- | :--- |
| **`TXD0`** | `P0.0` | `PINSEL0[1:0] = 01` | UART0 Serial Transmit (to PC / Virtual Terminal `RXD`) |
| **`RXD0`** | `P0.1` | `PINSEL0[3:2] = 01` | UART0 Serial Receive (from PC / Virtual Terminal `TXD`) |
| **`AD0.1`** | `P0.28` | `PINSEL0[23:22] = 01` | 10-bit Analog Input Channel 1 |
| **`AD0.2`** | `P0.29` | `PINSEL0[25:24] = 01` | 10-bit Analog Input Channel 2 |
| **`AD0.3`** | `P0.30` | `PINSEL0[27:26] = 01` | 10-bit Analog Input Channel 3 |
| **Status LEDs / Buzzer** | `P0.17`, `P0.18`, `P0.21` | GPIO Output (`header_tp.h`) | Optional Red LED (`P0.17`), Green LED (`P0.18`), Buzzer (`P0.21`) |

---

## Project Files

```text
lpc2129-adc-uart-driver/
├── header_tp.h       # Register macros, fixed-width typedefs, and driver declarations
├── adc_driver.c      # 10-bit ADC initialization and single-channel conversion driver
├── uart_driver.c     # Timer0 delay_ms() and UART0 TX/RX + integer/float formatting
└── README.md
