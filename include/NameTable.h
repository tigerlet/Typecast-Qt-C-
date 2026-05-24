#ifndef NAMETABLE_H
#define NAMETABLE_H

#include "Table.h"
#include <vector>
#include <map>
#include <string>

class NameTable : public Table {
public:
    NameTable(unsigned char* data, unsigned int length);
    NameTable() {}
    virtual ~NameTable() = default;

    int getType() const override { return 0x6e616d65; } // 'name'

    std::string getString(int nameID) const;
    void setString(int nameID, const std::string& value);

private:
    std::map<int, std::string> _names;
};

#endif