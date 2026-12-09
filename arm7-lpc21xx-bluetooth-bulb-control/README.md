# Dual-Mode Bluetooth & Manual Bulb Control (LPC2129)

A bare-metal Embedded C home automation controller developed for the **NXP LPC2129 (ARM7TDMI-S)** microcontroller. The system controls four loads across two rooms and supports switching between **Bluetooth UART control** (default) and **physical manual switches** via a dedicated mode push button.

> **Simulation Note:** Proteus Design Suite does not include a native LPC2129 component model. This project is simulated using the **NXP LPC2138**, which shares the exact same ARM7TDMI-S core, memory map, GPIO (`P0.0`–`P0.20`), `UART0`, and `Timer0` registers.

---

## Key Features

* **Default Bluetooth Mode:** Boots directly into wireless serial control over `UART0` (`9600` bps, 8-N-1) for room-by-room load switching via an HC-05 Bluetooth module or Virtual Serial Terminal.
* **Instant Hardware Mode Override:** Polls `mode_sw` (`P0.12`) inside the `uart_rx()` wait loop, returning `-1` so pressing the mode switch exits Bluetooth mode immediately from any menu level and activates Manual Mode.
* **Timer0 Switch Debouncing:** Uses `Timer0` (`delay_ms(20)`) to filter mechanical contact bounce on `mode_sw`.
* **Modular Bare-Metal Architecture:** Separated into header definitions (`header_bt.h`), peripheral drivers (`drivers.c`), room/mode state machines (`room_driver.c`), and application entry (`main.c`).

---

## Hardware Pinout (`LPC2129` / `LPC2138`)

| Signal / Component | Port Pin | Direction | Electrical & Logic Configuration |
| :--- | :--- | :--- | :--- |
| **Bluetooth RXD** | `P0.0` (`TXD0`) | Output | Connected to HC-05 `RXD` / Virtual Terminal `RXD` |
| **Bluetooth TXD** | `P0.1` (`RXD0`) | Input | Connected to HC-05 `TXD` / Virtual Terminal `TXD` |
| **`mode_sw`** | `P0.12` | Input | Active-LOW switch with `10 kΩ` pull-up to `+3.3V` (`0` = Switch Mode) |
| **`r1_sw1`** (Room 1 Switch 1) | `P0.13` | Input | Active-LOW switch with `10 kΩ` pull-up to `+3.3V` (`0` = ON, `1` = OFF) |
| **`r1_sw2`** (Room 1 Switch 2) | `P0.14` | Input | Active-LOW switch with `10 kΩ` pull-up to `+3.3V` (`0` = ON, `1` = OFF) |
| **`r2_sw1`** (Room 2 Switch 1) | `P0.15` | Input | Active-LOW switch with `10 kΩ` pull-up to `+3.3V` (`0` = ON, `1` = OFF) |
| **`r2_sw2`** (Room 2 Switch 2) | `P0.16` | Input | Active-LOW switch with `10 kΩ` pull-up to `+3.3V` (`0` = ON, `1` = OFF) |
| **`r1_bulb1`** (Room 1 Bulb 1) | `P0.17` | Output | Active-HIGH (`IOSET0` = ON, `IOCLR0` = OFF) |
| **`r1_bulb2`** (Room 1 Bulb 2) | `P0.18` | Output | Active-HIGH (`IOSET0` = ON, `IOCLR0` = OFF) |
| **`r2_bulb1`** (Room 2 Bulb 1) | `P0.19` | Output | Active-HIGH (`IOSET0` = ON, `IOCLR0` = OFF) |
| **`r2_bulb2`** (Room 2 Bulb 2) | `P0.20` | Output | Active-HIGH (`IOSET0` = ON, `IOCLR0` = OFF) |

---

## Project Files

```text
lpc2129-bluetooth-bulb-control/
├── header_bt.h       # Pin macros, fixed-width typedefs, and function prototypes
├── main.c            # GPIO direction/initial state setup, UART init, mode loop
├── drivers.c         # Timer0 delay_ms(), UART0 init, TX, and switch-aware RX
├── room_driver.c     # Bluetooth menu handlers, manual switch control, debounce
├── schematic.png     # Proteus simulation schematic
└── README.md
