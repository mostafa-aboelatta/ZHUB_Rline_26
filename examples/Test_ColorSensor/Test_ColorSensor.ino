//ZHUB_Rline_26 - Test Color Sensor Function 
//This example tests the Color_Read() function.
//It reads color values from both sensors and displays them on Serial and OLED.
//sensors values stored in color1[] and color2[] arrays, color1[0] and color2[0] are the main color values.
#include <ZHUB_Rline_26.h>

void setup() 
{
  INITBOARD();
  
  Serial.println("Color Sensor Test");
  Serial.println("==================");
}

void loop() 
{
  // Read color sensors
  int color1= colorRead1();
  int color2= colorRead2();
  
  // Print Sensors values
  Serial.println("-----------------------");
  Serial.print("color1 "); Serial.print(color1);
  Serial.print("\tcolor2: "); Serial.println(color2);
  
  
  // Display on OLED (Sensor 1)
  OLED("color1", color1, 0, 0);
  OLED("color2", color2, 0, 1);

}

