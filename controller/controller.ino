#include <RH_ASK.h>      
#include <SPI.h>  

RH_ASK rf_driver;

int buttonPin = 2;
const char *msg = "0";
 
void setup()
{
    // Initialize ASK Object
    rf_driver.init();
    pinMode(buttonPin, INPUT_PULLUP);
    Serial.begin(9600);
}
 
void loop()
{  
    int button = digitalRead(buttonPin);
    if (button == LOW){
        msg = "1";
    }
    else {
        msg = "0";
    }
    Serial.println(msg);
    rf_driver.send((uint8_t *)msg, strlen(msg));
    rf_driver.waitPacketSent();
}
