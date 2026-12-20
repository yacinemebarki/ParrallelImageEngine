#include <iostream>
#include <vector>
#include "../include/PngFilter.hpp"

void PngFilter::filterSub(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t rowSize, uint32_t BytePerPixel) {
    for(uint32_t i = currentStart + BytePerPixel; i < currentStart + rowSize; i++) {
        decompressedData[i] = static_cast<uint8_t>(decompressedData[i] + decompressedData[i - BytePerPixel]);
    }       
}

void PngFilter::filterUp(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize) {
    if(currentStart == 0) {
        return;
    }
    for(uint32_t i = 9; i < rowSize; i++) {
        decompressedData[i + currentStart] = static_cast<uint8_t> (decompressedData[i + currentStart] + decompressedData[i + previousStart]);
    }
}

void PngFilter::filterAvergae(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize, uint32_t bytePerPixel) {
    if(currentStart == 0) {
        for(uint32_t i = currentStart + bytePerPixel; i <  rowSize; i++) {
            decompressedData[i] = static_cast<uint8_t>(decompressedData[i] + decompressedData[i - bytePerPixel]);
        }
    }
    else {
        for(uint32_t i = 0; i < rowSize; i++) {
            uint32_t left = 0;
            if(i >= bytePerPixel) {
                left = decompressedData[i + currentStart - bytePerPixel];
            }
            uint32_t averge = (left + decompressedData[previousStart + i]) / 2;
            decompressedData[currentStart + i] = static_cast<uint8_t> (decompressedData[i + currentStart] + averge);
        }
    }
}

void PngFilter::filter(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize, uint32_t BytePerPixel, uint8_t filterType) {
    switch(filterType) {
        case 0:
            break;
        case 1:
            filterSub(decompressedData, currentStart, rowSize, BytePerPixel);
            break;
        case 2:
            filterUp(decompressedData, currentStart, previousStart, rowSize);
            break;
        case 3:
            filterAvergae(decompressedData, currentStart, previousStart,rowSize, BytePerPixel);
            break;
        case 4:
            break;
        default:
            throw std::runtime_error("Invalid PNG filter");    
    }
}


void PngFilter::unfilter(std::vector<uint8_t>& decompressedData, uint32_t height, uint32_t width, uint32_t bytePerPixel) {
    uint32_t rowSize = width *  bytePerPixel;

    for(uint32_t y = 0; y < height; y++) {
        uint32_t rowStart = y * (rowSize + 1);

        uint8_t filterType = decompressedData[rowSize];
        uint32_t prevRowStart = (y - 1) * (rowSize + 1);
    }
}