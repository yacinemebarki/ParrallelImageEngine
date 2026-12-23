#include <gtest/gtest.h>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "image.hpp"

TEST(PngReaderTest, ReadsBigEndian32BitInteger) {
    const std::vector<uint8_t> data = {0x00, 0x00, 0x02, 0x38};

    EXPECT_EQ(readBigEndian32(data, 0), 568);
}

TEST(PngReaderTest, ReadsZero) {
    const std::vector<uint8_t> data = {0x00, 0x00, 0x00, 0x00};

    EXPECT_EQ(readBigEndian32(data, 0), 0);
}

TEST(PngReaderTest, ReadsBigEndian32BitIntegerAtOffset) {
    const std::vector<uint8_t> data = {0xAA, 0x12, 0x34, 0x56, 0x78, 0xAA};

    EXPECT_EQ(readBigEndian32(data, 1), 0x12345678);
}

TEST(PngReaderTest, RecognizesValidPngSignature) {
    const std::vector<uint8_t> data = {
        0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A
    };

    EXPECT_EQ(checkType(data), ImageType::PNG);
}

TEST(PngReaderTest, RejectsInvalidPngSignature) {
    const std::vector<uint8_t> data = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    EXPECT_THROW(checkType(data), std::runtime_error);
}

TEST(ImageTest, CanCreateImageObject) {
    Image image("main/image.png");

    EXPECT_FALSE(image.data.empty());
}

TEST(ImageTest, StoresChunk) {
    Image image("main/image.png");

    PngChunk chunk;
    chunk.length = 0;
    chunk.type = "IEND";
    chunk.crc = 0;

    image.addChunk(chunk);

    const auto chunks = image.getChunks();
    ASSERT_EQ(chunks.size(), 1);
    EXPECT_EQ(chunks[0].type, "IEND");
    EXPECT_EQ(chunks[0].length, 0);
}

TEST(ImageTest, ParsesPngChunks) {
    Image image("main/image.png");

    image.praseChunk();

    const auto chunks = image.getChunks();
    ASSERT_FALSE(chunks.empty());
    EXPECT_EQ(chunks.front().type, "IHDR");
    EXPECT_EQ(chunks.back().type, "IEND");
}

TEST(ImageTest, ExtractsAndConcatenatesIdatChunks) {
    Image image("main/image.png");

    PngChunk chunk1;
    chunk1.type = "IDAT";
    chunk1.data = {1, 2, 3};

    PngChunk chunk2;
    chunk2.type = "IDAT";
    chunk2.data = {4, 5, 6};

    image.addChunk(chunk1);
    image.addChunk(chunk2);

    EXPECT_EQ(image.extractIdat(), (std::vector<uint8_t>{1, 2, 3, 4, 5, 6}));
}
