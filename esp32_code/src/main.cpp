#define HIDE_SECURITY_ISSUES



#include "qwiic.h"
Qwiic qwiic;

#include <Adafruit_NeoPixel.h>
#define PIN 2
Adafruit_NeoPixel pixels(1, PIN, NEO_GRB + NEO_KHZ800);

esp_sleep_wakeup_cause_t wakeup_reason;

#include <arduino.h>
#include "conf.h"
#include "modes/reset_mode.h"
#include "modes/setup_mode.h"
#include "modes/normal_mode.h"
#include "modes/continuous_mode.h"
#include "credentials.h"

void go_mode(uint mode){
  switch (mode)
  {
  case 2:
    Serial.println(F("Mode: setup"));
    //loop indefinitely
    setup_mode();
    break;
  case 3:
    Serial.println(F("Mode: normal"));
    //debug with continuous mode
    #ifdef CONTINUOUS_MODE
      continuous_mode();
    #else
      normal_mode();
    #endif
    //loop indefinitely
    break;
  default:
    Serial.println("Mode: " + String(mode));
    Serial.println(F("Mode: reset"));
    reset_mode();
    break;
  }
  Serial.println(F("Out of mode"));
  // Restart ESP
  ESP.restart();
}


/*
Method to print the reason by which ESP32
has been awaken from sleep
*/
void print_wakeup_reason(){

  wakeup_reason = esp_sleep_get_wakeup_cause();

  switch(wakeup_reason)
  {
    case ESP_SLEEP_WAKEUP_EXT0 : Serial.println("Wakeup caused by external signal using RTC_IO"); break;
    case ESP_SLEEP_WAKEUP_EXT1 : Serial.println("Wakeup caused by external signal using RTC_CNTL"); break;
    case ESP_SLEEP_WAKEUP_TIMER : Serial.println("Wakeup caused by timer"); break;
    case ESP_SLEEP_WAKEUP_TOUCHPAD : Serial.println("Wakeup caused by touchpad"); break;
    case ESP_SLEEP_WAKEUP_ULP : Serial.println("Wakeup caused by ULP program"); break;
    default : Serial.printf("Wakeup was not caused by deep sleep: %d\n",wakeup_reason); break;
  }
}

void setup()
{
  Serial.begin(921600); // Start serial, to output debug data
  while (!Serial)
    ; // Wait for user to open terminal
  Serial.println(F("Serial connected"));

  //Print the wakeup reason for ESP32
  print_wakeup_reason();

  //initialize the RGB LED
  pixels.begin();
  pixels.clear();
  pixels.setBrightness(255);
  pixels.setPixelColor(0, pixels.Color(255, 255, 255));
  pixels.show();

  preferences.begin("credentials", false);
  //preferences.clear();
  //preferences.putInt("mode", 1);
  unsigned int reboots = preferences.getUInt("reboots", 0);
  unsigned int mode = preferences.getUInt("mode", 0);

  if (reboots == 0)
  {
    Serial.println(F("First run, setting up"));
    preferences.putUInt("reboots", 1);
    preferences.putUInt("RebAtReset", 1);
    mode=1;    
  }
  else
  {
    Serial.println(F("Not first run"));
    Serial.println("Reboots: " + String(reboots));
    Serial.println("Reboots at last reset: " + String(preferences.getUInt("RebAtReset", 0)));
    preferences.putUInt("reboots", reboots+1);
    mode=3;
  }
  preferences.end();

  go_mode(mode);
}



void loop()
{
  delay(500);
}
