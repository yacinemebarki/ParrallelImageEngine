#include <iostream>
#include <vector>
#include "../include/PngFilter.hpp"

void PngFilter::filterSub(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t rowSize, uint32_t BytePerPixel) {
    if (currentStart > decompressedData.size() ||
        rowSize > decompressedData.size() - currentStart) {
        throw std::out_of_range("Invalid current row boundaries");
    }
    for(uint32_t i = currentStart + BytePerPixel; i < currentStart + rowSize; i++) {
        decompressedData[i] = static_cast<uint8_t>(decompressedData[i] + decompressedData[i - BytePerPixel]);
    }       
}

void PngFilter::filterUp(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize) {
    if (currentStart != 0 && (previousStart > decompressedData.size() ||  rowSize > decompressedData.size() - previousStart)) {
        throw std::out_of_range("Invalid previous row boundaries");
    }
    if(currentStart == 0) {
        return;
    }
    for(uint32_t i = 0; i < rowSize; i++) {
        decompressedData[i + currentStart] = static_cast<uint8_t> (decompressedData[i + currentStart] + decompressedData[i + previousStart]);
    }
}

void PngFilter::filterAvergae(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize, uint32_t bytePerPixel) {
    if (currentStart != 0 && (previousStart > decompressedData.size() || rowSize > decompressedData.size() - previousStart)) {
        throw std::out_of_range("Invalid previous row boundaries");
    }   
    if(currentStart == 0) {
        for(uint32_t i = currentStart + bytePerPixel; i <  rowSize; i++) {
            decompressedData[i] = static_cast<uint8_t>(decompressedData[i] + decompressedData[i - bytePerPixel] / 2);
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

void PngFilter::filterPaeth(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize, uint32_t bytePerPixel) {
    if (currentStart != 0 && (previousStart > decompressedData.size() || rowSize > decompressedData.size() - previousStart)) {
        throw std::out_of_range("Invalid previous row boundaries");
    }
    for(uint32_t i = 0; i < rowSize; i++) {
        uint32_t up = 0;
        uint32_t left = 0;
        uint32_t upLeft = 0;

        if(currentStart > 0) {
            up = decompressedData[previousStart + i];
            if(i >= bytePerPixel) {
                upLeft = decompressedData[previousStart + i - bytePerPixel];
            }
        }
        if(i >= bytePerPixel) {
            left = decompressedData[currentStart + i - bytePerPixel];
        }

        int p = static_cast<int>(left) + static_cast<int>(up) - static_cast<int>(upLeft);

        uint32_t dl = abs(p - left);
        uint32_t du = abs(p - up);
        uint32_t dul = abs(p - upLeft);
        
        if(dl <= du && dl <= dul) {
            decompressedData[currentStart + i] = left + decompressedData[currentStart + i];
        }
        else if(du <= dl) {
            decompressedData[currentStart + i] = up + decompressedData[currentStart + i];
        }
        else {
            decompressedData[currentStart + i] = upLeft + decompressedData[currentStart + i];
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
            filterPaeth(decompressedData, currentStart, previousStart, rowSize, BytePerPixel);
            break;
        default:
            throw std::runtime_error("Invalid PNG filter");    
    }
}


void PngFilter::unfilter(std::vector<uint8_t>& decompressedData, uint32_t height, uint32_t width, uint32_t bytePerPixel) {
    uint32_t rowSize = width *  bytePerPixel;
    uint32_t expectedSize = height * (rowSize + 1);

    if (decompressedData.size() < expectedSize) {
        throw std::out_of_range("Incomplete decompressed PNG data");
    }  

    for(uint32_t y = 0; y < height; y++) {
        uint32_t rowStart = y * (rowSize + 1);

        uint8_t filterType = decompressedData[rowStart];

        uint32_t prevRowStart = 0;

        if (y > 0) {
            prevRowStart = (rowStart + 1) - (rowSize + 1);
        }

        filter(decompressedData, rowStart + 1, prevRowStart, rowSize, bytePerPixel, filterType);
    }
}
