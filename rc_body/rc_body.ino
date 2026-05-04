#include <RH_ASK.h>      
#include <SPI.h>  

RH_ASK rf_driver;

int ledPin = 2;
int buttonState = LOW;
String str_out;

int motor1pin1 = 3;
int motor1pin2 = 4;

int motor2pin1 = 5;
int motor2pin2 = 6;
 
void setup()
{
    // Initialize ASK Object
    rf_driver.init();
    pinMode(ledPin, OUTPUT);
    Serial.begin(9600);
    Serial.println("Starting RC Car");
}
 
void loop()
{  
    // Set buffer to size of expected message
    uint8_t buf[1];
    uint8_t buflen = sizeof(buf);
    // Check if received packet is correct size
    
    if (rf_driver.recv(buf, &buflen))
    {
      // Message received with valid checksum
      str_out = String((char*)buf);
      Serial.println(str_out);
      if (str_out == "1") {
        buttonState = HIGH;
      }
      else {
        buttonState = LOW;
      }      
    };

    digitalWrite(ledPin, buttonState);
    digitalWrite(motor1pin2, LOW);
    digitalWrite(motor2pin2, LOW);

    if (buttonState == HIGH){
      digitalWrite(motor1pin1,  HIGH);
      digitalWrite(motor2pin1, HIGH);
    }
    else {
      digitalWrite(motor1pin1,  LOW);
      digitalWrite(motor2pin1, LOW);
      
    }
}
