//ZHUB_Rline_26 - Test Motors using move() function
//This example tests both motors using the move(speed1, speed2) function.
//Positive speed = forward, Negative speed = backward, 0 = brake
//Speed range: -255 to 255
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
  Serial.println("Motor Test - move() Function");
}

void loop() 
{
  // Both motors forward
  Serial.println("Both motors FORWARD");
  move(150, 150);
  delay(2000);
  
  // Both motors backward
  Serial.println("Both motors BACKWARD");
  move(-150, -150);
  delay(2000);
  
  // Turn right (left motor forward, right motor backward)
  Serial.println("Turning RIGHT");
  move(150, -150);
  delay(1000);
  
  // Turn left (left motor backward, right motor forward)
  Serial.println("Turning LEFT");
  move(-150, 150);
  delay(1000);
  
  // Spin clockwise
  Serial.println("Spin CLOCKWISE");
  move(200, -200);
  delay(1500);
  
  // Stop (brake)
  Serial.println("STOP (Brake)");
  move(0, 0);
  delay(2000);
  
  // Variable speed test
  Serial.println("Speed ramp up...");
  for (int speed = 0; speed <= 255; speed += 25) 
  {
    move(speed, speed);
    Serial.print("Speed: ");
    Serial.println(speed);
    delay(500);
  }
  
  // Stop
  move(0, 0);
  Serial.println("Test complete! Restarting in 3 seconds...");
  delay(3000);
}
