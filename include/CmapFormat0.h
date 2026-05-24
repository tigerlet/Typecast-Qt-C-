#ifndef CMAPFORMAT0_H
#define CMAPFORMAT0_H

#include "CmapFormat.h"
#include <vector>

class CmapFormat0 : public CmapFormat {
public:
    CmapFormat0() {}
    virtual ~CmapFormat0() = default;

    int mapCharCode(int charCode) const override;

    void setGlyphId(int index, unsigned char value);

private:
    unsigned char _glyphIdArray[256] = {0};
};

#endif