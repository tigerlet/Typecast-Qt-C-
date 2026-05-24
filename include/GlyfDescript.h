#ifndef GLYFDESCRIPT_H
#define GLYFDESCRIPT_H

#include "GlyphDescription.h"
#include <vector>

class GlyfTable;

class GlyfDescript : public GlyphDescription {
public:
    GlyfDescript(GlyfTable* parentTable, short numberOfContours, unsigned char*& data);
    GlyfDescript();
    virtual ~GlyfDescript() = default;

    int getNumberOfContours() const { return _numberOfContours; }
    short getXMinimum() const { return _xMin; }
    short getYMinimum() const { return _yMin; }
    short getXMaximum() const { return _xMax; }
    short getYMaximum() const { return _yMax; }
    void setNumberOfContours(int value) { _numberOfContours = value; }

protected:
    void readInstructions(unsigned char*& data, int instructionCount);
    unsigned char* getInstructions() const { return _instructions; }

    static const unsigned char onCurve = 1;
    static const unsigned char xShortVector = 2;
    static const unsigned char yShortVector = 4;
    static const unsigned char repeat = 8;
    static const unsigned char xDual = 16;
    static const unsigned char yDual = 32;

    GlyfTable* _parentTable;
    int _numberOfContours;
    short _xMin;
    short _yMin;
    short _xMax;
    short _yMax;
    unsigned char* _instructions;
    int _instructionLength;
};

#endif