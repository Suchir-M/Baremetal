#include <Arduino.h>

void setup()
{
    Serial.begin(115200);  // Laptop connection

    // UART to STM32: RX = GPIO16, TX = GPIO17
    Serial2.begin(115200, SERIAL_8N1, 16, 17);
}

void loop()
{
    // Laptop → ESP32 GPIO17 → STM32 PA3
    while (Serial.available() > 0)
    {
        char character = (char)Serial.read();
        Serial2.write(character);
    }

    // STM32 PA2 → ESP32 GPIO16 → laptop
    while (Serial2.available() > 0)
    {
        char character = (char)Serial2.read();
        Serial.write(character);
    }
}