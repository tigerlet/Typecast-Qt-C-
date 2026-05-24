 #include "CmapFormat6.h"

int CmapFormat6::mapCharCode(int charCode) const {
    if (charCode >= _firstCode && charCode < _firstCode + _entryCount) {
        int index = charCode - _firstCode;
        if (index >= 0 && index < static_cast<int>(_glyphIdArray.size())) {
            return _glyphIdArray[index];
        }
    }
    return 0;
}