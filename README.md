# TestNanoSerial3 — HC-12 Transmitter Test

Simple PlatformIO sketch that periodically transmits the string `"NETSAP"` over
433 MHz using an HC-12 wireless serial module connected to an Arduino Nano.
Part of the larger Tank Project RF communication stack.

---

## Hardware

### Microcontroller — Arduino Nano (ATmega328P, new bootloader)

| Spec | Value |
|------|-------|
| MCU | ATmega328P |
| Clock | 16 MHz |
| Operating voltage | 5 V |
| Flash | 32 KB |
| SRAM | 2 KB |
| Digital I/O | 14 pins (6 PWM) |
| Bootloader | Optiboot (new, 115 200 baud) |
| PlatformIO board ID | `nanoatmega328new` |

### Distance Sensor — HC-SR04 (Ultrasonic)

| Spec | Value |
|------|-------|
| Supply voltage | 5 V DC |
| Measuring range | 2 cm – 400 cm |
| Accuracy | ±3 mm |
| Trigger input | 10 µs HIGH pulse |
| Echo output | HIGH pulse proportional to distance |
| Logic level | 5 V |

---

### Wireless Transmitter — HC-12 (433 MHz)

| Spec | Value |
|------|-------|
| Frequency | 433.4 – 473.0 MHz |
| Supply voltage | 3.2 V – 5.5 V DC |
| Default baud rate | 9 600 bps |
| Default channel | CH001 (433.4 MHz) |
| Default TX power | 100 mW (20 dBm) |
| Interface | UART (3.3 V logic levels, 5 V tolerant) |
| Antenna | External wire or SMA (included) |
| Range (open air) | up to ~1 000 m (FU3 mode) |

---

## Wiring / Cabling

```
Arduino Nano                    HC-12 Module
─────────────────               ─────────────────
5V  ──────────────────────────► VCC
GND ──────────────────────────► GND
D2  (SoftwareSerial RX) ◄────── TXD
D3  (SoftwareSerial TX) ──────► RXD
                                SET   (leave floating = normal operation)
                                ANT   (attach wire antenna, ~17 cm for 433 MHz)

Arduino Nano                    HC-SR04 Module
─────────────────               ─────────────────
5V  ──────────────────────────► VCC
GND ──────────────────────────► GND
D6  (TRIG, Output)    ────────► TRIG
D7  (ECHO, Input)     ◄──────── ECHO

D5  (Output) ─── 220 Ω ─── LED ─── GND   (TX activity indicator)
```

### Pin-by-pin detail

| Arduino Nano Pin | Direction | Connected to | Notes |
|-----------------|-----------|--------------|-------|
| 5V | Power out | HC-12 VCC | HC-12 accepts 3.2–5.5 V |
| 5V | Power out | HC-SR04 VCC | HC-SR04 requires 5 V |
| GND | Ground | HC-12 GND, HC-SR04 GND | Common ground required |
| D2 | Input (SW Serial RX) | HC-12 TXD | Data received from HC-12 |
| D3 | Output (SW Serial TX) | HC-12 RXD | Data sent to HC-12 |
| D5 | Output | LED + 220 Ω to GND | Blinks on each transmit cycle |
| D6 | Output (TRIG) | HC-SR04 TRIG | 10 µs pulse to start measurement |
| D7 | Input (ECHO) | HC-SR04 ECHO | Pulse width = time of flight |
| — | — | HC-12 SET | Leave unconnected for normal TX/RX mode |
| — | — | HC-12 ANT | Connect ~17 cm wire for best range |

> **Important:** HC-12 logic levels are 3.3 V. The Arduino Nano outputs 5 V on
> its TX line (D3). The HC-12 RXD pin is documented as 5 V tolerant, but for
> long-term reliability a voltage divider (two resistors: 10 kΩ + 20 kΩ) or a
> level-shifter between D3 and HC-12 RXD is recommended.

---

## Firmware Behaviour

```
Loop (every ~1 second):
  1. D5 LED → HIGH  (500 ms)
  2. D5 LED → LOW
  3. HC-12.println("NETSAP")   — send identifier string over 433 MHz
  4. measureDistance()         — 10 µs TRIG pulse, read ECHO pulse width
  5. Serial.println(distance)  — print result to USB console in cm
  6. Delay 500 ms
```

- HC-12 baud rate: **9 600** (factory default, no AT command needed)
- Console baud rate: **9 600** (`Serial.begin(9600)`)
- SoftwareSerial is used for HC-12 because the hardware UART (D0/D1) is
  reserved for USB programming / console output.
- Distance formula: `duration_µs / 58.0 = cm` (round-trip at 343 m/s)
- Timeout: 30 ms → prints `"out of range"` for objects beyond ~5 m

---

## Build & Flash (PlatformIO)

```bash
# Build
pio run

# Upload (auto-detect port)
pio run --target upload

# Monitor serial output (USB)
pio device monitor --baud 9600
```

---

## Project Structure

```
TestNanoSerial3/
├── src/
│   └── main.cpp        # Main sketch
├── include/            # Header files (empty)
├── lib/                # Local libraries (empty)
├── platformio.ini      # PlatformIO config (board: nanoatmega328new)
└── README.md           # This file
```
