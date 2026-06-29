# Smart Railway Gate System

An intelligent GSM-based automatic railway gate controller built on the **LPC2129 microcontroller**. The system detects an approaching train using IR sensors, automatically closes the crossing gate, displays a status message on an LCD, and sends an SMS alert to a configured number — all without human intervention.

---

## Hardware Components

| Component | Description |
|---|---|
| **LPC2129** | ARM7TDMI-S 32-bit microcontroller (main controller) |
| **SIM800C** | GSM module for sending SMS alerts via UART |
| **L293D** | Motor driver IC for controlling the gate motor |
| **16×2 LCD** | Alphanumeric display for real-time status messages |
| **IR Sensor (×2)** | Infrared sensors to detect train arrival and departure |

---

## How It Works

1. **Idle State** — The LCD displays `NO TRAIN CROSS THE ROAD`. The gate remains open.
2. **Train Detected (IR Sensor 1 triggered)** — The system:
   - Closes the railway gate via the L293D motor driver
   - Displays `TRAIN CROSSING / GATE CLOSED` on the LCD
   - Sends an SMS: `TRAIN CROSSING GATE CLOSED` to the configured number
3. **Train Passed (IR Sensor 2 triggered)** — The system:
   - Opens the railway gate
   - Displays `TRAIN PASSED / GATE OPEN` on the LCD
   - Sends an SMS: `TRAIN PASSED GATE OPEN` to the configured number
4. The system then loops back to the idle state.

---

## Pin Configuration (LPC2129 Port 0)

| Pin | Direction | Function |
|---|---|---|
| P0.2 | Output | LCD RS (Register Select) |
| P0.3 | Output | LCD EN (Enable) |
| P0.4–P0.11 | Output | LCD Data Bus (D0–D7) |
| P0.12 | Input | IR Sensor 1 (Train Arrival) |
| P0.13 | Input | IR Sensor 2 (Train Departure) |
| P0.14 | Output | Gate Motor Control (L293D) |
| P0.15 | Output | Motor Direction Pin 1 |
| P0.16 | Output | Motor Direction Pin 2 |
| P0.0–P0.1 | UART0 | TX/RX for SIM800C (GSM Module) |

---

## GSM / SMS Configuration

The SIM800C module communicates over **UART0** at **9600 baud** using AT commands.

**AT Command Sequence (on each event):**
```
AT
ATE0
AT+CMGF=1          (Set SMS to text mode)
AT+CMGS="<number>" (Recipient phone number)
<message text>
<Ctrl+Z (0x1A)>    (Send the SMS)
```

To change the alert number, update the phone number string in `mini.c`:
```c
sms("AT+CMGs=\"+916383102675\"\r\n");
```
Replace `+916383102675` with your desired number.

---

## LCD Messages

| System State | Line 1 | Line 2 |
|---|---|---|
| Startup / Scrolling Title | `RAIL GUARD: INTELLIGENT GSM` | `BASED AUTOMATIC RAILWAY GATE` |
| Idle | `NO TRAIN` | `CROSS THE ROAD` |
| Train Crossing | `TRAIN CROSSING` | `GATE CLOSED` |
| Train Passed | `TRAIN PASSED` | `GATE OPEN` |

---

## File Structure

```
├── mini.c       # Main application logic (event loop, SMS alerts, gate control)
└── support.c    # Driver functions: LCD, UART/SMS, delay timer, display messages
```

### `mini.c`
Contains the main loop that polls IR sensors, triggers gate actions, controls motor direction signals, and sends SMS alerts.

### `support.c`
Contains all peripheral driver functions:
- `start()` — Initializes GPIO, LCD, and UART0
- `lcd(c, d)` — Sends a command or character to the 16×2 LCD
- `sms(char*)` — Transmits an AT command string over UART0 to the GSM module
- `delay(n)` — Timer0-based millisecond delay
- `title()`, `pass()`, `train()`, `notrain()` — LCD display routines for each state

---

## Building & Flashing

1. Set up the **Keil MDK** or **LPC-Link** toolchain for LPC2100 series.
2. Add both `mini.c` and `support.c` to your project (support.c is included directly via `#include "support.c"`).
3. Include the `lpc21xx.h` header from your device pack.
4. Compile and flash to the LPC2129 via JTAG or ISP (In-System Programming).

---

## Notes

- The timer delay uses **Timer0 with a prescaler of 14999** (assuming a 15 MHz peripheral clock). Adjust `T0PR` if your clock speed differs.
- The UART baud rate is set by `U0DLL = 97` with PCLK = 15 MHz, giving approximately **9600 baud**.
- The gate motor toggle uses a 5-second delay (`delay(5000)`) before fully releasing the motor pins — adjust as needed for your gate mechanism.
