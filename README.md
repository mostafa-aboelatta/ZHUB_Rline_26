# ZHUB_Rline_26

ZHUB_Rline_26 is an Arduino library for the ZHUB Rline 26 robotics board. It bundles the common control functions needed to drive the robot, read onboard sensors, control LEDs and servos, and display text on the OLED.

Maintainer: Mustafa Aboelatta  
GitHub: [mostafa-aboelatta](https://github.com/mostafa-aboelatta)

## Features

- Dual motor control with "move(speed1,speed2)" or " FORWARD(speed), BACKWARD(speed), LEFT(speed1,speed2), RIGHT(speed1,speed2), STOP() " and speed control
- Encoder-based rotation using `rotate()`
- Button reading helper for 4 onboard buttons
- 8 onboard LED control helpers
- Two ultrasonic distance sensors
- Two Hi-Tech color sensors over SoftWire
- OLED helper functions
- Six servo outputs
- Battery voltage reading helper
- Support for Cytron and Yahboom line/IR sensor headers defined in the library

## Requirements

- Arduino Mega or Mega 2560 class board
- Arduino IDE 2.x or compatible Arduino IDE
- Required libraries:
  - NewPing
  - Servo
  - SoftWire
  - Arduino_SensorKit

## Installation

1. Download or clone this library into your Arduino libraries folder.
2. Restart Arduino IDE.
3. Install the required dependencies from the Library Manager.
4. Open one of the examples from `File > Examples > ZHUB_Rline_26`.

## Quick Start

A minimal sketch looks like this:

```cpp
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
}

void loop() 
{
  
}
```

## Board Initialization

Call `INITBOARD()` once in `setup()` before using any motors, sensors, LEDs, servos, or the OLED.

What it configures:

- Serial at 9600 baud
- LED pins as outputs
- Motor driver pins and encoder inputs
- Buttons as inputs
- Ultrasonic sensor pins
- Servo objects
- OLED display
- Cytron and Yahboom sensor headers
- SoftWire buses for the color sensors

## API Reference

### Motor control

- `move(int speed1, int speed2)`
  - Controls both motors independently.
  - Positive values move forward.
  - Negative values move backward.
  - `0` applies brake.
  - Range: `-255` to `255`.

- `FORWARD(int speed)`
- `BACKWARD(int speed)`
- `LEFT(int speed1, int speed2)`
- `RIGHT(int speed1, int speed2)`
- `STOP()`

### Encoder rotation

- `rotate(int speed, int count, char direction = 'f')`
  - Rotates or moves the robot until the encoder pulse count reaches `count`.
  - `direction` supports:
    - `'f'` or `'F'` for forward
    - `'b'` or `'B'` for backward
    - `'r'` or `'R'` for right
    - `'l'` or `'L'` for left
  - `count` is the target encoder pulse count.

### LEDs

- `LED(int LEDNumber, int indication)`
  - `LEDNumber` ranges from `1` to `8`.
  - `indication` is typically `ON` or `OFF`.

### Buttons

- `int buttonRead(int buttonNumber)`
  - Reads buttons `1` through `4`.
  - Returns the digital read value of the selected button.

### OLED display

- `OLED(String str, int value, int x, int y)`
- `OLED(String str, int x, int y)`
- `OLED(int value, int x, int y)`

Notes:

- `x` and `y` are display coordinates used by the Arduino_SensorKit OLED object.
- The display is cleared before each write.

### Sensors

- `float distance1()`
- `float distance2()`
  - Returns the ultrasonic distance in centimeters.

- `int colorRead1()`
- `int colorRead2()`
  - Reads the Hi-Tech color sensor data and returns the first byte.

- `float BATTERY()`
  - Reads the battery voltage from the analog input.

## Pin Map

The library uses these default pin assignments:

### Motors

- Motor 1 PinOut 
    MOTOR_1_A   `4`
    MOTOR_1_B   `3`
    MOTOR_1_PWM `2`
    MOTOR_1_ENCODER  `18`

- Motor 2 PinOut 
    MOTOR_2_A   `6`
    MOTOR_2_B   `7`
    MOTOR_2_PWM `5`
    MOTOR_2_ENCODER  `19`

### Servos

- Servo_1: `13`
- Servo_2: `12`
- Servo_3: `11`
- Servo_4: `10`
- Servo_5: `9`
- Servo_6: `8`

### Ultrasonic sensors

- Sensor 1: trigger `29`, echo `27`
- Sensor 2: trigger `23`, echo `25`

### LEDs

- LED 1: `30`
- LED 2: `32`
- LED 3: `34`
- LED 4: `36`
- LED 5: `37`
- LED 6: `35`
- LED 7: `33`
- LED 8: `31`

### Buttons

- Button 1: `48`
- Button 2: `46`
- Button 3: `50`
- Button 4: `52`

### Power and analog inputs

- Battery voltage: `A0`
- Yahboom grayscale output: `A1`
- Cytron calibration: `44`
- Yahboom calibration: `A6`
- Yahboom rest: `A7`

## Included Examples

- `BasicUsage` - simple obstacle-avoidance style demo using ultrasonic distance, LEDs, and OLED output
- `Test_Buttons` - checks the four onboard buttons
- `Test_ColorSensor` - reads the color sensors
- `Test_LED_OLED` - tests LEDs and OLED output
- `Test_Motors_Direction` - tests motor direction helpers
- `Test_Motors_move` - exercises `move()` with forward, backward, turn, and brake behavior
- `Test_rotate` - demonstrates encoder-based rotation control
- `Test_Ultrasonic` - reads ultrasonic distance sensors

## Example Workflow

1. Call `INITBOARD()` in `setup()`.
2. Use `move()`, `LED()`, `OLED()`, or sensor helpers in `loop()`.

## Notes

- The library is designed for Arduino Mega-class hardware.
- `rotate()` depends on the motor encoder and interrupt pin configuration.
- If you change wiring, update the pin definitions in `ZHUB_Rline_26.h`.

