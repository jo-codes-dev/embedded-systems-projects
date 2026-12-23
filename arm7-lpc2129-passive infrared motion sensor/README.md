# Motion-Based Security Alert System (LPC21xx / HC-SR501)

A bare-metal embedded C project for the **LPC21xx** microcontroller family (ARM7) that monitors motion using an **HC-SR501 PIR sensor**, displays real-time status on a **16x2 character LCD (4-bit mode)**, logs alerts over **UART0**, and drives visual and audible indicators.

---

## Features

* **PIR Motion Detection:** Polls the digital output of the HC-SR501 sensor on **`P0.5`**.
* **LCD Display:** Shows startup banner (`Monitor Detection`), motion alerts (`MOTION DETECTED` / `NO MOTION`), and LED status on a 16x2 LCD in 4-bit mode.
* **Serial Telemetry:** Transmits alert messages and hardware status over **UART0 at 9600 baud**.
* **Alert Indicators:** Drives a **Red LED**, **Green LED**, and **Buzzer** to indicate intruder/motion vs. clear states.
* **Hardware Delay:** Uses **Timer0 (`T0PR`, `T0TC`, `T0TCR`)** for millisecond delays.

---

## File Structure

| File | Description |
| :--- | :--- |
| `main_pir.c` | Main application loop, PIR polling (`M_sense`), LED/buzzer control, LCD updates, and UART logging. |
| `lcd_driver.c` | 4-bit mode LCD initialization (`lcd_init`), command (`lcd_cmd`), data (`lcd_data`), and string (`lcd_string`) drivers. |
| `uart_driver.c` | Timer0 millisecond delay (`delay_ms`), UART0 initialization (`uart_init`), and TX/RX helper functions. |
| `adc_driver.c` | ADC initialization (`adc_init`) and single-channel polling read (`adc_read`) included in the workspace. |
| `header.h` | *(Expected header)* Pin definitions (`red`, `green`, `buzzer`), custom typedefs (`u32`, `s32`, `u16`, `u8`, `s8`, `f32`), and function prototypes. |

---

## Hardware Connections

* **HC-SR501 PIR Sensor (OUT):** Connected to **`P0.5`** (`(IOPIN0 >> 5) & 1`).
* **16x2 LCD (4-bit mode on Port 1):**
  * **RS:** `P1.17` (`1 << 17`)
  * **RW:** `P1.18` (`1 << 18`)
  * **EN:** `P1.19` (`1 << 19`)
  * **Data (D4–D7):** `P1.20`–`P1.23` (`lcd_pins = 0x7f << 17`)
* **Red LED, Green LED & Buzzer:** Configured as outputs on Port 0 (`IODIR0 |= red | green | buzzer`).
  * **Motion Detected:** `IOCLR0 = red;` | `IOSET0 = green | buzzer;` *(Red LED is active-low; Buzzer is active-high)*.
  * **No Motion:** `IOCLR0 = green | buzzer;` | `IOSET0 = red;` *(Green LED is active-low; Buzzer is off)*.
* **UART0:** Configured via `PINSEL0 = 0x05` (TXD0 / RXD0) at **9600 baud**.

---

## Operation

1. **Initialization:** Sets Port 0 directions and initial states (`red` and `green` set high/off, `buzzer` cleared/off), initializes **UART0 at 9600 baud** and the **LCD**, prints `Monitor Detection` on the LCD, and sends `Motion detector sensor` over UART0.
2. **Polling Loop (`while(1)`):**
   * **When `M_sense` is High (Motion Detected):** Clears the LCD, displays `MOTION DETECTED` and `red LED ON`, turns on the Red LED (active-low) and Buzzer, turns off the Green LED, and logs `MOTION DETECTED`, `INTRUDER / MOTION ALERT`, and `status: red LED:ON | green LED:OFF | buzzer : ON` over UART0.
   * **When `M_sense` is Low (No Motion):** Clears the LCD, displays `NO MOTION` and `green LED ON`, turns on the Green LED (active-low), turns off the Red LED and Buzzer, and logs `NO MOTION`, `AREA CLEAR`, and `status: red LED:OFF | green LED:ON | buzzer : OFF` over UART0.
   * Waits **100 ms** (`delay_ms(100)`) between polls.

---

## Important Code Notes

* **`VPBDIV` Clock Assumption:** `uart_init()` handles `VPBDIV` values `0` (15 MHz), `1` (60 MHz), and `2` (30 MHz), while `delay_ms()` hardcodes `T0PR = 15000 - 1` (assuming a 15 MHz PCLK for 1 ms ticks).
* **`PINSEL0` Overwrite:** `uart_init()` assigns `PINSEL0 = 0x05;` directly, which clears any previously configured bits on `PINSEL0`. If you integrate `adc_driver.c`, keep `uart_init(9600)` before `adc_init()`.
* **Missing `<stdio.h>`:** `uart_driver.c` calls `sprintf()` inside `uart_tx_integer()` and `uart_tx_float()`. Ensure `<stdio.h>` is included in `header.h` or `uart_driver.c`.
* **Buffer Size:** `uart_tx_float()` uses `s8 buf[10];` with `%f`, which can overflow the 10-byte buffer. Consider enlarging `buf` or using `%.2f`.
* **LCD Flicker:** Because `lcd_cmd(0x01)` (clear display) is called on every iteration of the `while(1)` loop with a `100 ms` delay, the LCD may visibly flicker unless you only update when the motion state changes.
```[cite: 1, 2, 3, 4]
