#ifndef GLYPHPANELTOOLBAR_H
#define GLYPHPANELTOOLBAR_H

#include <QToolBar>
#include <QAction>
#include <QComboBox>

class GlyphEdit;

class GlyphPanelToolBar : public QToolBar {
    Q_OBJECT

public:
    explicit GlyphPanelToolBar(QWidget* parent = nullptr);
    ~GlyphPanelToolBar() override;

    void setGlyphEdit(GlyphEdit* glyphEdit);

private slots:
    void onZoomIn();
    void onZoomOut();
    void onZoomReset();
    void onTogglePreview(bool checked);
    void onTogglePoints(bool checked);
    void onZoomLevelChanged(const QString& level);

private:
    void createActions();
    
    QAction* _zoomInAction;
    QAction* _zoomOutAction;
    QAction* _zoomResetAction;
    QAction* _previewAction;
    QAction* _pointsAction;
    QComboBox* _zoomCombo;
    GlyphEdit* _glyphEdit;
};

#endif