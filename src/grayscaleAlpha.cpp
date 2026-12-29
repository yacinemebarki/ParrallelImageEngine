#include "../include/grayscaleAlpha.hpp"

GrayscaleAlphaPixel::GrayscaleAlphaPixel(uint8_t gray, uint8_t alpha)
    : gray(gray), alpha(alpha) {}

void GrayscaleAlphaPixel::setGray(uint8_t gray) {
    this->gray = gray;
}

void GrayscaleAlphaPixel::setAlpha(uint8_t alpha) {
    this->alpha = alpha;
}

uint8_t GrayscaleAlphaPixel::getGray() const {
    return gray;
}

uint8_t GrayscaleAlphaPixel::getAlpha() const {
    return alpha;
}
