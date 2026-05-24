#include "EditorPrefs.h"
#include <QSettings>

EditorPrefs::EditorPrefs() : _appWindowPos(100, 100), _appWindowSize(800, 600), _treeWidth(200) {
}

void EditorPrefs::load() {
    QSettings settings("Typecast", "Editor");
    _appWindowPos = settings.value("windowPos", QPoint(100, 100)).toPoint();
    _appWindowSize = settings.value("windowSize", QSize(800, 600)).toSize();
    _treeWidth = settings.value("treeWidth", 200).toInt();
}

void EditorPrefs::save() {
    QSettings settings("Typecast", "Editor");
    settings.setValue("windowPos", _appWindowPos);
    settings.setValue("windowSize", _appWindowSize);
    settings.setValue("treeWidth", _treeWidth);
}