#include "HheaTable.h"

HheaTable::HheaTable(unsigned char* data, unsigned int length) : _data(nullptr) {
    _data = new unsigned char[length];
    for (unsigned int i = 0; i < length; i++) {
        _data[i] = data[i];
    }
    
    _ascender = readShort(_data + 4);
    _descender = readShort(_data + 6);
    _numberOfHMetrics = readUShort(_data + 34);
}