#include "GlyphPanelStatusBar.h"

GlyphPanelStatusBar::GlyphPanelStatusBar(QWidget* parent) : QStatusBar(parent) {
    _glyphLabel = new QLabel(tr("Glyph: -"));
    _fontLabel = new QLabel(tr("Font: -"));
    _pointLabel = new QLabel(tr("Points: -"));
    
    addWidget(_fontLabel);
    addPermanentWidget(_glyphLabel);
    addPermanentWidget(_pointLabel);
    
    setStyleSheet("QStatusBar { background-color: #f0f0f0; } QLabel { padding: 0 10px; }");
}

GlyphPanelStatusBar::~GlyphPanelStatusBar() {
}

void GlyphPanelStatusBar::setGlyphInfo(int glyphIndex, int pointCount, int contourCount) {
    _glyphLabel->setText(tr("Glyph: %1").arg(glyphIndex));
    _pointLabel->setText(tr("Points: %1, Contours: %2").arg(pointCount).arg(contourCount));
}

void GlyphPanelStatusBar::setFontInfo(const QString& fontName, int unitsPerEm, int glyphCount) {
    _fontLabel->setText(tr("Font: %1, Units: %2, Glyphs: %3").arg(fontName).arg(unitsPerEm).arg(glyphCount));
}

void GlyphPanelStatusBar::clear() {
    _glyphLabel->setText(tr("Glyph: -"));
    _fontLabel->setText(tr("Font: -"));
    _pointLabel->setText(tr("Points: -"));
}