#ifndef DIRECTORYENTRY_H
#define DIRECTORYENTRY_H

#include <cstdint>
#include "Table.h"

class DirectoryEntry {
public:
    DirectoryEntry(char* data) {
        _tag = readUInt((const unsigned char*)data);
        _checkSum = readUInt((const unsigned char*)data + 4);
        _offset = readUInt((const unsigned char*)data + 8);
        _length = readUInt((const unsigned char*)data + 12);
    }
    
    uint32_t getTag() const { return _tag; }
    uint32_t getCheckSum() const { return _checkSum; }
    uint32_t getOffset() const { return _offset; }
    uint32_t getLength() const { return _length; }

private:
    uint32_t _tag;
    uint32_t _checkSum;
    uint32_t _offset;
    uint32_t _length;
};

#endif
