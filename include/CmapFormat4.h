#ifndef CMAPFORMAT4_H
#define CMAPFORMAT4_H

#include "CmapFormat.h"
#include <vector>

class CmapFormat4 : public CmapFormat {
public:
    CmapFormat4() : _segCountX2(0), _entrySelector(0), _rangeShift(0) {}
    virtual ~CmapFormat4() = default;

    int mapCharCode(int charCode) const override;

    void setSegCountX2(int value) { _segCountX2 = value; }
    void setEntrySelector(int value) { _entrySelector = value; }
    void setRangeShift(int value) { _rangeShift = value; }
    void addEndCount(int value) { _endCount.push_back(value); }
    void addStartCount(int value) { _startCount.push_back(value); }
    void addIdDelta(int value) { _idDelta.push_back(value); }
    void addIdRangeOffset(int value) { _idRangeOffset.push_back(value); }
    void addGlyphId(int value) { _glyphIdArray.push_back(value); }

private:
    int _segCountX2;
    int _entrySelector;
    int _rangeShift;
    std::vector<int> _endCount;
    std::vector<int> _startCount;
    std::vector<int> _idDelta;
    std::vector<int> _idRangeOffset;
    std::vector<int> _glyphIdArray;
};

#endif