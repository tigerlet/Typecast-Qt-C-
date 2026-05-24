#ifndef OTFONT_H
#define OTFONT_H

#include "Table.h"
#include "HeadTable.h"
#include "HheaTable.h"
#include "HmtxTable.h"
#include "MaxpTable.h"
#include "LocaTable.h"
#include "GlyfTable.h"
#include "CmapTable.h"
#include "NameTable.h"
#include "Os2Table.h"
#include "PostTable.h"
#include "Glyph.h"
#include "TableDirectory.h"
#include <vector>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {

class OTFontCollection;

class OTFont {
public:
    explicit OTFont(OTFontCollection* fc, int offset = 0);
    ~OTFont();

    Table* getTable(int tableType) const;
    Os2Table* getOS2Table() const { return _os2; }
    CmapTable* getCmapTable() const { return _cmap; }
    HeadTable* getHeadTable() const { return _head; }
    HheaTable* getHheaTable() const { return _hhea; }
    HmtxTable* getHmtxTable() const { return _hmtx; }
    LocaTable* getLocaTable() const { return _loca; }
    MaxpTable* getMaxpTable() const { return _maxp; }
    NameTable* getNameTable() const { return _name; }
    PostTable* getPostTable() const { return _post; }

    int getAscent() const { return _hhea->getAscender(); }
    int getDescent() const { return _hhea->getDescender(); }
    int getNumGlyphs() const { return _maxp->getNumGlyphs(); }
    Glyph* getGlyph(int i) const;

    TableDirectory* getTableDirectory() const { return _tableDirectory; }

private:
    void parseFontFile();
    void createDefaultGlyphs();

    OTFontCollection* _fc;
    TableDirectory* _tableDirectory;
    std::vector<Table*> _tables;
    int _offset;

    Os2Table* _os2;
    CmapTable* _cmap;
    GlyfTable* _glyf;
    HeadTable* _head;
    HheaTable* _hhea;
    HmtxTable* _hmtx;
    LocaTable* _loca;
    MaxpTable* _maxp;
    NameTable* _name;
    PostTable* _post;
};

} // namespace ot
} // namespace typecast
} // namespace dev
} // namespace java
} // namespace net

#endif