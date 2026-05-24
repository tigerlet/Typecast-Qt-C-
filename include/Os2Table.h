#ifndef OS2TABLE_H
#define OS2TABLE_H

#include "Table.h"

class Os2Table : public Table {
public:
    Os2Table(unsigned char* data, unsigned int length);
    Os2Table() {}
    virtual ~Os2Table() = default;

    int getType() const override { return 0x4f532f32; } // 'OS/2'
};

#endif