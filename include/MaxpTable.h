#ifndef MAXPTABLE_H
#define MAXPTABLE_H

#include "Table.h"

class MaxpTable : public Table {
public:
    MaxpTable(unsigned char* data, unsigned int length);
    MaxpTable() : _numGlyphs(256) {}
    
    ~MaxpTable() { delete[] _data; }
    
    int getType() const override { return 0x6d617870; } // 'maxp'
    
    unsigned int getNumGlyphs() const { return _numGlyphs; }
    void setNumGlyphs(unsigned int value) { _numGlyphs = value; }
    
private:
    unsigned char* _data = nullptr;
    unsigned int _numGlyphs;
};

#endif