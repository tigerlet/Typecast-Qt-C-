#include "GlyphEdit.h"
#include "Glyph.h"
#include "OTFont.h"
#include "HeadTable.h"
#include <QPainter>
#include <QMouseEvent>
#include <algorithm>

GlyphEdit::GlyphEdit(QWidget* parent) : QWidget(parent),
    _glyph(nullptr), _font(nullptr), _scaleFactor(0.25),
    _drawControlPoints(true), _preview(false),
    _translateX(0), _translateY(0) {
    setObjectName("ContourView");
    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);
}

GlyphEdit::~GlyphEdit() {
}

void GlyphEdit::setGlyph(Glyph* glyph) {
    _glyph = glyph;
    _glyphPath = QPainterPath();
    _glyphPathNeedsRebuild = true;
    update();
}

void GlyphEdit::setFont(net::java::dev::typecast::ot::OTFont* font) {
    _font = font;
    if (_font && _font->getHeadTable()) {
        _scaleFactor = 512.0 / _font->getHeadTable()->getUnitsPerEm();
    }
}

void GlyphEdit::setScaleFactor(double factor) {
    _scaleFactor = factor;
    _glyphPathNeedsRebuild = true;
    update();
}

void GlyphEdit::setDrawControlPoints(bool enabled) {
    _drawControlPoints = enabled;
    update();
}

void GlyphEdit::setPreview(bool enabled) {
    _preview = enabled;
    update();
}

void GlyphEdit::modified() {
    _glyphPath = QPainterPath();
    _glyphPathNeedsRebuild = true;
    update();
}

static int midValue(int a, int b) {
    return a + (b - a) / 2;
}

static void addContourToPath(QPainterPath& path, const Glyph* glyph, int startIndex, int count) {
    int offset = 0;
    bool connect = false;
    
    while (offset < count) {
        const Point* point_minus1 = glyph->getPoint(startIndex + ((offset + count - 1) % count));
        const Point* point = glyph->getPoint(startIndex + (offset % count));
        const Point* point_plus1 = glyph->getPoint(startIndex + ((offset + 1) % count));
        const Point* point_plus2 = glyph->getPoint(startIndex + ((offset + 2) % count));
        
        if (point->onCurve && point_plus1->onCurve) {
            if (connect) {
                path.lineTo(point_plus1->x, -point_plus1->y);
            } else {
                path.moveTo(point->x, -point->y);
                path.lineTo(point_plus1->x, -point_plus1->y);
                connect = true;
            }
            offset++;
        } else if (point->onCurve && !point_plus1->onCurve && point_plus2->onCurve) {
            if (connect) {
                path.quadTo(point_plus1->x, -point_plus1->y, point_plus2->x, -point_plus2->y);
            } else {
                path.moveTo(point->x, -point->y);
                path.quadTo(point_plus1->x, -point_plus1->y, point_plus2->x, -point_plus2->y);
                connect = true;
            }
            offset += 2;
        } else if (point->onCurve && !point_plus1->onCurve && !point_plus2->onCurve) {
            int midX = midValue(point_plus1->x, point_plus2->x);
            int midY = midValue(point_plus1->y, point_plus2->y);
            if (connect) {
                path.quadTo(point_plus1->x, -point_plus1->y, midX, -midY);
            } else {
                path.moveTo(point->x, -point->y);
                path.quadTo(point_plus1->x, -point_plus1->y, midX, -midY);
                connect = true;
            }
            offset += 2;
        } else if (!point->onCurve && !point_plus1->onCurve) {
            int midX0 = midValue(point_minus1->x, point->x);
            int midY0 = midValue(point_minus1->y, point->y);
            int midX1 = midValue(point->x, point_plus1->x);
            int midY1 = midValue(point->y, point_plus1->y);
            if (connect) {
                path.quadTo(point->x, -point->y, midX1, -midY1);
            } else {
                path.moveTo(midX0, -midY0);
                path.quadTo(point->x, -point->y, midX1, -midY1);
                connect = true;
            }
            offset++;
        } else if (!point->onCurve && point_plus1->onCurve) {
            int midX = midValue(point_minus1->x, point->x);
            int midY = midValue(point_minus1->y, point->y);
            if (connect) {
                path.quadTo(point->x, -point->y, point_plus1->x, -point_plus1->y);
            } else {
                path.moveTo(midX, -midY);
                path.quadTo(point->x, -point->y, point_plus1->x, -point_plus1->y);
                connect = true;
            }
            offset++;
        } else {
            offset++;
        }
    }
    path.closeSubpath();
}

