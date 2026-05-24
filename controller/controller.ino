#include <RH_ASK.h>
#include <SPI.h>

RH_ASK rf_driver;

int buttonPin = 2;

int potpin = 1;
int val;

char msg[5]; // 1 button char + 3 digits + null terminator

void setup()
{
    rf_driver.init();
    pinMode(buttonPin, INPUT_PULLUP);
    Serial.begin(9600);
}

void loop()
{
    int button = digitalRead(buttonPin);

    val = analogRead(potpin);
    val = map(val, 0, 1023, 0, 180);

    snprintf(msg, sizeof(msg), "%1d%03d", button == LOW ? 1 : 0, val);

    Serial.println(msg);

    rf_driver.send((uint8_t *)msg, strlen(msg));
    rf_driver.waitPacketSent();

    delay(15);
}