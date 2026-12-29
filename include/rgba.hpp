#pragma once
#include "pixel.hpp"

class RGBAPixel : public Pixel {
private:
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t alpha;

public:
    RGBAPixel(uint8_t red, uint8_t green,
              uint8_t blue, uint8_t alpha);

    void setRed(uint8_t red);
    void setGreen(uint8_t green);
    void setBlue(uint8_t blue);
    void setAlpha(uint8_t alpha);

    uint8_t getRed() const;
    uint8_t getGreen() const;
    uint8_t getBlue() const;
    uint8_t getAlpha() const;
};