#include "ZHUB_Rline_26.h"

uint8_t color1[4];
uint8_t color2[4];
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servo5;
Servo servo6;
int state=0;

NewPing sonar1(ULTRASONIC_TRIG_1, ULTRASONIC_ECHO_1, MAX_DISTANCE);
NewPing sonar2(ULTRASONIC_TRIG_2, ULTRASONIC_ECHO_2, MAX_DISTANCE);
SoftWire sensor1(I2C_SDA_1, I2C_SCL_1);
SoftWire sensor2(I2C_SDA_2, I2C_SCL_2);

// Buffers for SoftWire communication
char swTxBuffer[16];
char swRxBuffer[16];
char sw2TxBuffer[16];
char sw2RxBuffer[16];

int buttonRead(int buttonNumber)
{
  switch(buttonNumber)
  {
    case 1:
      return digitalRead(BUTTON_1);
      break;
    case 2:
      return digitalRead(BUTTON_2);
      break;
    case 3:
      return digitalRead(BUTTON_3);
      break;
    case 4:
      return digitalRead(BUTTON_4);
      break;
    default:
      return -1; // Invalid button number
  }
}

int colorRead1 () 
{
  sensor1.beginTransmission(0x01); // Start communication with the sensor at address 0x01
  sensor1.write(0x42); //command byte to send prepare the sensor data command 
  sensor1.endTransmission(); // End the transmission
  sensor1.requestFrom(0x01, 4); // Request 4 bytes of data from the sensor

  for (int i = 0; i < 4; i++) 
  {
    color1[i] = sensor1.read();
  }
  return color1[0];
  }

  int colorRead2()
  {
  sensor2.beginTransmission(0x01); // Start communication with the sensor at address 0x01
  sensor2.write(0x42); //command byte to send prepare the sensor data command 
  sensor2.endTransmission(); // End the transmission
  sensor2.requestFrom(0x01, 4); // Request 4 bytes of data from the sensor

  for (int i = 0; i < 4; i++) 
  {
    color2[i] = sensor2.read();
  }
  return color2[0];
  }

void OLED(String str, int value, int x, int y) 
{
  Oled.clearDisplay();
  Oled.setFont(u8x8_font_chroma48medium8_r);
  Oled.setCursor(x, y);  // Set the Coordinates
  Oled.print(str);
  Oled.print(value);      // Print the Values
  Oled.refreshDisplay();  // Update the Display
  delay(10);
}

void OLED(String str, int x, int y) 
{
  Oled.clearDisplay();
  Oled.setFont(u8x8_font_chroma48medium8_r);
  Oled.setCursor(x, y);  // Set the Coordinates
  Oled.print(str);     
  Oled.refreshDisplay();  // Update the Display
  delay(10);
}

void OLED(int value, int x, int y) 
{
  Oled.clearDisplay();
  Oled.setFont(u8x8_font_chroma48medium8_r);
  Oled.setCursor(x, y);   // Set the Coordinates
  Oled.print(value);      // Print the Values
  Oled.refreshDisplay();  // Update the Display
  delay(10);
}

void LED(int LEDNumber, int indication) 
{
  switch(LEDNumber)
  {
    case 1:
      digitalWrite(LED_1, indication);
      break;
    case 2:
      digitalWrite(LED_2, indication);
      break;
    case 3:
      digitalWrite(LED_3, indication);
      break;
    case 4:
      digitalWrite(LED_4, indication);
      break;
    case 5:
      digitalWrite(LED_5, indication);
      break;
    case 6:
      digitalWrite(LED_6, indication);
      break;
    case 7:
      digitalWrite(LED_7, indication);
      break;
    case 8:
      digitalWrite(LED_8, indication);
      break;
    default:
      return; // Invalid LED number
  }
}

void move(int speed1, int speed2) 
{
  if(speed1>255) speed1=255;

  if (speed1 == 0) {
    analogWrite(MOTOR_1_PWM, 255);
    digitalWrite(MOTOR_1_A, HIGH);
    digitalWrite(MOTOR_1_B, HIGH);
  } else if (speed1 > 0) {
    digitalWrite(MOTOR_1_A, HIGH);
    digitalWrite(MOTOR_1_B, LOW);
    analogWrite(MOTOR_1_PWM, speed1);
  } else {
    digitalWrite(MOTOR_1_A, LOW);
    digitalWrite(MOTOR_1_B, HIGH);
    analogWrite(MOTOR_1_PWM, speed1 * -1);
  }

  if(speed2>255) speed2=255;

  if (speed2 == 0) {
    analogWrite(MOTOR_2_PWM, 255);
    digitalWrite(MOTOR_2_A, HIGH);
    digitalWrite(MOTOR_2_B, HIGH);

  } else if (speed2 > 0) {
    digitalWrite(MOTOR_2_A, HIGH);
    digitalWrite(MOTOR_2_B, LOW);
    analogWrite(MOTOR_2_PWM, speed2);
  } else {
    digitalWrite(MOTOR_2_A, LOW);
    digitalWrite(MOTOR_2_B, HIGH);
    analogWrite(MOTOR_2_PWM, speed2 * -1);
  }
}

