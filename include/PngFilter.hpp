#include <cstdint>
#include <vector>

class PngFilter {
public:
    static void unfilter(std::vector<uint8_t>& decompressedData,
                         uint32_t height,
                         uint32_t width,
                         uint32_t bytePerPixel);

private:
    static void filter(std::vector<uint8_t>& decompressedData,
                       uint32_t currentStart,
                       uint32_t previousStart,
                       uint32_t rowSize,
                       uint32_t bytePerPixel,
                       uint8_t filterType);
    static void filterSub(std::vector<uint8_t>& decompressedData,
                          uint32_t currentStart,
                          uint32_t rowSize,
                          uint32_t bytePerPixel);
    static void filterUp(std::vector<uint8_t>& decompressedData,
                         uint32_t currentStart,
                         uint32_t previousStart,
                         uint32_t rowSize);
    static void filterAvergae(std::vector<uint8_t>& decompressedData,
                              uint32_t currentStart,
                              uint32_t previousStart,
                              uint32_t rowSize,
                              uint32_t bytePerPixel);
    static void filterPaeth(std::vector<uint8_t>& decompressedData,
                            uint32_t currentStart,
                            uint32_t previousStart,
                            uint32_t rowSize,
                            uint32_t bytePerPixel);
};