#ifndef HEADTABLE_H
#define HEADTABLE_H

#include "Table.h"

class HeadTable : public Table {
public:
    HeadTable(unsigned char* data, unsigned int length);
    HeadTable() : _unitsPerEm(1000), _indexToLocFormat(0) {}
    
    ~HeadTable() { delete[] _data; }
    
    int getType() const override { return 0x68656164; } // 'head'
    
    short getUnitsPerEm() const { return _unitsPerEm; }
    void setUnitsPerEm(short value) { _unitsPerEm = value; }
    
    int getIndexToLocFormat() const { return _indexToLocFormat; }
    void setIndexToLocFormat(int value) { _indexToLocFormat = value; }
    
private:
    unsigned char* _data = nullptr;
    short _unitsPerEm;
    int _indexToLocFormat;
};

#endif