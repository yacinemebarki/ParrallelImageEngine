#include <iostream>
#include <vector>

class PngFilter {
    public: static void unfilter(std::vector<uint8_t>& decompressedData, uint32_t height, uint32_t width, uint32_t bytePerPixel);

    private:
        void filter(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize, uint32_t BytePerPixel, uint8_t filterType);
        void filterSub(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t rowSize, uint32_t BytePerPixel);
        void filterUp(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize);
        void filterAvergae(std::vector<uint8_t>& decompressedData, uint32_t currentStart, uint32_t previousStart, uint32_t rowSize, uint32_t BytePerPixel);
};