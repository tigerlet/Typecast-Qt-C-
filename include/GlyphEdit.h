#ifndef GLYPHEDIT_H
#define GLYPHEDIT_H

#include <QWidget>
#include <QPainterPath>
#include <vector>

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

class Glyph;

class GlyphEdit : public QWidget {
    Q_OBJECT

public:
    explicit GlyphEdit(QWidget* parent = nullptr);
    ~GlyphEdit();

    void setGlyph(Glyph* glyph);
    Glyph* getGlyph() const { return _glyph; }

    void setFont(net::java::dev::typecast::ot::OTFont* font);
    net::java::dev::typecast::ot::OTFont* getFont() const { return _font; }

    double getScaleFactor() const { return _scaleFactor; }
    void setScaleFactor(double factor);

    bool isDrawControlPoints() const { return _drawControlPoints; }
    void setDrawControlPoints(bool enabled);

    bool isPreview() const { return _preview; }
    void setPreview(bool enabled);

    void modified();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    void rebuildGlyphPath();

    Glyph* _glyph;
    net::java::dev::typecast::ot::OTFont* _font;
    double _scaleFactor;
    bool _drawControlPoints;
    bool _preview;
    QPainterPath _glyphPath;
    bool _glyphPathNeedsRebuild;
    int _translateX;
    int _translateY;
    std::vector<void*> _selectedPoints;
};

#endif