#ifndef GLYFTABLE_H
#define GLYFTABLE_H

#include "Table.h"
#include "LocaTable.h"
#include "GlyphDescription.h"
#include <vector>

class GlyfDescript;

class GlyfTable : public Table {
public:
    GlyfTable(unsigned char* data, unsigned int length);
    GlyfTable();
    ~GlyfTable();

    int getType() const override { return 0x676c7966; } // 'glyf'

    void init(int numGlyphs, LocaTable* loca);
    GlyphDescription* getDescription(int i) const;
    void setDescription(int i, GlyphDescription* desc);

private:
    unsigned char* _buf;
    unsigned int _length;
    std::vector<GlyfDescript*> _descript;
};

#endif