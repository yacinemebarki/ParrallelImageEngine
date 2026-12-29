#pragma once
#include "pixel.hpp"

class RGBPixel : public Pixel {
private:
    uint8_t red;
    uint8_t green;
    uint8_t blue;

public:
    RGBPixel(uint8_t red, uint8_t green, uint8_t blue);

    void setRed(uint8_t red);
    void setGreen(uint8_t green);
    void setBlue(uint8_t blue);

    uint8_t getRed() const;
    uint8_t getGreen() const;
    uint8_t getBlue() const;
};