void rotate(int speed, int count , char direction)
{
  if(speed < 0) speed = speed * -1;
  state=0;
  move(0,0);
  attachInterrupt(digitalPinToInterrupt(MOTOR_1_ENCODER), encoder, FALLING);
  Serial.println("ATTACHED");
  if(speed > 0)
  {
    if(direction == 'R' || direction == 'r')
    {
      RIGHT(speed, speed); 
      Serial.println("ROTATING RIGHT");
    }
    else if(direction == 'L' || direction == 'l')
    {
      LEFT(speed, speed); 
      Serial.println("ROTATING LEFT");
    }
    else if(direction == 'F' || direction == 'f')
    {
      FORWARD(speed); 
      Serial.println("MOVING FORWARD");
    }
    else if(direction == 'B' || direction == 'b')
    {
      BACKWARD(speed); 
      Serial.println("MOVING BACKWARD");
    }
  }
  else
  { 
    detachInterrupt(digitalPinToInterrupt(MOTOR_1_ENCODER));
    return;
  }
  while(state<count)
  {
    Serial.print("State: ");
    Serial.println(state);
  };
    
  move(0,0);
  detachInterrupt(digitalPinToInterrupt(MOTOR_1_ENCODER));
  Serial.println("DEATTACHED");

}
void encoder()
{
 state++;
}



void FORWARD(int speed)
{
  if(speed <0) speed = speed * -1;
  if(speed >255) speed = 255;
  if (speed == 0) 
  {
  digitalWrite(MOTOR_1_A, HIGH);
  digitalWrite(MOTOR_1_B, HIGH);
  analogWrite(MOTOR_1_PWM, speed);

  digitalWrite(MOTOR_2_A, HIGH);
  digitalWrite(MOTOR_2_B, HIGH);
  analogWrite(MOTOR_2_PWM, speed);
  } 
  else 
  {
  digitalWrite(MOTOR_1_A, HIGH);
  digitalWrite(MOTOR_1_B, LOW);
  analogWrite(MOTOR_1_PWM, speed);

  digitalWrite(MOTOR_2_A, HIGH);
  digitalWrite(MOTOR_2_B, LOW);
  analogWrite(MOTOR_2_PWM, speed);
  }
  //Serial.println("FORWARD");
}
void BACKWARD(int speed)
{
  if(speed < 0) speed = speed * -1;
  if(speed >255) speed = 255;


  if (speed == 0) 
  {
    digitalWrite(MOTOR_1_A, HIGH);
    digitalWrite(MOTOR_1_B, HIGH);
    analogWrite(MOTOR_1_PWM, speed);

    digitalWrite(MOTOR_2_A, HIGH);
    digitalWrite(MOTOR_2_B, HIGH);
    analogWrite(MOTOR_2_PWM, speed);
  } 
  else 
  {
    digitalWrite(MOTOR_1_A, LOW);
    digitalWrite(MOTOR_1_B, HIGH);
    analogWrite(MOTOR_1_PWM, speed);

    digitalWrite(MOTOR_2_A, LOW);
    digitalWrite(MOTOR_2_B, HIGH);
    analogWrite(MOTOR_2_PWM, speed);
  }
  //Serial.println("BACKWARD");
}
void LEFT(int speed1, int speed2)
{
  if(speed1 <0) speed1 = speed1 * -1;
  if(speed2 <0) speed2 = speed2 * -1;
  if(speed1 >255) speed1 = 255;
  if(speed2 >255) speed2 = 255;


  digitalWrite(MOTOR_1_A, LOW);
  digitalWrite(MOTOR_1_B, HIGH);
  analogWrite(MOTOR_1_PWM, speed1);

  digitalWrite(MOTOR_2_A, HIGH);
  digitalWrite(MOTOR_2_B, LOW);
  analogWrite(MOTOR_2_PWM, speed2);
  //Serial.println("TURNING LEFT");
}
void RIGHT(int speed1, int speed2)
{
  if(speed1 <0) speed1 = speed1 * -1;
  if(speed2 <0) speed2 = speed2 * -1;
  if(speed1 >255) speed1 = 255;
  if(speed2 >255) speed2 = 255;


  digitalWrite(MOTOR_1_A, HIGH);
  digitalWrite(MOTOR_1_B, LOW);
  analogWrite(MOTOR_1_PWM, speed1);

  digitalWrite(MOTOR_2_A, LOW);
  digitalWrite(MOTOR_2_B, HIGH);
  analogWrite(MOTOR_2_PWM, speed2);
  //Serial.println("TURNING RIGHT");
}
void STOP()
{
  digitalWrite(MOTOR_1_A, HIGH);
  digitalWrite(MOTOR_1_B, HIGH);
  analogWrite(MOTOR_1_PWM, 255);

  digitalWrite(MOTOR_2_A, HIGH);
  digitalWrite(MOTOR_2_B, HIGH);
  analogWrite(MOTOR_2_PWM, 255);
  //Serial.println("STOP");
}

