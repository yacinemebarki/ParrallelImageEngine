#include "../include/DynamicHuffman.hpp"


DynamicHuffman:: DynamicHuffman()
{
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

    codeLengthTree->setLiteralLength(codeLength);
    codeLengthTree->generateLiteralCode();
}