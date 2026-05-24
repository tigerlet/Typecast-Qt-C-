#include "CmapFormat4.h"

int CmapFormat4::mapCharCode(int charCode) const {
    int segCount = _segCountX2 / 2;
    for (int i = 0; i < segCount; i++) {
        if (charCode <= _endCount[i] && charCode >= _startCount[i]) {
            if (_idRangeOffset[i] == 0) {
                return (charCode + _idDelta[i]) & 0xFFFF;
            }
            int offset = (_idRangeOffset[i] / 2) + (charCode - _startCount[i]) - (segCount - i);
            if (offset >= 0 && offset < static_cast<int>(_glyphIdArray.size())) {
                return _glyphIdArray[offset];
            }
            return 0;
        }
    }
    return 0;
}