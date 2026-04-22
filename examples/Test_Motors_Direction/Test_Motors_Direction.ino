//ZHUB_Rline_26 - Test Motors using Direction Functions
//This example tests motors using FORWARD(), BACKWARD(), LEFT(), RIGHT(), STOP() 
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
  Serial.println("Motor Test - Direction Functions");
  delay(2000);
}

void loop() 
{
  // Forward
  Serial.println("FORWARD at speed 150");
  FORWARD(150);
  delay(2000);
  
  // Stop
  Serial.println("STOP");
  STOP();
  delay(1000);
  
  // Backward
  Serial.println("BACKWARD at speed 150");
  BACKWARD(150);
  delay(2000);
  
  // Stop
  Serial.println("STOP");
  STOP();
  delay(1000);
  
  // Turn Left
  Serial.println("LEFT - speed1: 150, speed2: 150");
  LEFT(150, 150);
  delay(1000);
  
  // Stop
  Serial.println("STOP");
  STOP();
  delay(1000);
  
  // Turn Right
  Serial.println("RIGHT - speed1: 150, speed2: 150");
  RIGHT(150, 150);
  delay(1000);
  
  // Stop
  Serial.println("STOP");
  STOP();
  delay(1000);
  
  // Gradual turn left (different speeds)
  Serial.println("Gradual LEFT - speed1: 100, speed2: 200");
  LEFT(100, 200);
  delay(1500);
  
  // Gradual turn right (different speeds)
  Serial.println("Gradual RIGHT - speed1: 200, speed2: 100");
  RIGHT(200, 100);
  delay(1500);
  
  // Final stop
  Serial.println("STOP");
  STOP();
  
  Serial.println("Test complete! Restarting in 3 seconds...");
  delay(3000);
}
