//ZHUB_Rline_26 - Test Ultrasonic Sensors
//This example tests distance1() and distance2() functions.
//Displays distance readings on Serial and OLED.
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
  Serial.println("Ultrasonic Sensor Test");
  Serial.println("======================");
}

void loop() 
{
  // Read both ultrasonic sensors
  float d1 = distance1();
  float d2 = distance2();
  
  // Print to Serial
  Serial.print("Sensor 1: ");
  if (d1 == 0) 
  {
    Serial.println("Out of range");
  } 
  else 
  {
    Serial.print(d1);
    Serial.println(" cm");
  }
  
  Serial.print("Sensor 2: ");
  if (d2 == 0) 
  {
    Serial.println("Out of range");
  } 
  else 
  {
    Serial.print(d2);
    Serial.println(" cm");
  }
  Serial.println();
  
  // Display on OLED
  OLED("D1:", (int)d1, 0, 0);
  OLED("D2:", (int)d2, 0, 1);
  
  if (d1 < 15) 
  {
    // Very close - all LEDs on
    LED(1, ON);
    LED(2, ON);
    LED(3, ON);
    LED(4, ON);
    LED(5, ON);
    LED(6, ON);
    LED(7, ON);
    LED(8, ON);
    Serial.println("WARNING: Very close!");
  } 
  else if (d1 > 15) 
  {
    // Far - all LEDs off
    LED(1, OFF);
    LED(2, OFF);
    LED(3, OFF);
    LED(4, OFF);
    LED(5, OFF);
    LED(6, OFF);
    LED(7, OFF);
    LED(8, OFF);
  } 

  
  // Obstacle detection example
  if (d1 > 0 && d1 < 20) 
  {
    Serial.println("OBSTACLE DETECTED on Sensor 1!");
  }
  if (d2 > 0 && d2 < 20) 
  {
    Serial.println("OBSTACLE DETECTED on Sensor 2!");
  }
}

