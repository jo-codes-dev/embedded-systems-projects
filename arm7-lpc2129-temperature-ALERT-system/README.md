# Real-Time Temperature Monitoring & Alert System (LPC2129)

A bare-metal Embedded C temperature monitoring and threshold alert system built for the **NXP LPC2129 (ARM7TDMI-S)** microcontroller. The firmware samples an analog temperature sensor (**MCP9700** or **LM35**) via the on-chip **10-bit ADC (`AD0.2`)**, averages 20 consecutive readings to reduce noise, streams live temperature and status logs over **`UART0`**, and triggers visual/audible alerts using LEDs and a buzzer when the temperature exceeds **45 °C**.

> **Simulation Note:** Proteus Design Suite does not include a native LPC2129 component model. This project is simulated using the **NXP LPC2138**, which shares the exact same ARM7TDMI-S core, memory map, `PINSEL0`, `ADC0` (`ADCR`/`ADDR`), `UART0`, `Timer0`, and GPIO registers.

---

## Key Features

* **20-Sample Moving Average Filtering:** Reads `AD0.2` (`P0.29`) 20 times per cycle and averages the 10-bit result (`0`–`1023`) before converting to voltage ($V = \frac{\text{ADC} \times 3.3}{1023}$) for stable temperature measurements.
* **Dual-Sensor Calibration Support:** Pre-configured for **MCP9700** ($T = (V - 0.5) \times 100$) with ready-to-uncomment scaling for **LM35** ($T = V \times 100$).
* **Threshold Alert Indicators (`> 45 °C`):**
  * **High Temperature (`> 45 °C`):** Activates the **Green LED** (`P0.18`) and **Buzzer** (`P0.21`), clears the **Red LED** (`P0.17`), and transmits `status:HIGH TEMPERATURE` over serial.
  * **Normal Temperature (`≤ 45 °C`):** Keeps the **Red LED** (`P0.17`) active, turns off the Green LED and Buzzer, and transmits `status:NORMAL TEMPERATURE`.
* **UART0 Serial Telemetry:** Streams live `TEMPERATURE: <val>'C` and alert status messages at `9600` bps (8-N-1) with formatted integer and floating-point print helpers.

---

## Hardware Pinout (`LPC2129` / `LPC2138`)

| Signal / Component | Port Pin | Direction / Mode | Function & Electrical Configuration |
| :--- | :--- | :--- | :--- |
| **`TXD0`** | `P0.0` | Output (`PINSEL0[1:0] = 01`) | UART0 Serial Transmit (to PC / Virtual Terminal `RXD`) |
| **`RXD0`** | `P0.1` | Input (`PINSEL0[3:2] = 01`) | UART0 Serial Receive (from PC / Virtual Terminal `TXD`) |
| **`red`** (Normal Status LED) | `P0.17` | GPIO Output (`IODIR0`) | Active-HIGH (`IOSET0` = ON in Normal state) |
| **`green`** (Alert Status LED) | `P0.18` | GPIO Output (`IODIR0`) | Active-HIGH (`IOSET0` = ON when Temp > `45 °C`) |
| **`buzzer`** (Alarm Buzzer) | `P0.21` | GPIO Output (`IODIR0`) | Active-HIGH (`IOSET0` = ON when Temp > `45 °C`) |
| **`AD0.1`** | `P0.28` | Analog Input (`PINSEL0[23:22] = 01`) | Auxiliary 10-bit ADC Channel 1 |
| **`AD0.2`** (Temp Sensor) | `P0.29` | Analog Input (`PINSEL0[25:24] = 01`) | Connected to **MCP9700** / **LM35** `VOUT` (`0`–`3.3V`) |
| **`AD0.3`** | `P0.30` | Analog Input (`PINSEL0[27:26] = 01`) | Auxiliary 10-bit ADC Channel 3 |

---

## Project Files

```text
lpc2129-temperature-alert-system/
├── header_tp.h       # Pin macros, fixed-width typedefs, and ADC/UART prototypes
├── main.c            # 20-sample ADC averaging, voltage-to-°C conversion, threshold logic
├── adc_driver.c      # 10-bit ADC0 initialization and single-channel conversion driver
├── uart_driver.c     # Timer0 delay_ms() and UART0 TX/RX + integer/float formatting
├── schematic.png     # Proteus simulation schematic
└── README.md
