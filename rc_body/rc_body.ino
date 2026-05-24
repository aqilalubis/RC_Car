#include <RH_ASK.h>      
#include <SPI.h>  
#include <ServoTimer2.h>


RH_ASK rf_driver;

int ledPin = 2;
int buttonState = 0;
int angle;
int bounded_angle;
String str_out;
String button_out;
String pot_out;

int motor1pin1 = 3;
int motor1pin2 = 4;

int motor2pin1 = 5;
int motor2pin2 = 6;

ServoTimer2 myservo;  // create servo object to control a servo
 
void setup()
{
    // Initialize ASK Object
    rf_driver.init();
    pinMode(ledPin, OUTPUT);
    myservo.attach(9);
    Serial.begin(9600);
    Serial.println("Starting RC Car");
}
 
void loop()
{  
    // Set buffer to size of expected message
    uint8_t buf[4];
    uint8_t buflen = sizeof(buf);
    // Check if received packet is correct size
    
    if (rf_driver.recv(buf, &buflen))
    {
      // Message received with valid checksum
      str_out = String((char*)buf);
      Serial.println(str_out);
      button_out = str_out.substring(0,1);
      buttonState = button_out.toInt();
      pot_out = str_out.substring(1,4);
      angle = pot_out.toInt();
      bounded_angle = map(angle,0,180,80,180);
      myservo.write(map(bounded_angle,0,180,750,2250));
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
    delay(15);
}
