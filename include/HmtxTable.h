#ifndef HMTXTABLE_H
#define HMTXTABLE_H

#include "Table.h"
#include <vector>

class HmtxTable : public Table {
public:
    HmtxTable() : _data(nullptr) {}
    HmtxTable(unsigned char* data, unsigned int length);
    ~HmtxTable();

    int getType() const override { return 0x686d7478; } // 'hmtx'

    void init(int numOfLongHorMetrics, int numOfShortHorMetrics);
    short getLeftSideBearing(int i) const;
    int getAdvanceWidth(int i) const;

    void setLeftSideBearing(int i, short value);
    void setAdvanceWidth(int i, int value);

private:
    unsigned char* _data;
    std::vector<int> _advanceWidth;
    std::vector<short> _leftSideBearing;
};

#endif