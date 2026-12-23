# Automatic Rain Alert System (LPC21xx / FC-37 / YL-83)

A bare-metal embedded C project for the **LPC21xx** microcontroller family (ARM7) that detects rain or moisture using an **FC-37 / YL-83 rain sensor** (both digital and analog outputs), displays real-time status on a **16x2 character LCD (4-bit mode)**, logs ADC values and voltage over **UART0**, and drives visual and audible alerts.

---

## Features

* **Dual-Mode Rain Detection:** Triggers an alert when either the digital sensor output (`P0.5`) goes LOW **or** the analog ADC reading (`AD0.0`) drops below `600`.
* **Analog Voltage Calculation:** Converts the 10-bit ADC value (`0–1023`) to voltage assuming a `3.3 V` reference (`(adc_val * 3.3) / 1023`).
* **LCD Display:** Shows the startup banner (`Rain Detection`) and real-time status (`RAIN DETECTED` / `NO RAIN`) on a 16x2 LCD in 4-bit mode.
* **Serial Telemetry:** Transmits raw ADC values, calculated voltage, and dry/wet status over **UART0 at 9600 baud**.
* **Alert Indicators:** Drives a **Red LED**, **Green LED**, and **Buzzer** to indicate wet vs. dry conditions.
* **Hardware Delay:** Uses **Timer0 (`T0PR`, `T0TC`, `T0TCR`)** for millisecond delays.

---

## File Structure

| File | Description |
| :--- | :--- |
| `main_pir.c` | Main application loop, FC-37/YL-83 digital and analog polling, threshold check, LED/buzzer control, LCD updates, and UART logging. |
| `header.h` | Pin definitions (`red`, `green`, `buzzer`), custom typedefs (`u32`, `s32`, `u16`, `s16`, `u8`, `s8`, `f32`), and function prototypes. |
| `adc_driver.c` | ADC initialization (`adc_init`) and single-channel polling read (`adc_read`). |
| `lcd_driver.c` | 4-bit mode LCD initialization (`lcd_init`), command (`lcd_cmd`), data (`lcd_data`), and string (`lcd_string`) drivers. |
| `uart_driver.c` | Timer0 millisecond delay (`delay_ms`), UART0 initialization (`uart_init`), and TX/RX helper functions. |

---

## Hardware Connections

* **FC-37 / YL-83 Rain Sensor:**
  * **D0 (Digital Output):** Connected to **`P0.5`** (`(IOPIN0 >> 5) & 1`), active-low when wet (`R_sense == 0`).
  * **A0 (Analog Output):** Connected to **ADC Channel 0 (`AD0.0`)**, read via `adc_read(0)`.
* **16x2 LCD (4-bit mode on Port 1):**
  * **RS:** `P1.17` (`1 << 17`)
  * **RW:** `P1.18` (`1 << 18`)
  * **EN:** `P1.19` (`1 << 19`)
  * **Data (D4–D7):** `P1.20`–`P1.23` (`lcd_pins = 0x7f << 17`)
* **Red LED, Green LED & Buzzer (Port 0):**
  * **Red LED:** `P0.17` (`1 << 17`) — *Active Low* (cleared on rain detection, set when dry).
  * **Green LED:** `P0.18` (`1 << 18`) — *Active Low* (cleared when dry, set on rain detection).
  * **Buzzer:** `P0.21` (`1 << 21`) — *Active High* (set on rain detection, cleared when dry).
* **UART0:** Configured via `PINSEL0 = 0x05` (TXD0 / RXD0) at **9600 baud**.

---

## Operation

1. **Initialization:** Sets `red`, `green`, and `buzzer` as outputs on Port 0 (`red` and `green` set high/off, `buzzer` cleared/off), initializes **UART0 at 9600 baud**, **LCD**, and **ADC**, prints `Rain Detection` on the LCD, and sends `Rain Detection` over UART0.
2. **Polling Loop (`while(1)`):**
   * Reads `adc_read(0)` and computes `vtg = (adc_val * 3.3) / 1023`.
   * Logs `adc value: <val> | voltage:<vtg> v` over UART0.
   * **When Rain/Wet is Detected (`R_sense == 0 || adc_val < 600`):** Sends `Rain / Wet DETECTED` over UART0, displays `RAIN DETECTED` on LCD line 2 (`0xC0`), turns **ON** the Red LED (`IOCLR0 = red`) and Buzzer (`IOSET0 = green | buzzer`), and turns **OFF** the Green LED.
   * **When Dry:** Sends `PLAT DRY` over UART0, displays `NO RAIN` on LCD line 2 (`0xC0`), turns **ON** the Green LED (`IOCLR0 = green | buzzer`), and turns **OFF** the Red LED (`IOSET0 = red`) and Buzzer.
   * Waits **100 ms** (`delay_ms(100)`) between readings.

---

## Important Code Notes

* **`VPBDIV` Clock Assumption:** `uart_init()` handles `VPBDIV` values `0` (15 MHz), `1` (60 MHz), and `2` (30 MHz), while `delay_ms()` hardcodes `T0PR = 15000 - 1` (assuming a 15 MHz PCLK for 1 ms ticks).
* **`PINSEL0` Overwrite:** `uart_init()` assigns `PINSEL0 = 0x05;` directly, which clears any previously configured bits. Keep `uart_init(9600)` before `adc_init()` (as currently written in `main()`) so `adc_init()`'s `PINSEL0 |= 0x15400000;` preserves the UART pins.
* **Missing `<stdio.h>`:** `uart_driver.c` calls `sprintf()` inside `uart_tx_integer()` and `uart_tx_float()`. Include `<stdio.h>` in `header.h` or `uart_driver.c` if your compiler flags implicit declarations.
* **Buffer Size:** `uart_tx_float()` uses `s8 buf[10];` with `%f`, which outputs 6 decimal places by default and can overflow the 10-byte buffer. Increase `buf` (e.g., `buf[20]`) or use `%.2f`.
* **Leftover Filename / Comments:** The main file is named `main_pir.c` with a `//PIR give the digital input...` comment on `R_sense`, and the dry-state UART string currently reads `"PLAT DRY\r\n"`.
```[cite: 1, 2, 3, 4, 5]
