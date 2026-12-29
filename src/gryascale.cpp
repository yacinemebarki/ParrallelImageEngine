#include "../include/gryascale.hpp"

GrayscalePixel::GrayscalePixel(uint8_t gray)
    : gray(gray) {}

void GrayscalePixel::setGray(uint8_t gray) {
    this->gray = gray;
}

uint8_t GrayscalePixel::getGray() const {
    return gray;
}
