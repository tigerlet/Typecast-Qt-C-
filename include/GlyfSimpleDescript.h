#ifndef GLYFSIMPLEDESCRIPT_H
#define GLYFSIMPLEDESCRIPT_H

#include "Table.h"
#include "GlyfDescript.h"
#include <vector>

class GlyfTable;

class GlyfSimpleDescript : public GlyfDescript {
public:
    GlyfSimpleDescript(GlyfTable* parentTable, short numberOfContours, unsigned char*& data);
    GlyfSimpleDescript();
    virtual ~GlyfSimpleDescript();

    int getPointCount() const override { return _xCoordinates.size(); }
    int getEndPtOfContours(int i) const override;
    int getFlags(int i) const override;
    int getXCoordinate(int i) const override;
    int getYCoordinate(int i) const override;
    bool isComposite() const { return false; }
    int getContourCount() const { return getNumberOfContours(); }

    void addEndPtOfContours(int value);
    void addFlag(int value);
    void addXCoordinate(int value);
    void addYCoordinate(int value);
    void setNumberOfContours(int value);

private:
    void readFlags(int flagCount, unsigned char*& data);
    void readCoords(int count, unsigned char*& data);

    std::vector<int> _endPtsOfContours;
    std::vector<unsigned char> _flags;
    std::vector<short> _xCoordinates;
    std::vector<short> _yCoordinates;
    int _count;
};

#endif