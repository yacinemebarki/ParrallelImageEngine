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

TEST(HuffmanTest, DynamicTreeGenerateCodeLengths) {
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
