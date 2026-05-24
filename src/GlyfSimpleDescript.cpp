#include "GlyfSimpleDescript.h"

GlyfSimpleDescript::GlyfSimpleDescript(GlyfTable* parentTable, short numberOfContours, unsigned char*& data)
    : GlyfDescript(parentTable, numberOfContours, data) {
    _endPtsOfContours.resize(numberOfContours);
    for (int i = 0; i < numberOfContours; i++) {
        _endPtsOfContours[i] = readShort(data);
        data += 2;
    }

    if (numberOfContours > 0) {
        _count = _endPtsOfContours[numberOfContours - 1] + 1;
    } else {
        _count = 0;
    }
    _flags.resize(_count);
    _xCoordinates.resize(_count);
    _yCoordinates.resize(_count);

    int instructionCount = readUShort(data);
    data += 2;

    readInstructions(data, instructionCount);
    readFlags(_count, data);
    readCoords(_count, data);
}

GlyfSimpleDescript::GlyfSimpleDescript() : GlyfDescript(), _count(0) {
}

GlyfSimpleDescript::~GlyfSimpleDescript() {
}

int GlyfSimpleDescript::getEndPtOfContours(int i) const {
    return _endPtsOfContours[i];
}

int GlyfSimpleDescript::getFlags(int i) const {
    return _flags[i];
}

int GlyfSimpleDescript::getXCoordinate(int i) const {
    return _xCoordinates[i];
}

int GlyfSimpleDescript::getYCoordinate(int i) const {
    return _yCoordinates[i];
}

void GlyfSimpleDescript::addEndPtOfContours(int value) {
    _endPtsOfContours.push_back(value);
}

void GlyfSimpleDescript::addFlag(int value) {
    _flags.push_back((unsigned char)value);
}

void GlyfSimpleDescript::addXCoordinate(int value) {
    _xCoordinates.push_back((short)value);
}

void GlyfSimpleDescript::addYCoordinate(int value) {
    _yCoordinates.push_back((short)value);
}

void GlyfSimpleDescript::setNumberOfContours(int value) {
    _numberOfContours = value;
}

void GlyfSimpleDescript::readFlags(int flagCount, unsigned char*& data) {
    try {
        for (int index = 0; index < flagCount; ) {
            _flags[index] = *data++;
            if ((_flags[index] & repeat) != 0) {
                int repeats = *data++;
                for (int i = 1; i <= repeats; i++) {
                    _flags[index + i] = _flags[index];
                }
                index += repeats + 1;
            } else {
                index++;
            }
        }
    } catch (...) {
    }
}

void GlyfSimpleDescript::readCoords(int count, unsigned char*& data) {
    short x = 0;
    short y = 0;

    for (int i = 0; i < count; i++) {
        if ((_flags[i] & xDual) != 0) {
            if ((_flags[i] & xShortVector) != 0) {
                x += (short)*data++;
            }
        } else {
            if ((_flags[i] & xShortVector) != 0) {
                x += (short)(-(short)*data++);
            } else {
                x += readShort(data);
                data += 2;
            }
        }
        _xCoordinates[i] = x;
    }

    for (int i = 0; i < count; i++) {
        if ((_flags[i] & yDual) != 0) {
            if ((_flags[i] & yShortVector) != 0) {
                y += (short)*data++;
            }
        } else {
            if ((_flags[i] & yShortVector) != 0) {
                y += (short)(-(short)*data++);
            } else {
                y += readShort(data);
                data += 2;
            }
        }
        _yCoordinates[i] = y;
    }
}