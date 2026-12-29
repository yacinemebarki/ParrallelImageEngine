#pragma once
#include "pixel.hpp"

class GrayscalePixel : public Pixel {
private:
    uint8_t gray;

public:
    GrayscalePixel(uint8_t gray);

    void setGray(uint8_t gray);
    uint8_t getGray() const;
};