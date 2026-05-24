#ifndef HHEATABLE_H
#define HHEATABLE_H

#include "Table.h"

class HheaTable : public Table {
public:
    HheaTable(unsigned char* data, unsigned int length);
    HheaTable() : _ascender(800), _descender(-200), _numberOfHMetrics(256) {}
    
    ~HheaTable() { delete[] _data; }
    
    int getType() const override { return 0x68686561; } // 'hhea'
    
    short getAscender() const { return _ascender; }
    void setAscender(short value) { _ascender = value; }
    
    short getDescender() const { return _descender; }
    void setDescender(short value) { _descender = value; }
    
    short getNumberOfHMetrics() const { return _numberOfHMetrics; }
    void setNumberOfHMetrics(short value) { _numberOfHMetrics = value; }
    
private:
    unsigned char* _data = nullptr;
    short _ascender;
    short _descender;
    short _numberOfHMetrics;
};

#endif