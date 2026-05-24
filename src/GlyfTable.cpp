#include "GlyfTable.h"
#include "GlyfSimpleDescript.h"
#include "GlyfCompositeDescript.h"

GlyfTable::GlyfTable(unsigned char* data, unsigned int length) {
    _buf = nullptr;
    _length = length;
    _buf = new unsigned char[length];
    for (unsigned int i = 0; i < length; i++) {
        _buf[i] = data[i];
    }
}

GlyfTable::GlyfTable() : _buf(nullptr), _length(0) {
}

GlyfTable::~GlyfTable() {
    delete[] _buf;
    for (auto desc : _descript) {
        delete desc;
    }
}

void GlyfTable::init(int numGlyphs, LocaTable* loca) {
    if (_buf == nullptr) {
        _descript.resize(numGlyphs, nullptr);
        return;
    }

    _descript.resize(numGlyphs, nullptr);

    for (int i = 0; i < numGlyphs; i++) {
        int len = loca->getOffset(i + 1) - loca->getOffset(i);
        if (len > 0) {
            unsigned char* data = _buf + loca->getOffset(i);
            short numberOfContours = readShort(data);
            if (numberOfContours >= 0) {
                unsigned char* ptr = data + 2;
                _descript[i] = new GlyfSimpleDescript(this, numberOfContours, ptr);
            }
        } else {
            _descript[i] = nullptr;
        }
    }

    for (int i = 0; i < numGlyphs; i++) {
        int len = loca->getOffset(i + 1) - loca->getOffset(i);
        if (len <= 0) {
            continue;
        }
        unsigned char* data = _buf + loca->getOffset(i);
        short numberOfContours = readShort(data);
        if (numberOfContours < 0) {
            unsigned char* ptr = data + 2;
            _descript[i] = new GlyfCompositeDescript(this, ptr);
        }
    }

    delete[] _buf;
    _buf = nullptr;
}

GlyphDescription* GlyfTable::getDescription(int i) const {
    if (i < 0 || i >= static_cast<int>(_descript.size())) {
        return nullptr;
    }
    return _descript[i];
}

void GlyfTable::setDescription(int i, GlyphDescription* desc) {
    if (i >= 0 && i < static_cast<int>(_descript.size())) {
        delete _descript[i];
        _descript[i] = dynamic_cast<GlyfDescript*>(desc);
    }
}