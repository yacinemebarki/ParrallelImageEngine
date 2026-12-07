#include <gtest/gtest.h>
#include "FixedHuffman.hpp"
#include "DynamicHuffman.hpp"

TEST(HuffmanTest, FixedTreeGeneratesCodeLengthsAndCodes) {
    FixedHuffman huffman(288, 15);

    huffman.generateLiteral();
    huffman.generateLiteralCode();

    const auto& lengths = huffman.getLiteralLength();
    const auto& codes = huffman.getLiteralCode();
    ASSERT_EQ(lengths.size(), 288);
    EXPECT_EQ(lengths[0], 8);
    EXPECT_EQ(lengths[144], 9);
    EXPECT_EQ(lengths[256], 7);
    EXPECT_EQ(lengths[280], 8);
    ASSERT_EQ(codes.size(), 288);
    EXPECT_EQ(codes[0].symbol, 0);
    EXPECT_EQ(codes[0].code, 48);
    EXPECT_EQ(codes[0].length, 8);
}

TEST(HuffmanTest, DynamicTreeGenerateCodeLengthsAndCodes) {
    DynamicHuffman huffman;

    std::vector<uint8_t> input = {0x00, 0x30, 0x20, 0x01, 0x00, 0x00, 0x00, 0x12};
    std::vector<uint8_t> expected = {2, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2};
    BitReader reader(input);

    huffman.readHeader(reader);

    ASSERT_EQ(huffman.hlit, 257);
    ASSERT_EQ(huffman.hdist, 1);
    ASSERT_EQ(huffman.hclen, 16);

    huffman.generateCodeLengthTree(reader);

    EXPECT_EQ(huffman.getCodeLengthTree()->getLiteralLength(), expected);
}

TEST(HuffmanTest, DynamicTreeDecodesCodeLengthsWithoutGeneratingTrees) {
    DynamicHuffman huffman;
    huffman.hlit = 257;
    huffman.hdist = 1;

    std::vector<uint8_t> codeLengths(19, 0);
    codeLengths[0] = 1;
    huffman.getCodeLengthTree()->setLiteralLength(codeLengths);
    huffman.getCodeLengthTree()->generateLiteralCode();

    const std::vector<uint8_t> data(33, 0);
    BitReader reader(data);
    ASSERT_NO_THROW(huffman.decodeCodeLengths(reader));
    EXPECT_EQ(reader.getPostion(), 258);
}

TEST(HuffmanTest, DynamicTreeRejectsRepeatAtStart) {
    DynamicHuffman huffman;
    huffman.hlit = 257;
    huffman.hdist = 1;

    std::vector<uint8_t> codeLengths(19, 0);
    codeLengths[16] = 1;
    huffman.getCodeLengthTree()->setLiteralLength(codeLengths);
    huffman.getCodeLengthTree()->generateLiteralCode();

    const std::vector<uint8_t> data = {0};
    BitReader reader(data);
    EXPECT_THROW(huffman.decodeCodeLengths(reader), std::runtime_error);
}
