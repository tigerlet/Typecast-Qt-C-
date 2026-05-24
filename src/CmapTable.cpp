#include "CmapTable.h"
#include "CmapFormat.h"

CmapTable::CmapTable(unsigned char* data, unsigned int length) {
    // Implementation will be added later
}

CmapTable::~CmapTable() {
    for (auto format : _formats) {
        delete format;
    }
}

void CmapTable::addFormat(CmapFormat* format) {
    _formats.push_back(format);
}

int CmapTable::mapCharCode(int charCode) const {
    for (auto format : _formats) {
        int glyphId = format->mapCharCode(charCode);
        if (glyphId != 0) {
            return glyphId;
        }
    }
    return 0;
}