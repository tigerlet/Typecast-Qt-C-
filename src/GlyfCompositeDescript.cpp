#include "GlyfCompositeDescript.h"
#include "GlyfTable.h"

GlyfCompositeDescript::GlyfCompositeDescript(GlyfTable* glyf, unsigned char* data) : GlyfDescript() {
    // Implementation will be added later
}

void GlyfCompositeDescript::addComponent(const GlyfCompositeComp& comp) {
    _components.push_back(comp);
}