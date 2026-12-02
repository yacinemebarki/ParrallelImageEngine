#pragma once

#include "Huffman.hpp"

class DynamicHuffman{
public:
    explicit DynamicHuffman();
    ~DynamicHuffman();
    
    void readHeader(BitReader& reader);
    void generateCodeLengthTree(BitReader& reader);
    void decodeCodeLengths(BitReader& reader);
    void generateTrees();

    uint16_t  hlit;
    uint16_t hdist;
    uint16_t hclen;

    static constexpr uint8_t CODE_LENGTH_ORDER[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

private:
    Huffman* codeLengthTree;
    Huffman* literalLengthTree;
    Huffman* distanceTree;
    std::vector<uint8_t> dynamicLiteralLength;
    std::vector<uint8_t> dynamicDistance;
};
