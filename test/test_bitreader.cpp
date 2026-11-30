#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>

#include "BitReader.hpp"

TEST(BitReaderTest, ReadsBitsLeastSignificantBitFirst) {
    const std::vector<uint8_t> data = {0b00000101};
    BitReader reader(data);

    EXPECT_EQ(reader.readBits(3), 0b101);
    EXPECT_EQ(reader.getPostion(), 3);
}

TEST(BitReaderTest, ReadsFromByteOffset) {
    const std::vector<uint8_t> data = {0x00, 0xAB};
    BitReader reader(data, 1);

    EXPECT_EQ(reader.readBits(8), 0xAB);
}

TEST(BitReaderTest, RejectsReadPastEnd) {
    const std::vector<uint8_t> data = {0x01};
    BitReader reader(data);

    EXPECT_THROW(reader.readBits(9), std::out_of_range);
}

TEST(BitReaderTest, AlignsToNextByte) {
    const std::vector<uint8_t> data = {0xFF, 0xAB};
    BitReader reader(data);
    reader.readBits(3);

    reader.alignToByte();

    EXPECT_EQ(reader.getPostion(), 8);
    EXPECT_EQ(reader.readBits(8), 0xAB);
}