void GlyphEdit::rebuildGlyphPath() {
    _glyphPath = QPainterPath();
    int firstIndex = 0;
    int count = 0;
    int pointCount = _glyph->getPointCount();
    for (int i = 0; i < pointCount; i++) {
        count++;
        if (_glyph->getPoint(i)->endPt || i == pointCount - 1) {
            addContourToPath(_glyphPath, _glyph, firstIndex, count);
            firstIndex = i + 1;
            count = 0;
        }
    }
    _glyphPathNeedsRebuild = false;
}

void GlyphEdit::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    if (!_glyph || !_font)
        return;

    int unitsPerEm = _font->getHeadTable()->getUnitsPerEm();
    int ascent = _font->getAscent();
    int descent = _font->getDescent();
    
    painter.save();
    painter.translate(width() / 2, height() / 2);
    painter.scale(_scaleFactor, _scaleFactor);
    painter.translate(-unitsPerEm / 2, ascent / 2);

    painter.setPen(Qt::gray);
    painter.drawLine(-unitsPerEm/2, 0, unitsPerEm/2, 0);
    painter.drawLine(0, -ascent, 0, descent);

    painter.setPen(Qt::lightGray);
    painter.drawLine(-unitsPerEm/2, -ascent, unitsPerEm/2, -ascent);
    painter.drawLine(-unitsPerEm/2, descent, unitsPerEm/2, descent);
    painter.drawLine(_glyph->getLeftSideBearing(), -ascent, _glyph->getLeftSideBearing(), descent);
    painter.drawLine(_glyph->getAdvanceWidth(), -ascent, _glyph->getAdvanceWidth(), descent);

    painter.setPen(Qt::black);
    if (_glyphPathNeedsRebuild) {
        rebuildGlyphPath();
    }

    if (_preview) {
        painter.fillPath(_glyphPath, Qt::black);
    } else {
        painter.drawPath(_glyphPath);
    }

    if (_drawControlPoints) {
        painter.restore();
        for (int i = 0; i < _glyph->getPointCount(); i++) {
            const Point* p = _glyph->getPoint(i);
            int x = static_cast<int>(width() / 2 + _scaleFactor * (p->x - unitsPerEm / 2));
            int y = static_cast<int>(height() / 2 + _scaleFactor * (-p->y + ascent / 2));

            if (std::find(_selectedPoints.begin(), _selectedPoints.end(), const_cast<void*>(static_cast<const void*>(p))) != _selectedPoints.end()) {
                painter.setPen(Qt::blue);
                painter.setBrush(Qt::blue);
            } else {
                painter.setPen(Qt::black);
                painter.setBrush(Qt::black);
            }

            if (p->onCurve) {
                painter.fillRect(x - 2, y - 2, 5, 5, Qt::black);
            } else {
                painter.drawRect(x - 2, y - 2, 5, 5);
            }
            painter.drawText(x + 4, y - 4, QString::number(i));
        }
    }
}

void GlyphEdit::mousePressEvent(QMouseEvent* event) {
    Q_UNUSED(event);
}

void GlyphEdit::mouseReleaseEvent(QMouseEvent* event) {
    Q_UNUSED(event);
}

void GlyphEdit::mouseMoveEvent(QMouseEvent* event) {
    Q_UNUSED(event);
}