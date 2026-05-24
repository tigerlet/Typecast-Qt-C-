#include "Glyph.h"

Glyph::Glyph(GlyphDescription* gd, short lsb, int advance)
    : _leftSideBearing(lsb), _advanceWidth(advance) {
    describe(gd);
}

Glyph::~Glyph() {
    for (auto point : _points) {
        delete point;
    }
}

void Glyph::describe(GlyphDescription* gd) {
    int endPtIndex = 0;
    int pc = gd->getPointCount();
    _points.resize(pc + 2);
    
    for (int i = 0; i < pc; i++) {
        bool endPt = gd->getEndPtOfContours(endPtIndex) == i;
        if (endPt)
            endPtIndex++;
        _points[i] = new Point(gd->getXCoordinate(i), gd->getYCoordinate(i),
                              (gd->getFlags(i) & 1) != 0, endPt);
    }
    _points[pc] = new Point(0, 0, true, true);
    _points[pc + 1] = new Point(_advanceWidth, 0, true, true);
}

void Glyph::reset() {
}

void Glyph::scale(int factor) {
    for (int i = 0; i < _points.size(); i++) {
        _points[i]->x = (_points[i]->x << 10) * factor >> 26;
        _points[i]->y = (_points[i]->y << 10) * factor >> 26;
    }
    _leftSideBearing = (short)(_leftSideBearing * factor >> 6);
    _advanceWidth = _advanceWidth * factor >> 6;
}