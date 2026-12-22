# MQ-2 Gas Sensor Monitoring (LPC21xx)

A bare-metal embedded C project for the **LPC21xx** microcontroller family (ARM7) that monitors gas concentration using an **MQ-2 gas sensor**, reports raw ADC readings and calculated voltages over **UART0**, and triggers visual and audible alerts when gas levels exceed a calibrated threshold.

---

## Features

* **ADC Reading:** Reads analog voltage from the MQ-2 sensor on **ADC channel 2 (AD0.2)** using polling on the `ADDR` done flag.
* **Voltage Calculation:** Computes both the divided ADC input voltage (assuming a 3.3 V reference) and the original sensor analog output voltage (assuming a 10 kΩ / 10 kΩ voltage divider).
* **Serial Telemetry:** Transmits ADC values, voltages, and status messages over **UART0 at 9600 baud**.
* **Alert System:** Drives a **Red LED**, **Green LED**, and **Buzzer** to indicate normal vs. gas-leakage conditions.
* **Hardware Delay:** Uses **Timer0 (`T0PR`, `T0TC`, `T0TCR`)** for millisecond delays.

---

## File Structure

| File | Description |
| :--- | :--- |
| `header_mq2.h` | Pin definitions (`red`, `green`, `buzzer`), custom typedefs (`u32`, `s32`, `u16`, `s16`, `u8`, `s8`, `f32`), and function prototypes. |
| `main_mq2.c` | Main application loop, threshold comparison, voltage calculation, LED/buzzer control, and UART logging. |
| `adc_driver.c` | ADC initialization (`adc_init`) and single-channel conversion (`adc_read`). |
| `uart_driver.c` | Timer0 millisecond delay (`delay_ms`), UART0 initialization (`uart_init`), and TX/RX helper functions. |

---

## Hardware Connections

* **MQ-2 Sensor (AO):** Connected to **ADC Channel 2** through a voltage divider (configured for a 10 kΩ / 10 kΩ divider so a 5 V sensor output scales down to ≤ 2.5 V / 3.3 V max ADC input).
* **Red LED:** Port `P0.17` (`1 << 17`) — *Active Low* (cleared on gas detection, set in normal condition).
* **Green LED:** Port `P0.18` (`1 << 18`) — *Active Low* (cleared in normal condition, set on gas detection).
* **Buzzer:** Port `P0.21` (`1 << 21`) — *Active High* (set on gas detection, cleared in normal condition).
* **UART0:** Configured via `PINSEL0 = 0x05` (TXD0 / RXD0) at **9600 baud**.

---

## Configuration

* **Threshold:** Set in `main_mq2.c`:
  ```c
  #define threshold 500 // adjusting after calibrating
