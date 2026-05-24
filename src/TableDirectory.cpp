#include "TableDirectory.h"

TableDirectory::TableDirectory(char* data) {
    _version = readUInt((const unsigned char*)data);
    _numTables = readUShort((const unsigned char*)data + 4);
    _searchRange = readUShort((const unsigned char*)data + 6);
    _entrySelector = readUShort((const unsigned char*)data + 8);
    _rangeShift = readUShort((const unsigned char*)data + 10);
    
    _entries.resize(_numTables);
    for (int i = 0; i < _numTables; i++) {
        _entries[i] = new DirectoryEntry(data + 12 + i * 16);
    }
}

DirectoryEntry* TableDirectory::getEntry(int index) const {
    if (index < 0 || index >= _numTables) {
        return nullptr;
    }
    return _entries[index];
}

DirectoryEntry* TableDirectory::getEntryByTag(uint32_t tag) const {
    for (int i = 0; i < _numTables; i++) {
        if (_entries[i]->getTag() == tag) {
            return _entries[i];
        }
    }
    return nullptr;
}
