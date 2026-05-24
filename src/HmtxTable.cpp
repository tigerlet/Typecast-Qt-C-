#include "HmtxTable.h"
#include "Table.h"

HmtxTable::HmtxTable(unsigned char* data, unsigned int length) : _data(nullptr) {
    _data = new unsigned char[length];
    for (unsigned int i = 0; i < length; i++) {
        _data[i] = data[i];
    }
}

HmtxTable::~HmtxTable() {
    delete[] _data;
}

void HmtxTable::init(int numOfLongHorMetrics, int numOfShortHorMetrics) {
    int total = numOfLongHorMetrics + numOfShortHorMetrics;
    _advanceWidth.resize(total);
    _leftSideBearing.resize(total);

    if (_data != nullptr) {
        int pos = 0;
        int lastWidth = 0;
        for (int i = 0; i < numOfLongHorMetrics; i++) {
            _advanceWidth[i] = readUShort(_data + pos);
            pos += 2;
            _leftSideBearing[i] = readShort(_data + pos);
            pos += 2;
            lastWidth = _advanceWidth[i];
        }
        for (int i = numOfLongHorMetrics; i < total; i++) {
            _advanceWidth[i] = lastWidth;
            _leftSideBearing[i] = readShort(_data + pos);
            pos += 2;
        }
    }
}

short HmtxTable::getLeftSideBearing(int i) const {
    return _leftSideBearing[i];
}

int HmtxTable::getAdvanceWidth(int i) const {
    return _advanceWidth[i];
}

void HmtxTable::setLeftSideBearing(int i, short value) {
    _leftSideBearing[i] = value;
}

void HmtxTable::setAdvanceWidth(int i, int value) {
    _advanceWidth[i] = value;
}