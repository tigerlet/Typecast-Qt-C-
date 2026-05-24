#ifndef GLYFCOMPOSITEDESCRIPT_H
#define GLYFCOMPOSITEDESCRIPT_H

#include "GlyfDescript.h"
#include <vector>

struct GlyfCompositeComp {
    int glyphIndex;
    int argument1;
    int argument2;
    int flags;
};

class GlyfTable;

class GlyfCompositeDescript : public GlyfDescript {
public:
    GlyfCompositeDescript(GlyfTable* glyf, unsigned char* data);
    GlyfCompositeDescript() : GlyfDescript() {}
    virtual ~GlyfCompositeDescript() = default;

    int getPointCount() const override { return 0; }
    int getEndPtOfContours(int i) const override { return 0; }
    int getFlags(int i) const override { return 0; }
    int getXCoordinate(int i) const override { return 0; }
    int getYCoordinate(int i) const override { return 0; }

    const std::vector<GlyfCompositeComp>& getComponents() const { return _components; }
    void addComponent(const GlyfCompositeComp& comp);

private:
    std::vector<GlyfCompositeComp> _components;
};

#endif