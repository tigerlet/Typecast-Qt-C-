#include "OTFontCollection.h"
#include "OTFont.h"
#include "Table.h"
#include <fstream>
#include <cstring>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {

OTFontCollection::~OTFontCollection() {
    for (auto font : _fonts) {
        delete font;
    }
}

OTFontCollection* OTFontCollection::create(const std::string& path) {
    OTFontCollection* fc = new OTFontCollection();
    fc->setFileName(path);
    
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return fc;
    }
    
    file.seekg(0, std::ios::end);
    std::streampos size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    char* data = new char[size];
    file.read(data, size);
    
    unsigned int tag = readUInt((const unsigned char*)data);
    
    if (tag == 0x74746366) {
        unsigned int numFonts = readUInt((const unsigned char*)data + 8);
        
        for (unsigned int i = 0; i < numFonts; i++) {
            unsigned int offset = readUInt((const unsigned char*)data + 12 + i * 4);
            OTFont* font = new OTFont(fc, offset);
            fc->_fonts.push_back(font);
        }
    } else {
        OTFont* font = new OTFont(fc, 0);
        fc->_fonts.push_back(font);
    }
    
    delete[] data;
    file.close();
    
    return fc;
}

} // namespace ot
} // namespace typecast
} // namespace dev
} // namespace java
} // namespace net