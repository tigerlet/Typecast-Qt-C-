#ifndef GLYPHPANELSTATUSBAR_H
#define GLYPHPANELSTATUSBAR_H

#include <QStatusBar>
#include <QLabel>

class GlyphPanelStatusBar : public QStatusBar {
    Q_OBJECT

public:
    explicit GlyphPanelStatusBar(QWidget* parent = nullptr);
    ~GlyphPanelStatusBar() override;

    void setGlyphInfo(int glyphIndex, int pointCount, int contourCount);
    void setFontInfo(const QString& fontName, int unitsPerEm, int glyphCount);
    void clear();

private:
    QLabel* _glyphLabel;
    QLabel* _fontLabel;
    QLabel* _pointLabel;
};

#endif