float distance1() 
{
  float distance = sonar1.ping_cm();
  return distance;
}

float distance2() 
{
  float distance = sonar2.ping_cm();
  return distance;
}

float BATTERY() 
{
  int sensorValue = analogRead(Battery_Voltage);
  float voltage = sensorValue * (10.0 / 1023.0);
  return voltage;
}


void INITBOARD() 
{
  Serial.begin(9600);
  //LEDs
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);
  pinMode(LED_4, OUTPUT);
  pinMode(LED_5, OUTPUT);
  pinMode(LED_6, OUTPUT);
  pinMode(LED_7, OUTPUT);
  pinMode(LED_8, OUTPUT);

  LED(LED_1, OFF);
  LED(LED_2, OFF);
  LED(LED_3, OFF);
  LED(LED_4, OFF);
  LED(LED_5, OFF);
  LED(LED_6, OFF);
  LED(LED_7, OFF);
  LED(LED_8, OFF);

  //Motor1
  pinMode(MOTOR_1_PWM, OUTPUT);  
  pinMode(MOTOR_1_A, OUTPUT);    
  pinMode(MOTOR_1_B, OUTPUT); 
  pinMode(MOTOR_1_ENCODER, INPUT_PULLUP);   

  //Motor2
  pinMode(MOTOR_2_PWM, OUTPUT);  
  pinMode(MOTOR_2_A, OUTPUT);    
  pinMode(MOTOR_2_B, OUTPUT);
  pinMode(MOTOR_2_ENCODER, INPUT_PULLUP);      

  //push buttons
  pinMode(BUTTON_1, INPUT);
  pinMode(BUTTON_2, INPUT);
  pinMode(BUTTON_3, INPUT);
  pinMode(BUTTON_4, INPUT);

  //ultrasonic 1
  pinMode(ULTRASONIC_TRIG_1, OUTPUT);
  pinMode(ULTRASONIC_ECHO_1, INPUT);

  //ultrasonic 2
  pinMode(ULTRASONIC_TRIG_2, OUTPUT);
  pinMode(ULTRASONIC_ECHO_2, INPUT);

  //servo
  servo1.attach(SERVO_1);
  servo2.attach(SERVO_2);
  servo3.attach(SERVO_3);
  servo4.attach(SERVO_4);
  servo5.attach(SERVO_5);
  servo6.attach(SERVO_6);

  //oled
  Oled.begin();
  Oled.setFlipMode(true);

  //cytron
  pinMode(CYTRON_S1, INPUT);
  pinMode(CYTRON_S2, INPUT);
  pinMode(CYTRON_S3, INPUT);
  pinMode(CYTRON_S4, INPUT);
  pinMode(CYTRON_S5, INPUT);
  pinMode(CYTRON_CALIB, OUTPUT);

  //yahboom grayscale
  pinMode(SELECT_0, OUTPUT);
  pinMode(SELECT_1, OUTPUT);
  pinMode(SELECT_2, OUTPUT);
  pinMode(OUT, INPUT);

  //yahboom 8 channel ir
  pinMode(YAHBOOM_S1, INPUT);
  pinMode(YAHBOOM_S2, INPUT);
  pinMode(YAHBOOM_S3, INPUT);
  pinMode(YAHBOOM_S4, INPUT);
  pinMode(YAHBOOM_S5, INPUT);
  pinMode(YAHBOOM_S6, INPUT);
  pinMode(YAHBOOM_S7, INPUT);
  pinMode(YAHBOOM_S8, INPUT);
  pinMode(YAHBOOM_CALIB, OUTPUT);
  pinMode(YAHBOOM_REST, OUTPUT);

  //control
  pinMode(Battery_Voltage, INPUT);

  //hi-tech color sensor
  sensor1.setRxBuffer(swTxBuffer, sizeof(swTxBuffer));
  sensor1.setTxBuffer(swRxBuffer, sizeof(swRxBuffer));
  sensor2.setRxBuffer(sw2TxBuffer, sizeof(sw2TxBuffer));
  sensor2.setTxBuffer(sw2RxBuffer, sizeof(sw2RxBuffer));
  sensor1.begin();
  sensor2.begin();
  
}