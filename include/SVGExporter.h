#ifndef SVGEXPORTER_H
#define SVGEXPORTER_H

#include <string>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {
    class OTFont;
}
}
}
}
}

class SVGExporter {
public:
    explicit SVGExporter(net::java::dev::typecast::ot::OTFont* font);
    ~SVGExporter();

    void exportSVG(const std::string& filePath) const;

private:
    net::java::dev::typecast::ot::OTFont* _font;
};

#endif