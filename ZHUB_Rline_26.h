// ZHUB_Rline_26.h
#ifndef ZHUB_RLINE_26_H
#define ZHUB_RLINE_26_H

#include <Arduino.h>
#include <Wire.h>
#include <SoftWire.h>
#include <EEPROM.h>
#include <NewPing.h>
#include <Servo.h>
#include "Arduino_SensorKit.h"

// Motor 1 Pin Definitions
#define MOTOR_1_A   4
#define MOTOR_1_B   3
#define MOTOR_1_PWM 2
#define MOTOR_1_ENCODER  18

// Motor 2 Pin Definitions
#define MOTOR_2_A   6
#define MOTOR_2_B   7
#define MOTOR_2_PWM 5
#define MOTOR_2_ENCODER  19

// Servo Pin Definitions
#define SERVO_1 13
#define SERVO_2 12
#define SERVO_3 11
#define SERVO_4 10
#define SERVO_5 9
#define SERVO_6 8

// I2C Pin Definitions
#define I2C_SDA_1 26
#define I2C_SCL_1 28
#define I2C_SDA_2 22
#define I2C_SCL_2 24

// Sensor Pin Definitions
#define TX_PIN 17
#define RX_PIN 16

// Ultrasonic Sensor Pin Definitions
#define ULTRASONIC_TRIG_1 29
#define ULTRASONIC_ECHO_1 27
#define ULTRASONIC_TRIG_2 23
#define ULTRASONIC_ECHO_2 25

// LED Pin Definitions
#define LED_1 30
#define LED_2 32
#define LED_3 34
#define LED_4 36
#define LED_5 37
#define LED_6 35
#define LED_7 33
#define LED_8 31

// Button Pin Definitions
#define BUTTON_1 48
#define BUTTON_2 46
#define BUTTON_3 50
#define BUTTON_4 52

// Yahboom 8-Channel IR Sensor Pin Definitions
#define YAHBOOM_CALIB A6
#define YAHBOOM_REST  A7
#define YAHBOOM_S1    A8
#define YAHBOOM_S2    A9
#define YAHBOOM_S3    A10
#define YAHBOOM_S4    A11
#define YAHBOOM_S5    A12
#define YAHBOOM_S6    A13
#define YAHBOOM_S7    A14
#define YAHBOOM_S8    A15

// Yahboom Grayscale Sensor Pin Definitions
#define SELECT_0 53
#define SELECT_1 51
#define SELECT_2 49
#define OUT      A1

// Cytron 5-Channel IR Sensor Pin Definitions
#define CYTRON_CALIB 44
#define CYTRON_S1    53
#define CYTRON_S2    51
#define CYTRON_S3    49
#define CYTRON_S4    47
#define CYTRON_S5    45

// Control 
#define ON 1
#define OFF 0
#define MAX_DISTANCE 200
#define Battery_Voltage A0

// Global Arrays    // "This variable EXISTS, look for it elsewhere"
extern uint8_t color1[4];
extern uint8_t color2[4];
extern Servo servo1;
extern Servo servo2;
extern Servo servo3;
extern Servo servo4;
extern Servo servo5;
extern Servo servo6;
extern NewPing sonar1;
extern NewPing sonar2;
extern SoftWire sensor1;
extern SoftWire sensor2;
extern int state;

// Buffers for SoftWire communication
extern char swTxBuffer[16];
extern char swRxBuffer[16];
extern char sw2TxBuffer[16];
extern char sw2RxBuffer[16];



class ZHUB_Rline_26 
{
  public:
    ZHUB_Rline_26() {}  // Empty constructor
    
  private:

};

void INITBOARD();
int colorRead1 ();
int colorRead2 ();
int buttonRead(int buttonNumber) ;
void OLED(String str, int value, int x, int y); // X range: 0 to 15 , Y range: 0 to 7
void OLED(String str, int x, int y) ;
void OLED(int value, int x, int y) ;
void LED(int LEDNumber, int inication) ;
void move(int Speed1, int Speed2) ;
void rotate(int speed, int count, char direction = 'f');
void encoder();
void FORWARD(int speed );
void BACKWARD(int speed );
void LEFT(int speed1, int speed2);
void RIGHT(int speed1, int speed2);
void STOP() ;
float distance1() ;
float distance2() ;
float BATTERY() ;

#endif