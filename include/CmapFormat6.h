#ifndef CMAPFORMAT6_H
#define CMAPFORMAT6_H

#include "CmapFormat.h"
#include <vector>

class CmapFormat6 : public CmapFormat {
public:
    CmapFormat6() : _firstCode(0), _entryCount(0) {}
    virtual ~CmapFormat6() = default;

    int mapCharCode(int charCode) const override;

    void setFirstCode(int value) { _firstCode = value; }
    void setEntryCount(int value) { _entryCount = value; }
    void addGlyphId(int value) { _glyphIdArray.push_back(value); }

private:
    int _firstCode;
    int _entryCount;
    std::vector<int> _glyphIdArray;
};

#endif