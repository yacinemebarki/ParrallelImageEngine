#include <gtest/gtest.h>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "BitReader.hpp"
#include "Deflate.hpp"
#include "FixedHuffman.hpp"

TEST(ZlibHeaderTest, ValidHeader) {
    const std::vector<uint8_t> data = {0x78, 0x9C, 0x00, 0x00, 0x00, 0x00};

    EXPECT_NO_THROW(Deflate::inspectZlibHeader(data));
}

TEST(ZlibHeaderTest, InvalidDataSize) {
    const std::vector<uint8_t> data = {0x78, 0x9C};

    EXPECT_THROW(Deflate::inspectZlibHeader(data), std::runtime_error);
}

TEST(ZlibHeaderTest, InvalidCompressionMethod) {
    const std::vector<uint8_t> data = {0x79, 0x9C, 0x00, 0x00, 0x00, 0x00};

    EXPECT_THROW(Deflate::inspectZlibHeader(data), std::runtime_error);
}

TEST(ZlibHeaderTest, InvalidFcheck) {
    const std::vector<uint8_t> data = {0x78, 0x9D, 0x00, 0x00, 0x00, 0x00};

    EXPECT_THROW(Deflate::inspectZlibHeader(data), std::runtime_error);
}

TEST(ZlibHeaderTest, PresetDictionaryNotSupported) {
    const std::vector<uint8_t> data = {0x78, 0x20, 0x00, 0x00, 0x00, 0x00};

    EXPECT_THROW(Deflate::inspectZlibHeader(data), std::runtime_error);
}

TEST(ZlibHeaderTest, InvalidWindowSize) {
    const std::vector<uint8_t> data = {0x88, 0x1C, 0x00, 0x00, 0x00, 0x00};

    EXPECT_THROW(Deflate::inspectZlibHeader(data), std::runtime_error);
}

TEST(DeflateTest, StoredBlock) {
    const std::vector<uint8_t> data = {0x01};
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);

    const Deflate::Block block = deflate.inspectBlock();

    EXPECT_TRUE(block.isFinal);
    EXPECT_EQ(block.type, Deflate::BlockType::Stored);
}

TEST(DeflateTest, FixedHuffmanBlock) {
    const std::vector<uint8_t> data = {0x03};
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);

    const Deflate::Block block = deflate.inspectBlock();

    EXPECT_TRUE(block.isFinal);
    EXPECT_EQ(block.type, Deflate::BlockType::FixedHuffman);
}

TEST(DeflateTest, DynamicHuffmanBlock) {
    const std::vector<uint8_t> data = {0x05};
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);

    const Deflate::Block block = deflate.inspectBlock();

    EXPECT_TRUE(block.isFinal);
    EXPECT_EQ(block.type, Deflate::BlockType::DynamicHuffman);
}

TEST(DeflateTest, ReservedBlock) {
    const std::vector<uint8_t> data = {0x07};
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);

    EXPECT_THROW(deflate.inspectBlock(), std::runtime_error);
}

TEST(DeflateTest, EmptyData) {
    const std::vector<uint8_t> data;
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);

    EXPECT_THROW(deflate.inspectBlock(), std::out_of_range);
}

TEST(DeflateTest, DecompressesStoredBlock) {
    const std::vector<uint8_t> data = {
        0x01, 0x05, 0x00, 0xFA, 0xFF, 0x48, 0x65, 0x6C, 0x6C, 0x6F
    };
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);

    EXPECT_EQ(deflate.decompress(), (std::vector<uint8_t>{'H', 'e', 'l', 'l', 'o'}));
}

TEST(DeflateTest, StoredBlockAppendsToExistingOutput) {
    const std::vector<uint8_t> data = {
        0x01, 0x05, 0x00, 0xFA, 0xFF, 0x48, 0x65, 0x6C, 0x6C, 0x6F
    };
    BitReader reader(data);
    FixedHuffman huffman(288, 15);
    FixedHuffman distance(32, 15);
    Deflate deflate(reader, huffman, distance);
    deflate.inspectBlock();

    std::vector<uint8_t> output = {'X'};
    deflate.decompressStored(output);

    EXPECT_EQ(output, (std::vector<uint8_t>{'X', 'H', 'e', 'l', 'l', 'o'}));
}

TEST(DeflateTest, DecompressesFixedHuffmanBlock) {
    const std::vector<uint8_t> compressed = {
        0xF3, 0x48, 0xCD, 0xC9, 0xC9, 0x07, 0x00
    };
    BitReader reader(compressed);
    FixedHuffman literalTree(288, 15);
    FixedHuffman distanceTree(32, 15);
    literalTree.generateLiteral();
    literalTree.generateLiteralCode();
    distanceTree.generateLiteralCode();

    Deflate deflate(reader, literalTree, distanceTree);
    const std::vector<uint8_t> result = deflate.decompress();

    EXPECT_EQ(std::string(result.begin(), result.end()), "Hello");
}
