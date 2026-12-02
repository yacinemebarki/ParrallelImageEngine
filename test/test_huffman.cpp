#include <gtest/gtest.h>

#include "FixedHuffman.hpp"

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
