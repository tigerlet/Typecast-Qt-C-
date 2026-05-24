#ifndef GLYPHDESCRIPTION_H
#define GLYPHDESCRIPTION_H

class GlyphDescription {
public:
    virtual ~GlyphDescription() = default;
    virtual int getPointCount() const = 0;
    virtual int getEndPtOfContours(int i) const = 0;
    virtual int getFlags(int i) const = 0;
    virtual int getXCoordinate(int i) const = 0;
    virtual int getYCoordinate(int i) const = 0;
};

#endif