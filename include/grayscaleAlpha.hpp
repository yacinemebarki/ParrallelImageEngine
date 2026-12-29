#pragma once
#include "pixel.hpp"

class GrayscaleAlphaPixel : public Pixel {
private:
    uint8_t gray;
    uint8_t alpha;

public:
    GrayscaleAlphaPixel(uint8_t gray, uint8_t alpha);

    void setGray(uint8_t gray);
    void setAlpha(uint8_t alpha);

    uint8_t getGray() const;
    uint8_t getAlpha() const;
};