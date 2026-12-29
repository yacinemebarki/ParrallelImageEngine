#include "../include/rgba.hpp"

RGBAPixel::RGBAPixel(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha)
    : red(red), green(green), blue(blue), alpha(alpha) {}

void RGBAPixel::setRed(uint8_t red) {
    this->red = red;
}

void RGBAPixel::setGreen(uint8_t green) {
    this->green = green;
}

void RGBAPixel::setBlue(uint8_t blue) {
    this->blue = blue;
}

void RGBAPixel::setAlpha(uint8_t alpha) {
    this->alpha = alpha;
}

uint8_t RGBAPixel::getRed() const {
    return red;
}

uint8_t RGBAPixel::getGreen() const {
    return green;
}

uint8_t RGBAPixel::getBlue() const {
    return blue;
}

uint8_t RGBAPixel::getAlpha() const {
    return alpha;
}
