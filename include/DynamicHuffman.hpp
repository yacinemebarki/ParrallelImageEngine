#pragma once

#include "Huffman.hpp"
#include <memory>

class DynamicHuffman{
public:
    explicit DynamicHuffman();
    ~DynamicHuffman();

    Huffman* getCodeLengthTree() noexcept;
    const Huffman* getCodeLengthTree() const noexcept;
    Huffman* getLiteralLengthTree() noexcept;
    const Huffman* getLiteralLengthTree() const noexcept;
    Huffman* getDistanceTree() noexcept;
    const Huffman* getDistanceTree() const noexcept;

    void setCodeLengthTree(std::unique_ptr<Huffman> tree) noexcept;
    void setLiteralLengthTree(std::unique_ptr<Huffman> tree) noexcept;
    void setDistanceTree(std::unique_ptr<Huffman> tree) noexcept;
    
    void readHeader(BitReader& reader);
    void generateCodeLengthTree(BitReader& reader);
    void decodeCodeLengths(BitReader& reader);
    void generateTrees();

    uint16_t  hlit;
    uint16_t hdist;
    uint16_t hclen;

    static constexpr uint8_t CODE_LENGTH_ORDER[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

private:
    std::unique_ptr<Huffman> codeLengthTree;
    std::unique_ptr<Huffman> literalLengthTree;
    std::unique_ptr<Huffman> distanceTree;
    std::vector<uint8_t> dynamicLiteralLength;
    std::vector<uint8_t> dynamicDistance;
};
