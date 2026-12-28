# 433 MHz Wireless Signal Loss Alarm

**[Open Live Interactive Demo](https://dipanr705-12.github.io/wireless-signal-loss-alarm/)** · [Wokwi Simulation](https://wokwi.com/projects/484633242224675841)

Two separate Arduino Uno / classic Nano boards with a 433 MHz ASK/OOK transmitter and receiver pair, plus an interactive browser simulator.

## Simulator Preview

![Two-System 433 MHz Wireless Signal Loss Alarm Simulator](images/simulator-preview.jpg)

## How it works
The **Moving Unit** broadcasts a 4-byte `PING` packet roughly twice per second using RadioHead (`RH_ASK`, 2000 bps). The **Alarm Unit** listens for valid `PING` packets; if none arrive for 3 seconds (`TIMEOUT_MS = 3000`), its active buzzer turns on (`D8` HIGH). A valid `PING` turns the buzzer off.

## Interactive Simulator
Open the **[Live Demo](https://dipanr705-12.github.io/wireless-signal-loss-alarm/)** (or `index.html` locally in any browser) to test the two independent wireless systems:
- Drag **System 1 (Moving Unit — Arduino Uno + 433 MHz TX)** and **System 2 (Alarm Unit — Arduino Uno + 433 MHz RX + Buzzer)** with zero wires between them.
- Watch animated 433 MHz `RH_ASK` frames validated with real CRC-16-CCITT (`0xF0B8` valid residue).
- Toggle **Wall Obstacle**, **RF Noise / Packet Drop**, **Corrupt Next CRC**, **Power ON/OFF** on either unit, and **Buzzer Sound**.
- View separate Serial Monitors, both Arduino sketches, and the wiring table.

## Components

| Arduino Uno (×2) | 433 MHz ASK/OOK TX & RX Modules (×1 pair) |
| :---: | :---: |
| <img src="images/arduino-uno.png" alt="Arduino Uno" width="240" /> | <img src="images/rf-433mhz-modules.jpg" alt="433 MHz ASK/OOK Transmitter and Receiver Modules" width="240" /> |

*(Also needed: 1× active high buzzer module, 2× USB cables / separate power sources, and jumper wires.)*

## Wiring Reference

![Two-Board 433 MHz TX/RX Wiring Reference](images/wiring-diagram.jpg)

> **Note:** The illustration above shows the general two-board TX/RX layout using Arduino Leonardo boards. When building this project with the provided Arduino Uno / Nano sketches, follow the exact pin connections in the tables below (`TX DATA → D12`, `RX DATA → D11`, `Buzzer S/IN → D8`).

### Moving Unit / Transmitter
| Pin | Connection |
| --- | --- |
| `TX VCC` | `5V` (if rated for 5 V) |
| `TX GND` | Arduino GND |
| `TX DATA` | Arduino `D12` |

### Alarm Unit / Receiver & Buzzer
| Pin | Connection |
| --- | --- |
| `RX VCC` | `5V` (if rated for 5 V) |
| `RX GND` | Arduino GND |
| `RX DATA` | Arduino `D11` |
| `Buzzer S / IN` | Arduino `D8` |
| `Buzzer VCC` | Supply matching module rating |
| `Buzzer GND` | Arduino GND |

## Hardware Files
- `MovingUnit/MovingUnit.ino` — Transmitter sketch (`TX DATA` → `D12`)
- `AlarmUnit/AlarmUnit.ino` — Receiver & alarm sketch (`RX DATA` → `D11`, `Buzzer S/IN` → `D8`, `D10` left unconnected)

## Distance Limitation
Real 433 MHz ASK/OOK modules only detect whether messages arrive—they do not measure distance. A guaranteed 5 m cutoff cannot be achieved because walls, antennas, power, and interference change link range. For a measured 5 m threshold, use UWB or another ranging sensor.
