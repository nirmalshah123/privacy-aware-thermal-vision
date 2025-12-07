#include <Adafruit_NeoPixel.h>

#define PIN 2

Adafruit_NeoPixel pixels(1, PIN, NEO_GRB + NEO_KHZ800);

void setup()
{
    pixels.begin();
}

void loop()
{
    pixels.clear();
    pixels.setBrightness(255);
    pixels.setPixelColor(0, pixels.Color(255, 255, 255));
    pixels.show();
}