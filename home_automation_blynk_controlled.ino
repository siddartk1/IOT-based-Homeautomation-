/*************************************************************
Title         :   Home automation using blynk
Description   :   To control light's brigntness with brightness,monitor temperature , monitor water level in the tank through blynk app
Pheripherals  :   Arduino UNO , Temperature system, LED, LDR module, Serial Tank, Blynk cloud, Blynk App.
 *************************************************************/

// Template ID, Device Name and Auth Token are provided by the Blynk.Cloud
// See the Device Info tab, or Template settings

#define BLYNK_TEMPLATE_ID "TMPL3U3yamDyL"
#define BLYNK_TEMPLATE_NAME "home auto"
#define BLYNK_AUTH_TOKEN "PmA16EYgNaXgsM42tdjEcHoJ6b44IzMW"


// Comment this out to disable prints 
//#define BLYNK_PRINT Serial

#include <SPI.h>
#include <Ethernet.h>
#include <BlynkSimpleEthernet.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "main.h"
#include "temperature_system.h"
#include "ldr.h"
#include "serial_tank.h"

char auth[] = BLYNK_AUTH_TOKEN;
bool heater_sw, inlet_sw, outlet_sw,cooler_sw;
unsigned int tank_volume;

BlynkTimer timer;

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the LCD address to 0x27 for a 16 chars and 2 line display

// This function is called every time the Virtual Pin 0 state changes
/*To turn ON and OFF cooler based virtual PIN value*/
BLYNK_WRITE(COOLER_V_PIN)
{
  cooler_sw = param.asInt();
  if (cooler_sw){
    cooler_control(ON);
    lcd.setCursor(7,0);
    lcd.print("CO_LR ON ");
  }
  else{
    cooler_control(OFF);
    lcd.setCursor(7,0);
    lcd.print("CO_LR OFF");
  }
  
}
/*To turn ON and OFF heater based virtual PIN value*/
BLYNK_WRITE(HEATER_V_PIN )
{
  heater_sw = param.asInt();
  if (heater_sw){
    heater_control(ON);
    lcd.setCursor(7,0);
    lcd.print("HT_R ON");
  }
  else{
    heater_control(OFF);
    lcd.setCursor(7,0);
    lcd.print("HT_R OFF");
  }
}
/*To turn ON and OFF inlet vale based virtual PIN value*/
BLYNK_WRITE(INLET_V_PIN)
{
  //to read the values on the inlet pin
  inlet_sw = param.asInt();
  if (inlet_sw){
    enable_inlet();
    lcd.setCursor(7,1);
    lcd.print("IN_FL_ON");
  }
  else{
    disable_inlet();
    lcd.setCursor(7,1);
    lcd.print("IN_FL_OFF");
  }
}
/*To turn ON and OFF outlet value based virtual switch value*/
BLYNK_WRITE(OUTLET_V_PIN)
{
  outlet_sw = param.asInt ();
  if (outlet_sw){
    enable_outlet();
    lcd.setCursor(7,1);
    lcd.print("OT_Fl_ON");
  }
  else{
    disable_outlet();
    lcd.setCursor(7,1);
    lcd.print("OT_FL_OFF");
  }
}
/* To display temperature and water volume as gauge on the Blynk App*/  
void update_temperature_reading()
{
  // You can send any value at any time.
  // Please don't send more that 10 values per second.
  Blynk.virtualWrite(TEMPERATURE_GAUGE, read_temperature());
  Blynk.virtualWrite(WATER_VOL_GAUGE,volume());
}

/*To turn off the heater if the temperature raises above 35 deg C*/
void handle_temp(void)
{
  if((read_temperature() > float(35)) && heater_sw){
    heater_sw=0;
    heater_control(OFF);
    lcd.setCursor(7,0);
    lcd.print("HT_R OFF");

    // to print notification on the Blynk app
    Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "Temperature is above 35 degrees celsius\n");
    Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "Turning off the heater.\n");

    Blynk.virtualWrite(HEATER_V_PIN, 0);
  }
}

/*To control water volume above 2000ltrs*/
void handle_tank(void)
{
 //to check if the volume of the water is less than 2000ltrs then enable the inlet
 if((tank_volume < 2000) && (inlet_sw == 0))
 {
  enable_inlet();
  inlet_sw=1;
  //to print notification on CLCD
  lcd.setCursor(7,1);
  lcd.print("IN_FL_ON");
  // to print status on the terminal of blynk mobile app
  Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN,"Volume of water in the tank is less than 2000\n");
  Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "so turning on the inlet valve.\n");
  Blynk.virtualWrite(INLET_V_PIN,1);
 }

//IF tank is full and inlet valve is on then turn off the inlet valve
 if((tank_volume == 3000) && (inlet_sw == 1))
 {
  disable_inlet();
   inlet_sw =0;
   //to print notificatin on CLCD
  lcd.setCursor(7,1);
  lcd.print("IN_FL_OFF");
  // to print status on the terminal of Blynk mobile app
  Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "Water tank is full\n");
  Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "so turning off the inlet valve.\n" );
  Blynk.virtualWrite(INLET_V_PIN,0);
 }

}


void setup(void)
{
   //to config garden lights as output

   init_ldr();
   
   //intializing the cld
   lcd.init();
   //turn on the backlight
   lcd.backlight();
   //clear the screen
   lcd.clear();
   // to start writing from 1st position or to set cursor to first position
   lcd.home();
   
   //to display the string 
   lcd.setCursor(0, 0);
   lcd.print("T=");
   //to set cusor at secont line first position
   lcd.setCursor(0, 1);
   lcd.print("V=");

   // to connect to the Blynk Cloud
   Blynk.begin(auth);

   //to initialize temperature system
   init_temperature_system();

   //to intialize the serial tank
   init_serial_tank();
   
   //to update temperature to blynk app for every 0.5 secs
   timer.setInterval(500L,update_temperature_reading);

}

void loop(void) 
{
  Blynk.run();
  timer.run(); 
  brightness_control();
  //to read the temperature and display it on the clcd
  String temperature;
  temperature = String (read_temperature(), 2);
  
  lcd.setCursor(2,0);
  lcd.print(tank_volume);
  // to read the voulme of the water and display it on the clcd
  tank_volume = volume();
  lcd.setCursor(2,1);
  lcd.print(tank_volume);
  //to maintain the threshold temperature 
  handle_temp();
  handle_tank();
  
}
