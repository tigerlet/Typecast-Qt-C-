#include "CmapFormat0.h"

int CmapFormat0::mapCharCode(int charCode) const {
    if (charCode >= 0 && charCode < 256) {
        return _glyphIdArray[charCode];
    }
    return 0;
}

void CmapFormat0::setGlyphId(int index, unsigned char value) {
    if (index >= 0 && index < 256) {
        _glyphIdArray[index] = value;
    }
}