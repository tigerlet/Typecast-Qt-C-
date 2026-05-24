#ifndef CMAPFORMAT_H
#define CMAPFORMAT_H

class CmapFormat {
public:
    virtual ~CmapFormat() = default;
    virtual int mapCharCode(int charCode) const = 0;
};

#endif