#include "../include/rgb.hpp"

RGBPixel::RGBPixel(uint8_t red, uint8_t green, uint8_t blue)
    : red(red), green(green), blue(blue) {}

void RGBPixel::setRed(uint8_t red) {
    this->red = red;
}

void RGBPixel::setGreen(uint8_t green) {
    this->green = green;
}

void RGBPixel::setBlue(uint8_t blue) {
    this->blue = blue;
}

uint8_t RGBPixel::getRed() const {
    return red;
}

uint8_t RGBPixel::getGreen() const {
    return green;
}

uint8_t RGBPixel::getBlue() const {
    return blue;
}