#ifndef CMAPTABLE_H
#define CMAPTABLE_H

#include "Table.h"
#include <vector>

class CmapFormat;

class CmapTable : public Table {
public:
    CmapTable(unsigned char* data, unsigned int length);
    CmapTable() {}
    virtual ~CmapTable();

    int getType() const override { return 0x636d6170; } // 'cmap'

    void addFormat(CmapFormat* format);
    int mapCharCode(int charCode) const;

private:
    std::vector<CmapFormat*> _formats;
};

#endif