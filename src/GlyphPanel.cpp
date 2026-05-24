#include "GlyphPanel.h"
#include "GlyphEdit.h"
#include "GlyphPanelToolBar.h"
#include "GlyphPanelStatusBar.h"
#include <QVBoxLayout>
#include <QPalette>

GlyphPanel::GlyphPanel(QMap<QString, QString>& properties, QWidget* parent)
    : QWidget(parent), _properties(properties) {
    _glyphEdit = new GlyphEdit();
    _toolBar = new GlyphPanelToolBar();
    _glyphPanelStatusBar = new GlyphPanelStatusBar();

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);  // 修改字形面板布局边距，例如: setContentsMargins(5, 5, 5, 5)
    layout->setSpacing(0);                    // 修改字形面板布局间距，例如: setSpacing(5)
    
    _toolBar->setFixedHeight(35);              // 设置工具栏固定高度
    _glyphPanelStatusBar->setFixedHeight(22);  // 设置状态栏固定高度

    _toolBar->setGlyphEdit(_glyphEdit);
    layout->addWidget(_toolBar);              // 添加工具栏，无拉伸因子
    
    _glyphEdit->setBackgroundRole(QPalette::Base);
    _glyphEdit->setAutoFillBackground(true);
    
    bool ok;
    double zoom = _properties.value("Zoom", "0.25").toDouble(&ok);
    if (!ok) zoom = 0.25;
    _glyphEdit->setScaleFactor(zoom);
    
    layout->addWidget(_glyphEdit, 1);         // 添加字形编辑器，拉伸因子为1（占据剩余空间）
    layout->addWidget(_glyphPanelStatusBar);  // 添加状态栏，无拉伸因子
}

GlyphPanel::~GlyphPanel() {
    delete _glyphEdit;
    delete _toolBar;
    delete _glyphPanelStatusBar;
}

void GlyphPanel::setProperties() {
    _properties["Zoom"] = QString::number(_glyphEdit->getScaleFactor());
}