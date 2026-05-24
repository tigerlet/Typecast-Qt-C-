#ifndef OTFONTCOLLECTION_H
#define OTFONTCOLLECTION_H

#include "OTFont.h"
#include <vector>
#include <string>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {

class OTFontCollection {
public:
    OTFontCollection() : _offset(0) {}
    ~OTFontCollection();

    static OTFontCollection* create(const std::string& path);

    int getNumFonts() const { return _fonts.size(); }
    OTFont* getFont(int i) const { return _fonts[i]; }
    const std::string& getFileName() const { return _fileName; }
    void setFileName(const std::string& value) { _fileName = value; }
    int getOffset() const { return _offset; }
    void setOffset(int value) { _offset = value; }

private:
    std::vector<OTFont*> _fonts;
    std::string _fileName;
    int _offset;
};

} // namespace ot
} // namespace typecast
} // namespace dev
} // namespace java
} // namespace net

#endif