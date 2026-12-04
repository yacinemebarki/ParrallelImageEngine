#include "../include/DynamicHuffman.hpp"
#include "../include/FixedHuffman.hpp"
#include <stdexcept>

DynamicHuffman::DynamicHuffman()
    : codeLengthTree(std::make_unique<Huffman>(19, 7)),
      literalLengthTree(std::make_unique<Huffman>(286, 15)),
      distanceTree(std::make_unique<Huffman>(32, 15))
{
}

DynamicHuffman::~DynamicHuffman() = default;

Huffman* DynamicHuffman::getCodeLengthTree() noexcept {
    return codeLengthTree.get();
}

const Huffman* DynamicHuffman::getCodeLengthTree() const noexcept {
    return codeLengthTree.get();
}

Huffman* DynamicHuffman::getLiteralLengthTree() noexcept {
    return literalLengthTree.get();
}

const Huffman* DynamicHuffman::getLiteralLengthTree() const noexcept {
    return literalLengthTree.get();
}

Huffman* DynamicHuffman::getDistanceTree() noexcept {
    return distanceTree.get();
}

const Huffman* DynamicHuffman::getDistanceTree() const noexcept {
    return distanceTree.get();
}

void DynamicHuffman::setCodeLengthTree(std::unique_ptr<Huffman> tree) noexcept {
    codeLengthTree = std::move(tree);
}

void DynamicHuffman::setLiteralLengthTree(std::unique_ptr<Huffman> tree) noexcept {
    literalLengthTree = std::move(tree);
}

void DynamicHuffman::setDistanceTree(std::unique_ptr<Huffman> tree) noexcept {
    distanceTree = std::move(tree);
}

void DynamicHuffman::readHeader(BitReader& reader) {
    hlit = reader.readBits(5) + 257;
    hdist = reader.readBits(5) + 1;
    hclen = reader.readBits(4) + 4;
}

void DynamicHuffman::generateCodeLengthTree(BitReader& reader) {
    std::vector<uint8_t> codeLength(19, 0);

    for(int i = 0; i < hclen; i++) {
        codeLength[CODE_LENGTH_ORDER[i]] = reader.readBits(3);
    }

    codeLengthTree->setMaxCodeLength(7);
    codeLengthTree->setLiteralLength(codeLength);
    codeLengthTree->generateLiteralCode();
};

void DynamicHuffman::decodeCodeLengths(BitReader& reader) {

    while(dynamicLiteralLength.size() < hdist + hlit) {
        uint16_t symbol = codeLengthTree->decodeSymbol(reader);

        if(symbol <= 15) {
            dynamicLiteralLength.push_back(symbol);
        }
        else if(symbol == 16) {

            if(dynamicLiteralLength.empty())
                throw std::runtime_error("Invalid repeat code 16");

            uint16_t extra = 3 + reader.readBits(2);
            if(dynamicLiteralLength.size() + extra > hlit + hdist)
                throw std::runtime_error("Too many code lengths");

            for(int i = 0; i < extra; i++) {
                dynamicLiteralLength.push_back(dynamicLiteralLength.back());
            }
        }
        else if (symbol == 17) {
            uint16_t extra = 3 + reader.readBits(3);
            if(dynamicLiteralLength.size() + extra > hlit + hdist)
                throw std::runtime_error("Too many code lengths");

            for(int i = 0; i < extra; i++) {
                dynamicLiteralLength.push_back(0);
            }
        }
        else if (symbol == 18) {
            uint16_t extra = 11 + reader.readBits(7);
            if(dynamicLiteralLength.size() + extra > hlit + hdist)
                throw std::runtime_error("Too many code lengths");

            for(int i = 0; i < extra; i++) {
                dynamicLiteralLength.push_back(0);
            }
        }

        else {
            throw std::runtime_error("Invalid code length symbol");
        }
    }

    for(int i = hlit; i < hlit + hdist; i++) {
        dynamicDistance.push_back(dynamicLiteralLength[i]);
    }
    
    for(int i = 0; i < hdist; i++) {
        dynamicLiteralLength.pop_back();
    }
}

void DynamicHuffman::generateTrees() {
    literalLengthTree->setMaxCodeLength(15);
    distanceTree->setMaxCodeLength(15);

    literalLengthTree->setLiteralLength(dynamicLiteralLength);
    literalLengthTree->generateLiteralCode();

    distanceTree->setLiteralLength(dynamicDistance);
    distanceTree->generateLiteralCode(); 
}