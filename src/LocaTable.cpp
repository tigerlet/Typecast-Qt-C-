#include "LocaTable.h"

LocaTable::LocaTable(unsigned char* data, unsigned int length) {
    _buf = nullptr;
    _length = length;
    _factor = 0;
    _buf = new unsigned char[length];
    for (unsigned int i = 0; i < length; i++) {
        _buf[i] = data[i];
    }
}

LocaTable::LocaTable() : _buf(nullptr), _length(0), _factor(1) {
}

LocaTable::~LocaTable() {
    delete[] _buf;
}

void LocaTable::init(int numGlyphs, bool shortEntries) {
    if (_buf == nullptr) {
        _offsets.resize(numGlyphs + 1, 0);
        return;
    }

    _offsets.resize(numGlyphs + 1);
    int pos = 0;

    if (shortEntries) {
        _factor = 2;
        for (int i = 0; i <= numGlyphs; i++) {
            _offsets[i] = (_buf[pos] << 8) | _buf[pos + 1];
            pos += 2;
        }
    } else {
        _factor = 1;
        for (int i = 0; i <= numGlyphs; i++) {
            _offsets[i] = (_buf[pos] << 24) | (_buf[pos + 1] << 16) | (_buf[pos + 2] << 8) | _buf[pos + 3];
            pos += 4;
        }
    }

    delete[] _buf;
    _buf = nullptr;
}

int LocaTable::getOffset(int i) const {
    if (i < 0 || i >= static_cast<int>(_offsets.size())) {
        return 0;
    }
    return _offsets[i] * _factor;
}