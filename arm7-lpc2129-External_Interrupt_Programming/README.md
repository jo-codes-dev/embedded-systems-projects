# External Interrupt Programming Assignments (LPC2129)

A collection of bare-metal Embedded C applications for the **NXP LPC2129 (ARM7TDMI-S)** microcontroller demonstrating edge-triggered external interrupts (**`EINT0`** and **`EINT1`**) configured through the **Vectored Interrupt Controller (VIC)**. All interrupt service routines (ISRs) communicate events to the `main()` loop via `volatile` software flags—keeping LED, buzzer, ADC, and UART operations outside the ISR.

> **Simulation Note:** Proteus Design Suite does not include a native LPC2129 component model. These projects are simulated using the **NXP LPC2138**, which shares the exact same ARM7TDMI-S core, memory map, VIC, `EXTINT`/`EXTMODE`/`EXTPOLAR`, `UART0`, `ADC0`, `Timer0`, and GPIO registers.

---

## Assignments Included

| Q# | Project | Interrupt | Peripherals & Behavior | Source File |
| :- | :--- | :--- | :--- | :--- |
| Q1 | **Emergency Alert System** | `EINT1` (`P0.14`) | Active-LOW Red LED (`P0.17`) & Buzzer (`P0.21`) triggered via ISR flag | `main1.c` |
| Q2 | **Binary Pattern Display** | `EINT1` (`P0.14`) | Increments a counter on each press, displays 3-bit binary on Active-LOW LEDs (`P0.17`–`P0.19`), and logs over `UART0` (`9600` bps) | `main2.c` |
| Q3 | **Emergency Traffic Signal System** | `EINT1` (`P0.14`) | Sequences Red → Yellow → Green; 1st interrupt latches Red, 2nd resumes | `main3.c` |
| Q4 | **Password Verification System** | `EINT0` (`P0.16`) | Receives password over `UART0` (`9600` bps); Green = Granted, Red = Denied | `main4_password.c` |
| Q5 | **Interrupt-Based ADC Data Acquisition** | `EINT0` (`P0.16`) | Reads 10-bit ADC Channel 2 (`P0.29`) on interrupt & logs over `UART0` | `main5.c` |

---

## Hardware Pinout (`LPC2129` / `LPC2138`)

| Signal / Component | Port Pin | Direction / Mode | Function & Configuration |
| :--- | :--- | :--- | :--- |
| **`TXD0` / `RXD0`** | `P0.0` / `P0.1` | UART0 (`PINSEL0 \|= 0x05`) | Serial telemetry & password input at `9600` bps (8-N-1) |
| **`EINT1`** (Switch 1) | `P0.14` | External Interrupt 1 | Edge-triggered, falling-edge (`EXTMODE`, `EXTPOLAR = 0`) |
| **`EINT0`** (Switch 1) | `P0.16` | External Interrupt 0 (`PINSEL1 \|= (1<<0)`) | Edge-triggered, falling-edge (`EXTMODE = (1<<0)`, `EXTPOLAR = 0`) |
| **`red` / `led1`** | `P0.17` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON, `IOSET0` = OFF) |
| **`green` / `led2`** | `P0.18` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON, `IOSET0` = OFF) |
| **`yellow` / `led3`** | `P0.19` | GPIO Output (`IODIR0`) | Active-LOW (`IOCLR0` = ON, `IOSET0` = OFF) |
| **`buzzer`** | `P0.21` | GPIO Output (`IODIR0`) | Active-HIGH (`IOSET0` = ON, `IOCLR0` = OFF) |
| **`AD0.2`** (Analog Input) | `P0.29` | Analog Input | 10-bit ADC Channel 2 (`0`–`3.3 V`) |

---

## Project Files

```text
arm7-lpc2129-external-interrupts/
├── external_interrupts.uvproj   # Keil µVision project file
├── header.h                     # Pin macros, driver prototypes, and ISR declarations
├── delay.c                      # Timer0 blocking delay_ms() and delay_sec()
├── uart_driver.c                # UART0 init, TX/RX, binary, and float print helpers
├── adc_driver.c                 # 10-bit ADC0 initialization and channel read driver
├── eint0_driver.c               # EINT0 edge-triggered init and VIC configuration
├── eint1_driver.c               # EINT1 edge-triggered init and VIC configuration
├── main1.c                      # Q1: Emergency Alert System
├── main2.c                      # Q2: Binary Pattern Display
├── main3.c                      # Q3: Emergency Traffic Signal System
├── main4_password.c             # Q4: Password Verification System (default: "1234")
├── main5.c                      # Q5: Interrupt-Based ADC Data Acquisition
├── schematic.png                # Proteus simulation schematic
└── README.md
