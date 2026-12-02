#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>
#include "../include/BitReader.hpp"

class Huffman {
public:
    struct Code {
        uint16_t symbol;
        uint16_t code;
        uint8_t length;
    };

    virtual ~Huffman() = default;

    virtual void generateLiteral() = 0;
    void generateLiteralCode();

    const std::vector<uint8_t>& getLiteralLength() const;
    uint8_t getLiteralLength(std::size_t index) const;
    const std::vector<uint16_t>& getCount() const;
    uint16_t getCount(std::size_t index) const;
    const std::vector<Code>& getLiteralCode() const;
    const Code& getLiteralCode(std::size_t index) const;
    uint8_t getMaxCodeLength() const;

    void setLiteralLength(const std::vector<uint8_t>& lengths);
    void setLiteralLength(std::size_t index, uint8_t length);
    void setCount(const std::vector<uint16_t>& counts);
    void setCount(std::size_t index, uint16_t count);
    void setLiteralCode(const std::vector<Code>& codes);
    void setLiteralCode(std::size_t index, const Code& code);
    void setMaxCodeLength(uint8_t maxCodeLength);
    uint16_t decodeSymbol(BitReader& reader) const;
    uint16_t searchSymbol(uint16_t code, uint16_t length) const;

protected:
    explicit Huffman(std::size_t literalCount, uint8_t maxCodeLength);

    std::vector<uint8_t> literalLength;
    std::vector<uint16_t> count;
    std::vector<Code> literalCode;
    uint8_t maxCodeLength;
};
