#ifndef TABLEFACTORY_H
#define TABLEFACTORY_H

#include "Table.h"
#include "DirectoryEntry.h"

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {

class OTFontCollection;

class TableFactory {
public:
    static Table* create(OTFontCollection* fc, DirectoryEntry* de, char* data, unsigned int length);
};

}
}
}
}
}

#endif