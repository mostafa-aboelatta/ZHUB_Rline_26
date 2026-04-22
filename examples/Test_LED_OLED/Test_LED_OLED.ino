//ZHUB_Rline_26 - Test LED and OLED Functions 
//This example tests LED() and OLED() display functions.
#include <ZHUB_Rline_26.h>

int numLeds = 8;

void setup() 
{
  INITBOARD();
  
  // Welcome message on OLED
  Serial.println("LED and OLED Test");
  OLED("ZHUB Test", 0, 0);
  delay(2000);
}

void loop() 
{
  // === LED Tests ===
  
  // Test 1: Turn on all LEDs one by one
  OLED("LED: On Seq", 0, 0);
  Serial.println("LEDs ON - Sequential");

  for (int i = 1; i <= numLeds; i++) 
  {
    LED(i, ON);
    delay(200);
  }
  delay(1000);
  
  // Test 2: Turn off all LEDs one by one
  OLED("LED: Off Seq", 0, 0);
  Serial.println("LEDs OFF - Sequential");

  for (int i = 1; i <= numLeds; i++) 
  {
    LED(i, OFF);
    delay(200);
  }
  delay(1000);
  
  // Test 3: Blink all LEDs together
  OLED("LED: Blink", 0, 0);
  Serial.println("LEDs BLINK - All together");

  for (int j = 0; j < 5; j++) 
  {
    // All ON
    for (int i = 1; i <= numLeds; i++) 
    {
      LED(i, ON);
    }
    delay(300);

    // All OFF
    for (int i = 1; i <= numLeds; i++) 
    {
      LED(i, OFF);
    }
    delay(300);
  }
  
  // Test 4: Knight Rider effect
  OLED("LED: Knight", 0, 0);
  Serial.println("LEDs - Knight Rider");
  
  for (int cycle = 0; cycle < 3; cycle++) 
  {
    // Forward
    for (int i = 1; i <= numLeds; i++) 
    {
      LED(i, ON);
      delay(80);
      LED(i, OFF);
    }

    // Backward
    for (int i = numLeds - 1; i > 1; i--) 
    {
      LED(i, ON);
      delay(80);
      LED(i, OFF);
    }
  }
  
  // === OLED Tests ===
  
  // Test 5: Display string only
  Serial.println("OLED - String only");
  OLED("Hello!", 0, 0);
  delay(2000);
  
  // Test 6: Display string with value
  Serial.println("OLED - String + Value");
  for (int i = 0; i <= 100; i += 10) 
  {
    OLED("Count: ", i, 0, 0);
    delay(300);
  }
  
  // Test 7: Display value only
  Serial.println("OLED - Value only");
  for (int i = 100; i >= 0; i -= 10) 
  {
    OLED(i, 0, 0);
    delay(300);
  }
  
  // Test 8: Different positions
  Serial.println("OLED - Positions");
  OLED("Top Left", 0, 0);
  delay(1000);
  OLED("Middle", 4, 3);
  delay(1000);
  OLED("Bottom", 0, 7);
  delay(1000);
  
  OLED("Test Done!", 0, 3);
  Serial.println("Test complete! Restarting in 3 seconds...");
  delay(3000);
}
