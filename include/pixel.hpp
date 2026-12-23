#pragma once
#include <iostream>

class Pixel{
    private: uint8_t red;
    private: uint8_t green;
    private: uint8_t blue;
    private: uint8_t alpha;
    
    public: Pixel(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);
        void setRed(uint8_t red);
        void setGreen(uint8_t green);
        void setBlue(uint8_t blue);
        uint8_t getRed();
        uint8_t getGreen();
        uint8_t getBlue();        
};