#include "ldr.h"
#include "Arduino.h"
#include "main.h"

void init_ldr(void)
{
   pinMode(GARDEN_LIGHT, OUTPUT);
   
}
void brightness_control(void)
{
  unsigned int ldr_val;
  ldr_val = analogRead(LDR_SENSOR);
  //read light intensity from LDR sensor
  //scaling down 0 to 1023 -> 255 to 0
  ldr_val=(1023-ldr_val)/4;
  //scale down
  // to assign duty cycle to LED based on LDR vaule
  analogWrite(GARDEN_LIGHT ,ldr_val);
  delay(100);
}
