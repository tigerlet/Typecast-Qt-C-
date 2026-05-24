#ifndef TABLE_H
#define TABLE_H

#include <cstdint>

inline uint16_t readUShort(const unsigned char* data) {
    return (uint16_t)data[0] << 8 | (uint16_t)data[1];
}

inline int16_t readShort(const unsigned char* data) {
    return (int16_t)((uint16_t)data[0] << 8 | (uint16_t)data[1]);
}

inline uint32_t readUInt(const unsigned char* data) {
    return (uint32_t)data[0] << 24 | (uint32_t)data[1] << 16 | (uint32_t)data[2] << 8 | (uint32_t)data[3];
}

inline int32_t readInt(const unsigned char* data) {
    return (int32_t)((uint32_t)data[0] << 24 | (uint32_t)data[1] << 16 | (uint32_t)data[2] << 8 | (uint32_t)data[3]);
}

class Table {
public:
    virtual ~Table() = default;
    virtual int getType() const = 0;
};

#endif