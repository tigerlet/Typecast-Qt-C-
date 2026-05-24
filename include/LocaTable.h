#ifndef LOCATABLE_H
#define LOCATABLE_H

#include "Table.h"
#include <vector>

class LocaTable : public Table {
public:
    LocaTable(unsigned char* data, unsigned int length);
    LocaTable();
    ~LocaTable();

    int getType() const override { return 0x6c6f6361; } // 'loca'

    void init(int numGlyphs, bool shortEntries);
    int getOffset(int i) const;

private:
    unsigned char* _buf;
    unsigned int _length;
    std::vector<int> _offsets;
    short _factor;
};

#endif