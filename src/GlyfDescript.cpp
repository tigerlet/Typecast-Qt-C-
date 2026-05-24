#include "GlyfDescript.h"
#include "Table.h"

GlyfDescript::GlyfDescript(GlyfTable* parentTable, short numberOfContours, unsigned char*& data) {
    _parentTable = parentTable;
    _numberOfContours = numberOfContours;
    _xMin = readShort(data);
    data += 2;
    _yMin = readShort(data);
    data += 2;
    _xMax = readShort(data);
    data += 2;
    _yMax = readShort(data);
    data += 2;
    _instructions = nullptr;
    _instructionLength = 0;
}

GlyfDescript::GlyfDescript() : _parentTable(nullptr), _numberOfContours(0), _xMin(0), _yMin(0), _xMax(0), _yMax(0), _instructions(nullptr), _instructionLength(0) {
}

void GlyfDescript::readInstructions(unsigned char*& data, int instructionCount) {
    _instructionLength = instructionCount;
    if (instructionCount > 0) {
        _instructions = new unsigned char[instructionCount];
        for (int i = 0; i < instructionCount; i++) {
            _instructions[i] = *data++;
        }
    } else {
        _instructions = nullptr;
    }
}