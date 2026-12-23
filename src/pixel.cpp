#include "../include/pixel.hpp"

Pixel::Pixel(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha)
    : red(red), green(green), blue(blue), alpha(alpha) {}

void Pixel::setBlue(uint8_t blue) {
    this->blue = blue;
}

void Pixel::setGreen(uint8_t green) {
    this->green = this->green;
}

void Pixel::setRed(uint8_t red) {
    this->red = red;
}

uint8_t Pixel::getBlue() {
    return blue;
}

uint8_t Pixel::getGreen() {
    return green;
}

uint8_t Pixel::getRed() {
    return red;
}
