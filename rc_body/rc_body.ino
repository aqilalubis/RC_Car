#include <RH_ASK.h>      
#include <SPI.h>  
#include <ServoTimer2.h>


RH_ASK rf_driver;

int ledPin = 2;
int speed;
int dir;
int button;
String str_out;
String speed_out;
String dir_out;
String button_out;

int motor1pin1 = 3;
int motor1pin2 = 4;

int motor2pin1 = 7;
int motor2pin2 = 8;

int enA = 5;
int enB = 6;

ServoTimer2 myservo;  // create servo object to control a servo
 
void setup()
{
    // Initialize ASK Object
    rf_driver.init();
    pinMode(ledPin, OUTPUT);
    myservo.attach(9);
    pinMode(enA, OUTPUT);
    pinMode(enB, OUTPUT);    
    Serial.begin(9600);
    Serial.println("Starting RC Car");
}
 
void loop()
{  
    // Set buffer to size of expected message
    uint8_t buf[8];
    uint8_t buflen = sizeof(buf);
    // Check if received packet is correct size
    
    if (rf_driver.recv(buf, &buflen))
    {
      // Message received with valid checksum
      str_out = String((char*)buf);
      Serial.println(str_out);
      speed_out = str_out.substring(0,3);
      dir_out = str_out.substring(3,6);
      button_out = str_out.substring(6,7);
      speed = speed_out.toInt();
      speed = map(speed, 0, 510, -255, 255);
      dir = dir_out.toInt();
      dir = map(dir,0,180,80,180);
      button = button_out.toInt();
      myservo.write(map(dir,0,180,750,2250));
    };

    digitalWrite(ledPin, button);

    if (speed > 10){
      digitalWrite(motor1pin1,  HIGH);
      digitalWrite(motor2pin1, HIGH);
      digitalWrite(motor1pin2, LOW);
      digitalWrite(motor2pin2, LOW);
    }
    else {
      if (speed < -10){
        digitalWrite(motor1pin1,  LOW);
        digitalWrite(motor2pin1, LOW);
        digitalWrite(motor1pin2, HIGH);
        digitalWrite(motor2pin2, HIGH);
      }
      else {
        digitalWrite(motor1pin1,  LOW);
        digitalWrite(motor2pin1, LOW);
        digitalWrite(motor1pin2, LOW);
        digitalWrite(motor2pin2, LOW);
      }
    }
    if (abs(speed) < 100) {
      speed = 0;
    }
    analogWrite(enA, abs(speed));
    analogWrite(enB, abs(speed));

    delay(15);
}
