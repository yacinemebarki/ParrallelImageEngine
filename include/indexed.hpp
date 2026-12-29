#pragma once
#include "pixel.hpp"

class IndexedPixel : public Pixel {
private:
    uint8_t index;

public:
    IndexedPixel(uint8_t index);

    void setIndex(uint8_t index);
    uint8_t getIndex() const;
};