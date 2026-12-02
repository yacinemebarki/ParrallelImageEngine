#include "../include/Huffman.hpp"
#include <algorithm>
#include <stdexcept>

Huffman::Huffman(std::size_t literalCount, uint8_t maxCodeLength)
    : literalLength(literalCount), maxCodeLength(maxCodeLength), count(16, 0)
{
}

void Huffman::generateLiteralCode() {
    std::fill(count.begin(), count.end(), 0);
    literalCode.clear();

    for (uint8_t length : literalLength) {
        if (length >= count.size()) {
            throw std::invalid_argument("Huffman code length exceeds 15 bits");
        }
        ++count[length];
    }
    count[0] = 0;

    std::vector<uint16_t> nextCode(count.size(), 0);
    for (std::size_t length = 1; length < count.size(); ++length) {
        nextCode[length] = static_cast<uint16_t>(
            (nextCode[length - 1] + count[length - 1]) << 1
        );
    }

    for (std::size_t symbol = 0; symbol < literalLength.size(); ++symbol) {
        const uint8_t length = literalLength[symbol];
        if (length == 0) {
            continue;
        }

        literalCode.push_back({static_cast<uint16_t>(symbol), nextCode[length]++, length});
    }
}

uint16_t Huffman::searchSymbol(uint16_t code, uint16_t length) const {
    for(const Code& huffman : literalCode) {
        if(huffman.length == length && huffman.code == code) {
            return huffman.symbol;
        }
    }
    return -1;
}

uint16_t Huffman::decodeSymbol(BitReader& reader) const {
    uint16_t currentCode = 0;
    uint16_t currentLength = 0;
    
    while(currentLength < maxCodeLength) {
        currentCode = (currentCode << 1) | reader.readBits(1);
        currentLength++;

        uint16_t symbol = searchSymbol(currentCode, currentLength);

        if(symbol != 65535) {
            return symbol;
        }
    }

    throw std::runtime_error("Invalid huffman code");
}

const std::vector<uint8_t>& Huffman::getLiteralLength() const {
    return literalLength;
}

uint8_t Huffman::getLiteralLength(std::size_t index) const {
    return literalLength.at(index);
}

const std::vector<uint16_t>& Huffman::getCount() const {
    return count;
}

uint16_t Huffman::getCount(std::size_t index) const {
    return count.at(index);
}

const std::vector<Huffman::Code>& Huffman::getLiteralCode() const {
    return literalCode;
}

const Huffman::Code& Huffman::getLiteralCode(std::size_t index) const {
    return literalCode.at(index);
}

uint8_t Huffman::getMaxCodeLength() const {
    return maxCodeLength;
}

void Huffman::setLiteralLength(const std::vector<uint8_t>& lengths) {
    literalLength = lengths;
}

void Huffman::setLiteralLength(std::size_t index, uint8_t length) {
    literalLength.at(index) = length;
}

void Huffman::setCount(const std::vector<uint16_t>& counts) {
    count = counts;
}

void Huffman::setCount(std::size_t index, uint16_t countValue) {
    count.at(index) = countValue;
}

void Huffman::setLiteralCode(const std::vector<Code>& codes) {
    literalCode = codes;
}

void Huffman::setMaxCodeLength(uint8_t value) {
    maxCodeLength = value;
}

void Huffman::setLiteralCode(std::size_t index, const Code& code) {
    literalCode.at(index) = code;
}
