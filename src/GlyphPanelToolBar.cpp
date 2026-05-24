#include "GlyphPanelToolBar.h"
#include "GlyphEdit.h"

GlyphPanelToolBar::GlyphPanelToolBar(QWidget* parent) : QToolBar(parent), _glyphEdit(nullptr) {
    setObjectName("GlyphPanelToolBar");
    createActions();
}

GlyphPanelToolBar::~GlyphPanelToolBar() {
}

void GlyphPanelToolBar::setGlyphEdit(GlyphEdit* glyphEdit) {
    _glyphEdit = glyphEdit;
}

void GlyphPanelToolBar::createActions() {
    _zoomInAction = addAction(tr("Zoom In"));
    _zoomInAction->setShortcut(tr("Ctrl++"));
    connect(_zoomInAction, &QAction::triggered, this, &GlyphPanelToolBar::onZoomIn);
    
    _zoomOutAction = addAction(tr("Zoom Out"));
    _zoomOutAction->setShortcut(tr("Ctrl+-"));
    connect(_zoomOutAction, &QAction::triggered, this, &GlyphPanelToolBar::onZoomOut);
    
    _zoomResetAction = addAction(tr("Reset Zoom"));
    _zoomResetAction->setShortcut(tr("Ctrl+0"));
    connect(_zoomResetAction, &QAction::triggered, this, &GlyphPanelToolBar::onZoomReset);
    
    addSeparator();
    
    _previewAction = addAction(tr("Preview"));
    _previewAction->setCheckable(true);
    connect(_previewAction, &QAction::toggled, this, &GlyphPanelToolBar::onTogglePreview);
    
    _pointsAction = addAction(tr("Show Points"));
    _pointsAction->setCheckable(true);
    _pointsAction->setChecked(true);
    connect(_pointsAction, &QAction::toggled, this, &GlyphPanelToolBar::onTogglePoints);
    
    addSeparator();
    
    _zoomCombo = new QComboBox(this);
    _zoomCombo->addItems({"6.25%", "12.5%", "25%", "50%", "100%", "200%", "400%", "800%"});
    _zoomCombo->setCurrentText("100%");
    addWidget(_zoomCombo);
    connect(_zoomCombo, &QComboBox::currentTextChanged, this, &GlyphPanelToolBar::onZoomLevelChanged);
}

void GlyphPanelToolBar::onZoomIn() {
    if (_glyphEdit) {
        _glyphEdit->setScaleFactor(_glyphEdit->getScaleFactor() * 2);
    }
}

void GlyphPanelToolBar::onZoomOut() {
    if (_glyphEdit) {
        _glyphEdit->setScaleFactor(_glyphEdit->getScaleFactor() * 0.5);
    }
}

void GlyphPanelToolBar::onZoomReset() {
    if (_glyphEdit) {
        _glyphEdit->setScaleFactor(1.0);
    }
}

void GlyphPanelToolBar::onTogglePreview(bool checked) {
    if (_glyphEdit) {
        _glyphEdit->setPreview(checked);
    }
}

void GlyphPanelToolBar::onTogglePoints(bool checked) {
    if (_glyphEdit) {
        _glyphEdit->setDrawControlPoints(checked);
    }
}

void GlyphPanelToolBar::onZoomLevelChanged(const QString& level) {
    if (_glyphEdit) {
        QString temp = level;
        double scale = temp.replace("%", "").toDouble() / 100.0;
        _glyphEdit->setScaleFactor(scale);
    }
}