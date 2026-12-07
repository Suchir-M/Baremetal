#include <Arduino.h>

void setup()
{
    Serial.begin(115200);

    // STM32 connection: RX = GPIO16, TX = GPIO17
    Serial2.begin(115200, SERIAL_8N1, 16, 17);
}

void loop()
{
    // Read two decimal byte values from Serial Monitor.
    if (Serial.available() > 0) {
        String input = Serial.readStringUntil('\n');

        int low_byte;
        int high_byte;

        if (sscanf(input.c_str(), "%d %d", &low_byte, &high_byte) == 2 &&
            low_byte >= 0 && low_byte <= 255 &&
            high_byte >= 0 && high_byte <= 255) {

            Serial2.write((uint8_t)low_byte);
            Serial2.write((uint8_t)high_byte);
        }
        else {
            Serial.println("Enter low high, for example: 255 0");
        }
    }

    // Receive the STM32 reply: low byte first, high byte second.
    while (Serial2.available() >= 2) {
        uint8_t low_byte = (uint8_t)Serial2.read();
        uint8_t high_byte = (uint8_t)Serial2.read();

        uint16_t number = (uint16_t)low_byte
                        | ((uint16_t)high_byte << 8);

        Serial.println(number);
    }
}