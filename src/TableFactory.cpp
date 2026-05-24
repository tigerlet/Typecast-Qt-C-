  #include "TableFactory.h"
#include "OTFontCollection.h"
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

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {

Table* TableFactory::create(OTFontCollection* fc, DirectoryEntry* de, char* data, unsigned int length) {
    Table* t = nullptr;
    uint32_t tag = de->getTag();
    
    switch(tag) {
        case 0x68656164: // 'head'
            t = new HeadTable((unsigned char*)data, length);
            break;
        case 0x68686561: // 'hhea'
            t = new HheaTable((unsigned char*)data, length);
            break;
        case 0x6d617870: // 'maxp'
            t = new MaxpTable((unsigned char*)data, length);
            break;
        case 0x6c6f6361: // 'loca'
            t = new LocaTable((unsigned char*)data, length);
            break;
        case 0x676c7966: // 'glyf'
            t = new GlyfTable((unsigned char*)data, length);
            break;
        case 0x636d6170: // 'cmap'
            t = new CmapTable((unsigned char*)data, length);
            break;
        case 0x6e616d65: // 'name'
            t = new NameTable((unsigned char*)data, length);
            break;
        case 0x4f532f32: // 'OS/2'
            t = new Os2Table((unsigned char*)data, length);
            break;
        case 0x706f7374: // 'post'
            t = new PostTable((unsigned char*)data, length);
            break;
        case 0x686d7478: // 'hmtx'
            t = new HmtxTable((unsigned char*)data, length);
            break;
    }
    
    return t;
}

}
}
}
}
}