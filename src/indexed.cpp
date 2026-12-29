#include "../include/indexed.hpp"

IndexedPixel::IndexedPixel(uint8_t index)
    : index(index) {}

void IndexedPixel::setIndex(uint8_t index) {
    this->index = index;
}

uint8_t IndexedPixel::getIndex() const {
    return index;
}
