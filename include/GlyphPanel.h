#ifndef GLYPHPANEL_H
#define GLYPHPANEL_H

#include <QWidget>
#include <QMap>
#include <QString>

class GlyphEdit;
class GlyphPanelToolBar;
class GlyphPanelStatusBar;

class GlyphPanel : public QWidget {
    Q_OBJECT

public:
    explicit GlyphPanel(QMap<QString, QString>& properties, QWidget* parent = nullptr);
    ~GlyphPanel();

    GlyphEdit* getGlyphEdit() const { return _glyphEdit; }
    void setProperties();

private:
    GlyphEdit* _glyphEdit;
    GlyphPanelToolBar* _toolBar;
    GlyphPanelStatusBar* _glyphPanelStatusBar;
    QMap<QString, QString>& _properties;
};

#endif