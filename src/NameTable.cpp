#include "NameTable.h"

NameTable::NameTable(unsigned char* data, unsigned int length) {
    // Implementation will be added later
}

std::string NameTable::getString(int nameID) const {
    auto it = _names.find(nameID);
    if (it != _names.end()) {
        return it->second;
    }
    return "";
}

void NameTable::setString(int nameID, const std::string& value) {
    _names[nameID] = value;
}