#ifndef POSTTABLE_H
#define POSTTABLE_H

#include "Table.h"

class PostTable : public Table {
public:
    PostTable(unsigned char* data, unsigned int length);
    PostTable() {}
    virtual ~PostTable() = default;

    int getType() const override { return 0x706f7374; } // 'post'
};

#endif