#include <RH_ASK.h>
#include <SPI.h>

#define SPEED_PIN A2 
#define DIR_PIN A3 
#define ANALOG_BUTTON_PIN A4 

//Default values when axis not actioned 
#define SPEED_CORRECTION 510
#define DIR_CORRECTION -15
	 
struct button { 
	 byte pressed = 0; 
}; 
	 
struct analog { 
	 short speed, dir; 
	 
	 button button; 
};

RH_ASK rf_driver;

char msg[8]; // 3 speed digits + 3 dir digits + 1 button pressed + null terminator

void setup()
{
    rf_driver.init();
    pinMode(ANALOG_BUTTON_PIN, INPUT_PULLUP);
    Serial.begin(9600);
}

void loop()
{
    analog analog; 
	 
	 analog.speed = -(map(analogRead(SPEED_PIN), 0, 1023, 0, 510) - SPEED_CORRECTION); 
	 analog.dir = map(analogRead(DIR_PIN), 0, 1023, 0, 180) - DIR_CORRECTION; 
	 analog.button.pressed = isAnalogButtonPressed(ANALOG_BUTTON_PIN); 


    snprintf(msg, sizeof(msg), "%03d%03d%1d", analog.speed, analog.dir, analog.button.pressed);
    Serial.println(msg);

    rf_driver.send((uint8_t *)msg, strlen(msg));
    rf_driver.waitPacketSent();

    delay(15);
}
	 
bool isAnalogButtonPressed(int pin) 
{ 
	 return digitalRead(pin) == 0; 
}
