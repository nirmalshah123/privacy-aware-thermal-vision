#pragma once

#include "Arduino.h"
#include <Wire.h> // Needed for I2C

// sda= GPIO_21 /scl= GPIO_22
#define SDA 21
#define SCL 22
#define QWIIC_ENABLE_PIN 0

class Qwiic
{
public:
    bool state = 0;
    void on()
    {   
        if (state)
            return;
        // Enable Qwiic connector
        pinMode(QWIIC_ENABLE_PIN, OUTPUT);
        digitalWrite(QWIIC_ENABLE_PIN, HIGH);
        Wire.begin(SDA, SCL); // sda= GPIO_21 /scl= GPIO_22
        state = true;
    };
    void off()
    {
        if (!state)
            return;
        digitalWrite(QWIIC_ENABLE_PIN, LOW);
        Wire.end();
        // turn SDA and SCL pins to high impedance mode
        pinMode(SDA, INPUT);
        pinMode(SCL, INPUT);
        state = false;
    }
};