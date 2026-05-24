#ifndef EDITORPREFS_H
#define EDITORPREFS_H

#include <QPoint>
#include <QSize>

class EditorPrefs {
public:
    EditorPrefs();

    QPoint getAppWindowPos() const { return _appWindowPos; }
    void setAppWindowPos(const QPoint& pos) { _appWindowPos = pos; }

    QSize getAppWindowSize() const { return _appWindowSize; }
    void setAppWindowSize(const QSize& size) { _appWindowSize = size; }

    int getTreeWidth() const { return _treeWidth; }
    void setTreeWidth(int width) { _treeWidth = width; }

    void load();
    void save();

private:
    QPoint _appWindowPos;
    QSize _appWindowSize;
    int _treeWidth;
};

#endif