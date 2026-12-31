# GSM Based Smart Irrigation System using LPC2129 (ARM7)

An automated smart irrigation system built on the **NXP LPC2129 (ARM7TDMI)** microcontroller. It continuously monitors soil moisture levels, automatically controls a DC water pump, provides local status updates via a 16×2 LCD, LEDs, and a buzzer, and sends/receives real-time SMS alerts using a GSM module.

---

## Features

- **Automatic Soil Sensing:** Continuously monitors soil condition (Wet / Dry) using a digital soil moisture sensor.
- **Automated Pump Control:** Automatically switches the water pump ON when the soil becomes dry and turns it OFF once the soil is wet again.
- **GSM SMS Alerts:** Sends automatic SMS notifications (`SOIL DRY PUMP ON` / `SOIL WET PUMP OFF`) to the configured mobile number.
- **Remote Status Query:** Send `*STATUS#` via SMS to receive the current soil and pump status.
- **Local Display & Alerts:** Displays real-time soil and pump status on a **16×2 LCD**, with **Green/Red LEDs** for visual indication and a **buzzer** for audible dry-soil alerts.
- **Manual Override:** Includes a push-button switch connected to external interrupt **EINT0** (`P0.16`) to manually turn the pump ON.

---

## Hardware Components Used

| Component | Description / Role |
| :--- | :--- |
| **LPC2129 Microcontroller** | ARM7TDMI 32-bit core (12 MHz clock); central controller |
| **Soil Moisture Sensor** | Digital input detecting wet (`0`) or dry (`1`) soil |
| **GSM Module** | UART0 communication at 9600 baud (8N1) for SMS alerts and queries |
| **16×2 LCD Display** | 4-bit interface mode displaying real-time soil and pump status |
| **DC Motor & L293D Driver** | Drives the water pump automatically or manually |
| **Green & Red LEDs** | Green (`WET`) and Red (`DRY`) visual status indicators |
| **Buzzer** | Active-low audible alert when the soil becomes dry |
| **Push Button Switch** | Connected to `EINT0` for manual pump activation |

---

## Pin Mapping (LPC2129)

| Peripheral / Signal | LPC2129 Pin | Direction | Notes |
| :--- | :--- | :--- | :--- |
| GSM Module Tx / Rx | `P0.0` / `P0.1` | Output / Input | UART0 (9600 baud, 8N1) |
| LCD Data (`D4`–`D7`) | `P0.2` – `P0.5` | Output | 4-bit interface mode |
| LCD `RS` (Register Select) | `P0.6` | Output | Command / Data selection |
| LCD `E` (Enable) | `P0.7` | Output | Latch pulse |
| DC Motor / Pump (`MOT_ON`) | `P0.8` | Output | Via L293D motor driver |
| Green LED (`LED_G`) | `P0.9` | Output | ON when soil is wet |
| Red LED (`LED_R`) | `P0.10` | Output | ON when soil is dry |
| Buzzer (`BUZZ`) | `P0.11` | Output | Active-low alert |
| Soil Moisture Sensor (`MOI_SEN`) | `P0.12` | Input | `0` = Wet, `1` = Dry |
| Manual Pump Switch | `P0.16` | Input | External Interrupt `EINT0` |

---

## Repository Structure

```text
├── main.c                        # Main application loop, state logic, and EINT0 ISR
├── header.h                      # Pin definitions and header inclusions
├── delay.h                       # Timer0-based second and millisecond delay routines
├── LCD_funs.h                    # 16x2 LCD driver functions (4-bit mode)
├── UART.c                        # UART0 configuration, transmit, and receive drivers
├── GSM.c                         # GSM AT-command initialization and SMS send functions
├── Startup.s                     # ARM7 startup assembly code for LPC21xx
├── GSM_BASED_IRR_SYSTEM.uvproj   # Keil uVision project file
└── README.md                     # Project documentation
```

---

## How to Build & Flash

1. **Open the Project:** Launch **Keil uVision** and open `GSM_BASED_IRR_SYSTEM.uvproj`.
2. **Update Phone Number:** In `GSM.c`, replace the recipient number in `AT+CMGS` with your target mobile number:
   ```c
   UART0_STRING("AT+CMGS=\"+91XXXXXXXXXX\"\r\n");
   ```
3. **Build:** Press `F7` (or **Project → Build Target**) to compile and generate the `.hex` file.
4. **Flash to LPC2129:** Use **Flash Magic** (or `LPC210x_ISP.EXE`) to upload the generated `.hex` file to your LPC2129 board via UART/ISP.
5. **Power Up:** Connect the GSM module (with a valid SIM card), soil moisture sensor, LCD, L293D motor driver, LEDs, buzzer, and manual switch, then power on the system.

---

## Usage

- **Automatic Mode:** Insert the soil moisture sensor into the soil.
  - **Wet Soil:** Green LED ON, LCD shows `SOIL STAT: WET` / `PUMP STAT: OFF`.
  - **Dry Soil:** Red LED ON, buzzer sounds, pump turns ON, LCD shows `SOIL STAT: DRY` / `PUMP STAT: ON`, and an SMS alert is sent.
- **SMS Status Check:** Send `*STATUS#` from your mobile phone to the GSM module's SIM number to receive the current soil and pump state.
- **Manual Pump ON:** Press the push-button switch connected to `P0.16` (`EINT0`) to manually start the pump.

---

## Applications

- Agricultural fields and automated farm irrigation
- Home gardens, lawns, and potted plants
- Nurseries and greenhouses
- Water conservation and remote monitoring setups

## Author

**Kumaraguruvel D** · GitHub: (https://github.com/KUMARAGURUVEL1)