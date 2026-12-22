# Automatic Serving Robot with Voice Controller

## Overview
This project is a mobile robot prototype intended for serving or carrying items.
The mobile base is controlled by voice commands recognized on an Android phone.
The phone sends short commands over Bluetooth to an HC-05 module, which passes
them to an Arduino UNO. The Arduino controls the DC motors through an L298N
motor driver.

> **Current implementation scope:** The included Arduino sketch implements
> Bluetooth voice-command movement of the robot base. A tray actuator, item
> dispensing system, obstacle avoidance, and automatic destination navigation
> are not implemented in the supplied code. Add those features only after
> selecting and wiring the required hardware.

## Features
- Voice-command interface through a compatible Android app
- Bluetooth serial communication using HC-05
- Forward, backward, left, right, and stop commands
- Motor control using Arduino UNO and L298N

## Hardware
See [`Components_List.txt`](Components-List.txt) for the component list.

## Pin connections

| L298N / Motor Driver | Arduino UNO |
|---|---:|
| ENA | D5 |
| IN1 | D6 |
| IN2 | D7 |
| ENB | D9 |
| IN3 | D10 |
| IN4 | D11 |

HC-05 serial connection:
- HC-05 TXD → Arduino RX (D0) when using hardware serial, with care.
- HC-05 RXD ← Arduino TX (D1) through an appropriate level shifter or divider.
- HC-05 VCC and GND → suitable module supply and common ground.

**Upload note:** Disconnect the HC-05 serial wires from D0/D1 while uploading
the sketch, then reconnect them. Alternatively, use SoftwareSerial and suitable
pins if you want to keep the Bluetooth module connected during uploads.

## Voice command mapping

| Spoken command configured in the app | Bluetooth character | Robot action |
|---|---|---|
| Forward | F | Move forward |
| Backward | B | Move backward |
| Left | L | Turn left |
| Right | R | Turn right |
| Stop | S | Stop |

The voice-recognition app must convert speech to the corresponding single
character and send it over the Bluetooth serial connection. The Arduino sketch
does not perform speech recognition itself.

## Uploading the code
1. Install Arduino IDE.
2. Open `Automatic_Serving_Robot.ino`.
3. Select **Arduino Uno** under Tools → Board.
4. Select the correct COM port.
5. Upload the sketch with HC-05 serial wires disconnected from D0/D1.
6. Reconnect HC-05 and pair it with the phone.
7. Configure the voice app to send F, B, L, R, and S.

## Safety and testing
- Test with the wheels raised before placing the robot on the floor.
- Keep hands clear of wheels and gears.
- Use a battery suitable for the motors and L298N; do not drive motors from
  the Arduino 5V pin.
- Ensure all grounds are common.
- Verify motor direction at low speed before carrying objects.
- Add a physical power switch and an accessible emergency stop.

## Repository files
- `Automatic_Serving_Robot.ino` – Arduino base movement code
- `Components_List.txt` – hardware list
- `Block_Diagram.jpeg` – system block diagram
- `Project_Working_Model_Frame.jpeg` – still image extracted from the supplied demo
- `README.md` – project guide

## Future improvements
- Add a tray/serving actuator after its type and wiring are finalized.
- Add obstacle detection and collision prevention.
- Add battery-level monitoring.
- Add a physical emergency-stop switch.
