#pragma once

#include "Huffman.hpp"

class FixedHuffman : public Huffman {
public:
    FixedHuffman(std::size_t litteralCount, uint8_t maxCodeLength);
    void generateLiteral() override;
};
