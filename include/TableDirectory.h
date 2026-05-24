#ifndef TABLEDIRECTORY_H
#define TABLEDIRECTORY_H

#include "DirectoryEntry.h"
#include <vector>

class TableDirectory {
public:
    TableDirectory(char* data);
    
    short getNumTables() const { return _numTables; }
    DirectoryEntry* getEntry(int index) const;
    DirectoryEntry* getEntryByTag(uint32_t tag) const;
    
private:
    int _version;
    short _numTables;
    short _searchRange;
    short _entrySelector;
    short _rangeShift;
    std::vector<DirectoryEntry*> _entries;
};

#endif
