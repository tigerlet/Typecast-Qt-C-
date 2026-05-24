#include "MaxpTable.h"

MaxpTable::MaxpTable(unsigned char* data, unsigned int length) : _data(nullptr) {
    _data = new unsigned char[length];
    for (unsigned int i = 0; i < length; i++) {
        _data[i] = data[i];
    }
    
    _numGlyphs = readUShort(_data + 4);
}