#ifndef GLYPH_H
#define GLYPH_H

#include "GlyphDescription.h"
#include "Point.h"
#include <vector>

class Glyph {
public:
    Glyph(GlyphDescription* gd, short lsb, int advance);
    ~Glyph();

    int getAdvanceWidth() const { return _advanceWidth; }
    short getLeftSideBearing() const { return _leftSideBearing; }
    const Point* getPoint(int i) const { return _points[i]; }
    int getPointCount() const { return _points.size(); }

    void reset();
    void scale(int factor);

private:
    void describe(GlyphDescription* gd);

    short _leftSideBearing;
    int _advanceWidth;
    std::vector<Point*> _points;
};

#endif