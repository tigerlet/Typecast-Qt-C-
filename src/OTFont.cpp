#include "OTFont.h"
#include "OTFontCollection.h"
#include "Glyph.h"
#include "Point.h"
#include "GlyfSimpleDescript.h"
#include "TableFactory.h"
#include "Table.h"
#include <fstream>
#include <cstring>
#include <iostream>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {

OTFont::OTFont(OTFontCollection* fc, int offset) : _fc(fc), _tableDirectory(nullptr),
    _tables(), _offset(offset),
    _os2(nullptr), _cmap(nullptr), _glyf(nullptr), _head(nullptr),
    _hhea(nullptr), _hmtx(nullptr), _loca(nullptr), _maxp(nullptr),
    _name(nullptr), _post(nullptr) {
    parseFontFile();
}

void OTFont::parseFontFile() {
    const std::string& path = _fc->getFileName();
    std::cout << "[OTFont] parseFontFile: " << path << std::endl;
    
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cout << "[OTFont] File not found, creating defaults" << std::endl;
        createDefaultGlyphs();
        return;
    }
    std::cout << "[OTFont] File opened" << std::endl;
    
    file.seekg(0, std::ios::end);
    std::streampos size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::cout << "[OTFont] File size: " << size << std::endl;
    
    char* data = new char[size];
    file.read(data, size);
    std::streampos bytesRead = file.gcount();
    std::cout << "[OTFont] Data loaded, bytes read: " << bytesRead << "/" << size << std::endl;
    if (bytesRead != size) {
        std::cout << "[OTFont] ERROR: Incomplete file read!" << std::endl;
        delete[] data;
        file.close();
        createDefaultGlyphs();
        return;
    }
    
    int directoryOffset = 0;
    int tablesOrigin = 0;
    
    unsigned int magic = readUInt((const unsigned char*)data + _offset);
    
    if (magic == 0x00010000 || magic == 0x4F54544F) {
        directoryOffset = _offset;
        tablesOrigin = _offset;
    } else {
        delete[] data;
        file.close();
        createDefaultGlyphs();
        return;
    }
    
    _tableDirectory = new TableDirectory(data + directoryOffset);
    
    int numTables = _tableDirectory->getNumTables();
    _tables.resize(numTables, nullptr);
    
    for (int i = 0; i < numTables; i++) {
        DirectoryEntry* entry = _tableDirectory->getEntry(i);
        unsigned int tableOffset = tablesOrigin + entry->getOffset();
        char* tableData = new char[entry->getLength()];
        memcpy(tableData, data + tableOffset, entry->getLength());
        
        _tables[i] = TableFactory::create(_fc, entry, tableData, entry->getLength());
        
        delete[] tableData;
    }
    
    _os2 = dynamic_cast<Os2Table*>(getTable(0x4F532F32));
    _cmap = dynamic_cast<CmapTable*>(getTable(0x636D6170));
    _glyf = dynamic_cast<GlyfTable*>(getTable(0x676C7966));
    _head = dynamic_cast<HeadTable*>(getTable(0x68656164));
    _hhea = dynamic_cast<HheaTable*>(getTable(0x68686561));
    _hmtx = dynamic_cast<HmtxTable*>(getTable(0x686D7478));
    _loca = dynamic_cast<LocaTable*>(getTable(0x6C6F6361));
    _maxp = dynamic_cast<MaxpTable*>(getTable(0x6D617870));
    _name = dynamic_cast<NameTable*>(getTable(0x6E616D65));
    _post = dynamic_cast<PostTable*>(getTable(0x706F7374));
    
    if (_hmtx && _hhea && _maxp) {
        _hmtx->init(_hhea->getNumberOfHMetrics(), _maxp->getNumGlyphs() - _hhea->getNumberOfHMetrics());
    }
    
    if (_loca && _maxp && _head) {
        _loca->init(_maxp->getNumGlyphs(), _head->getIndexToLocFormat() == 0);
    }
    
    if (_glyf && _maxp && _loca) {
        _glyf->init(_maxp->getNumGlyphs(), _loca);
    }
    
    delete[] data;
    file.close();
}

Table* OTFont::getTable(int tableType) const {
    for (auto table : _tables) {
        if (table && table->getType() == tableType) {
            return table;
        }
    }
    return nullptr;
}

Glyph* OTFont::getGlyph(int i) const {
    if (!_glyf || !_hmtx) {
        return nullptr;
    }
    
    GlyphDescription* desc = _glyf->getDescription(i);
    if (!desc) {
        return nullptr;
    }
    
    return new Glyph(desc, _hmtx->getLeftSideBearing(i), _hmtx->getAdvanceWidth(i));
}

void OTFont::createDefaultGlyphs() {
    _head = new HeadTable();
    _head->setUnitsPerEm(1000);
    _head->setIndexToLocFormat(0);
    
    _hhea = new HheaTable();
    _hhea->setAscender(800);
    _hhea->setDescender(-200);
    _hhea->setNumberOfHMetrics(256);
    
    _maxp = new MaxpTable();
    _maxp->setNumGlyphs(256);
    
    _hmtx = new HmtxTable();
    _hmtx->init(256, 0);
    for (int i = 0; i < 256; i++) {
        _hmtx->setLeftSideBearing(i, 0);
        _hmtx->setAdvanceWidth(i, 600);
    }
    
    _loca = new LocaTable();
    _loca->init(256, false);
    
    _glyf = new GlyfTable();
    _glyf->init(256, _loca);
    
    for (int i = 0; i < 256; i++) {
        GlyfSimpleDescript* desc = new GlyfSimpleDescript();
        if (i == 0) {
            desc->setNumberOfContours(0);
        } else {
            desc->setNumberOfContours(1);
            desc->addEndPtOfContours(3);
            desc->addFlag(1);
            desc->addFlag(1);
            desc->addFlag(1);
            desc->addFlag(1);
            desc->addXCoordinate(0);
            desc->addXCoordinate(500);
            desc->addXCoordinate(500);
            desc->addXCoordinate(0);
            desc->addYCoordinate(0);
            desc->addYCoordinate(0);
            desc->addYCoordinate(700);
            desc->addYCoordinate(700);
        }
        _glyf->setDescription(i, desc);
    }
}

OTFont::~OTFont() {
    delete _tableDirectory;
    for (auto table : _tables) {
        delete table;
    }
    if (_tables.empty()) {
        delete _head;
        delete _hhea;
        delete _hmtx;
        delete _maxp;
        delete _loca;
        delete _glyf;
        delete _cmap;
        delete _os2;
        delete _name;
        delete _post;
    }
}

} // namespace ot
} // namespace typecast
} // namespace dev
} // namespace java
} // namespace net