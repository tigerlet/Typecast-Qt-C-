#include "HeadTable.h"

HeadTable::HeadTable(unsigned char* data, unsigned int length) : _data(nullptr) {
    _data = new unsigned char[length];
    for (unsigned int i = 0; i < length; i++) {
        _data[i] = data[i];
    }
    
    _unitsPerEm = readShort(_data + 18);
    _indexToLocFormat = readShort(_data + 50);
}