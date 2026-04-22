//ZHUB_Rline_26 - Test Button Read Function
//This example tests the Button_Read(enter buttonNumber) function.
//buttonNumber: 1-4 
//Press buttons 1-4 to see response on Serial and LEDs.
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
  Serial.println("Button Test");
  Serial.println("Press buttons 1-4 to test");
  Serial.println("==========================");
  
  // Turn off all LEDs initially
  LED(1, OFF);
  LED(2, OFF);
  LED(3, OFF);
  LED(4, OFF);
}

void loop() 
{
  // Read all buttons
  int btn1 = buttonRead(1);
  int btn2 = buttonRead(2);
  int btn3 = buttonRead(3);
  int btn4 = buttonRead(4);
  
  // Button 1
  if (btn1 == HIGH) 
  {
    Serial.println("Button 1 PRESSED");
    LED(1, ON);
    LED(2, ON);
    OLED("BTN 1", 0, 0);
  } 
  else 
  {
    LED(1, OFF);
    LED(2, OFF);
  }
  
  // Button 2
  if (btn2 == HIGH) 
  {
    Serial.println("Button 2 PRESSED");
    LED(3, ON);
    LED(4, ON);
    OLED("BTN 2", 0, 0);
  } 
  else 
  {
    LED(3, OFF);
    LED(4, OFF);
  }
  
  // Button 3
  if (btn3 == HIGH) 
  {
    Serial.println("Button 3 PRESSED");
    LED(5, ON);
    LED(6, ON);
    OLED("BTN 3", 0, 0);
  } 
  else 
  {
    LED(5, OFF);
    LED(6, OFF);
  }
  
  // Button 4
  if (btn4 == HIGH) 
  {
    Serial.println("Button 4 PRESSED");
    LED(7, ON);
    LED(8, ON);
    OLED("BTN 4", 0, 0);
  } 
  else 
  {
    LED(7, OFF);
    LED(8, OFF);
  }
  
  // If no button pressed, show waiting message
  if (btn1 == LOW && btn2 == LOW && btn3 == LOW && btn4 == LOW) 
  {
    OLED("Waiting...", 0, 0);
  }

}
