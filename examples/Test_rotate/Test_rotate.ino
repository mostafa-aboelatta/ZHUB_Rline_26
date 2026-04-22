// ZHUB_Rline_26 - Test Rotate Function
// This example tests the rotate(speed, count, direction) function.
// It rotates the robot based on serial input pulses.
#include <ZHUB_Rline_26.h>

int pulseCount = 0;
bool rotateFlag = false;
int speed = 150;

void setup() 
{
  INITBOARD();
  
  Serial.println("ZHUB_Rline_26 Rotate Control Ready");
  Serial.println("Send nuber of pulse count to execute rotation (e.g., +ve for right, -ve for left)");
}

void loop() 
{
  if (Serial.available() > 0) 
  {
    pulseCount = Serial.parseInt();
    
    if (pulseCount != 0) 
    {
      Serial.print("Executing rotation with ");
      Serial.print(abs(pulseCount));
      Serial.println(" pulses");

      rotate(speed, abs(pulseCount), 'f'); // forward 
      //rotate(speed, abs(pulseCount), 'b'); // backward
      //rotate(speed, abs(pulseCount), 'r'); // right 
      //rotate(speed, abs(pulseCount), 'l'); // left
      
      Serial.println("Rotation complete!");
      pulseCount = 0;
    }
  }
}