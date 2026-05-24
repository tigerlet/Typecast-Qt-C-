#include "SVGExporter.h"
#include "OTFont.h"
#include "Glyph.h"
#include <fstream>

SVGExporter::SVGExporter(net::java::dev::typecast::ot::OTFont* font) : _font(font) {
}

SVGExporter::~SVGExporter() {
}

void SVGExporter::exportSVG(const std::string& filePath) const {
    std::ofstream file(filePath);
    if (!file.is_open())
        return;

    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\">\n";
    
    int numGlyphs = _font->getNumGlyphs();
    for (int i = 0; i < numGlyphs; i++) {
        Glyph* glyph = _font->getGlyph(i);
        if (glyph && glyph->getPointCount() > 0) {
            file << "<g id=\"glyph" << i << "\">\n";
            
            int advance = glyph->getAdvanceWidth();
            int unitsPerEm = _font->getHeadTable()->getUnitsPerEm();
            
            file << "<path d=\"";
            for (int j = 0; j < glyph->getPointCount(); j++) {
                const Point* p = glyph->getPoint(j);
                if (j == 0 || p->endPt) {
                    file << "M " << p->x << " " << -p->y << " ";
                } else {
                    const Point* prev = glyph->getPoint(j - 1);
                    if (!prev->onCurve || !p->onCurve) {
                        file << "C " << prev->x << " " << -prev->y << " "
                             << p->x << " " << -p->y << " "
                             << p->x << " " << -p->y << " ";
                    } else {
                        file << "L " << p->x << " " << -p->y << " ";
                    }
                }
            }
            file << "\"/>\n";
            file << "</g>\n";
            
            delete glyph;
        }
    }
    
    file << "</svg>\n";
}