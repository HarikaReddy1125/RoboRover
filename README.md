# Autonomous Robot Car Using Arduino, L293D and Ultrasonic Sensor

An obstacle-avoiding robot car using an Arduino UNO, L293D dual H-bridge motor driver, HC-SR04 ultrasonic sensor, SG90 servo motor and two DC geared motors.

## Features

- Measures the distance to obstacles using an HC-SR04 ultrasonic sensor.
- Moves forward when the path is clear.
- Stops and reverses when an obstacle is detected.
- Scans left and right using a servo-mounted ultrasonic sensor.
- Turns toward the side with the greater measured distance.

## Components Required

| Component | Quantity |
|---|---:|
| Arduino UNO | 1 |
| L293D 16-pin motor driver IC or compatible breakout board | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| SG90 servo motor | 1 |
| DC geared motors | 2 |
| 2WD robot chassis and wheels | 1 set |
| Suitable motor battery pack | 1 |
| Regulated 5V servo supply (recommended) | 1 |
| Jumper wires, switch and mounting hardware | As required |
| Breadboard or IC socket (if using the bare IC) | 1 |

## Circuit Connections

The pinout below assumes a **bare 16-pin L293D IC**. If using a motor-driver module or shield, check its printed labels and board documentation; module terminal layouts may differ.

### L293D to Arduino UNO

| L293D pin | Function | Connection |
|---|---|---|
| 1 | Enable 1,2 | Arduino D5 (PWM) |
| 2 | Input 1 | Arduino D7 |
| 3 | Output 1 | Left motor terminal 1 |
| 4 | Ground | Common GND |
| 5 | Ground | Common GND |
| 6 | Output 2 | Left motor terminal 2 |
| 7 | Input 2 | Arduino D8 |
| 8 | Motor supply (Vcc2) | External motor supply positive |
| 9 | Enable 3,4 | Arduino D6 (PWM) |
| 10 | Input 3 | Arduino D9 |
| 11 | Output 3 | Right motor terminal 1 |
| 12 | Ground | Common GND |
| 13 | Ground | Common GND |
| 14 | Output 4 | Right motor terminal 2 |
| 15 | Input 4 | Arduino D10 |
| 16 | Logic supply (Vcc1) | Arduino regulated 5V |

### HC-SR04 to Arduino UNO

| HC-SR04 pin | Arduino pin |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | D12 |
| ECHO | D11 |

### SG90 servo to Arduino UNO

| Servo wire | Connection |
|---|---|
| Brown/black | Common GND |
| Red | Regulated 5V external supply |
| Orange/yellow | Arduino D3 |

### Power and wiring notes

- Connect all grounds together: Arduino GND, L293D GND, motor supply negative and servo supply GND.
- The L293D pin 8 is the motor supply input; pin 16 is the logic supply input. Do not interchange them.
- Do not power DC motors or the servo directly from the Arduino 5V pin.
- Use a motor supply within the motor and L293D ratings. Check the L293D datasheet for its operating voltage and current limits; it is not suitable for motors that exceed those limits.
- Use a regulated 5V supply capable of handling the servo's current demand.
- Place the L293D on a breadboard or socket if using the bare IC, and confirm pin 1 orientation from its notch/dot before wiring.
- If a motor turns in the wrong direction, swap that motor's two output wires or reverse its direction logic in the sketch.

## Software Requirements

- Arduino IDE
- Arduino Servo library (normally included with Arduino IDE)

## How to Upload

1. Download or clone this repository.
2. Open `Autonomous_Robot_Car_L293D.ino` in Arduino IDE.
3. Connect Arduino UNO to your computer using USB.
4. Select **Tools → Board → Arduino AVR Boards → Arduino UNO** (menu wording may vary).
5. Select the correct COM port under **Tools → Port**.
6. Click **Verify** to compile.
7. Click **Upload** to transfer the sketch.
8. Power the robot from its correctly rated battery supply and test it in an open area under supervision.

## How It Works

1. The ultrasonic sensor measures the distance in front of the robot.
2. If the distance is greater than the safety threshold (20 cm), the robot moves forward.
3. If an obstacle is within the threshold, the robot stops and reverses.
4. The servo turns the ultrasonic sensor left and right to measure both directions.
5. The robot turns toward the direction with the greater measured distance.
6. The process repeats continuously.

## Adjustments

In the Arduino sketch, adjust:

```cpp
const int SAFE_DISTANCE = 20;  // obstacle threshold in centimeters
const int MOTOR_SPEED = 180;   // PWM speed from 0 to 255
```

Turning and reversing delays may need adjustment for your chassis, motor speed and battery voltage.

## Limitations and Safety

- This is a basic obstacle-avoidance prototype, not a mapping or path-planning robot.
- Ultrasonic readings may be unreliable on soft, angled, narrow or irregular surfaces.
- The sketch treats a missing ultrasonic echo as open space (400 cm). For a fail-safe design, change this behavior to stop the robot when no echo is received.
- Test at low speed in a clear area and supervise the robot during operation.
- Check motor current, battery voltage and L293D temperature. Stop testing if the driver overheats.

## License

This project is shared under the MIT License. See `LICENSE`.
