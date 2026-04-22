// Basic Usage Example for ZHUB_Rline_26 Robot
// This example demonstrates how to use the basic functions of the ZHUB_Rline_26
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
  OLED("Ready!", 0, 0);
  delay(1000);
}

void loop() 
{
  // Read ultrasonic distance
  float distance = distance1();
  
  // Display on OLED
  OLED("Dist: ", distance, 0, 0);
  
  // Simple obstacle avoidance
  if (distance > 20) 
  {
    move(150, 150); 
    LED(1, ON);
    LED(2, OFF);
  } 
  else
  {
    STOP();
    LED(1, OFF);
    LED(2, ON);
    delay(300);
  }

}
