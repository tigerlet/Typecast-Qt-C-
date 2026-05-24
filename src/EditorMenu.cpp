#include "EditorMenu.h"
#include "MainWindow.h"
#include "OTFontCollection.h"
#include <QMenu>
#include <QAction>
#include <QKeySequence>

EditorMenu::EditorMenu(MainWindow* app, QMap<QString, QString>& properties)
    : _app(app), _properties(properties), _selectedFontCollection(nullptr),
      _closeMenuItem(nullptr), _previewMenuItem(nullptr), _showPointsMenuItem(nullptr) {
}

EditorMenu::~EditorMenu() {
}

QMenuBar* EditorMenu::createMenuBar() {
    QMenuBar* menuBar = new QMenuBar();
    menuBar->addMenu(createFileMenu());
    menuBar->addMenu(createEditMenu());
    menuBar->addMenu(createViewMenu());
    menuBar->addMenu(createHelpMenu());
    return menuBar;
}

QMenu* EditorMenu::createFileMenu() {
    QMenu* menu = new QMenu("&File");
    
    QAction* newAction = menu->addAction("&New");
    newAction->setShortcut(QKeySequence::New);
    
    menu->addSeparator();
    
    QAction* openAction = menu->addAction("&Open...");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, _app, &MainWindow::openFont);
    
    _closeMenuItem = menu->addAction("&Close");
    _closeMenuItem->setEnabled(false);
    _closeMenuString = _closeMenuItem->text();
    connect(_closeMenuItem, &QAction::triggered, _app, &MainWindow::closeFont);
    
    menu->addSeparator();
    
    QAction* saveAction = menu->addAction("&Save");
    saveAction->setShortcut(QKeySequence::Save);
    
    QAction* saveAsAction = menu->addAction("Save &As...");
    
    QAction* exportAction = menu->addAction("E&xport...");
    connect(exportAction, &QAction::triggered, _app, &MainWindow::exportFont);
    
    menu->addSeparator();
    
    QAction* prefsAction = menu->addAction("Preferenc&es...");
    
    menu->addSeparator();
    
    bool foundMru = false;
    for (int i = 0; i < 4; i++) {
        QString mru = _properties.value(QString("MRU%1").arg(i));
        if (!mru.isEmpty()) {
            foundMru = true;
            QAction* mruAction = menu->addAction(mru);
            connect(mruAction, &QAction::triggered, [this, mru]() {
                _app->loadFont(mru);
            });
        }
    }
    
    if (!foundMru) {
        QAction* mruAction = menu->addAction("Recently used files");
        mruAction->setEnabled(false);
    }
    
    menu->addSeparator();
    
    QAction* exitAction = menu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, _app, &MainWindow::close);
    
    return menu;
}

QMenu* EditorMenu::createEditMenu() {
    QMenu* menu = new QMenu("&Edit");
    
    QAction* undoAction = menu->addAction("&Undo");
    undoAction->setShortcut(QKeySequence::Undo);
    
    QAction* redoAction = menu->addAction("&Redo");
    redoAction->setShortcut(QKeySequence::Redo);
    
    menu->addSeparator();
    
    QAction* cutAction = menu->addAction("Cu&t");
    cutAction->setShortcut(QKeySequence::Cut);
    
    QAction* copyAction = menu->addAction("&Copy");
    copyAction->setShortcut(QKeySequence::Copy);
    
    QAction* pasteAction = menu->addAction("&Paste");
    pasteAction->setShortcut(QKeySequence::Paste);
    
    QAction* clearAction = menu->addAction("Clea&r");
    clearAction->setShortcut(Qt::Key_Delete);
    
    QAction* selectAllAction = menu->addAction("Select &All");
    selectAllAction->setShortcut(QKeySequence::SelectAll);
    
    return menu;
}

QMenu* EditorMenu::createViewMenu() {
    QMenu* menu = new QMenu("&View");
    
    _previewMenuItem = menu->addAction("&Preview");
    _previewMenuItem->setCheckable(true);
    _previewMenuItem->setShortcut(Qt::Key_L + Qt::CTRL);
    connect(_previewMenuItem, &QAction::triggered, _app, &MainWindow::changeGlyphView);
    
    _showPointsMenuItem = menu->addAction("&Show Points");
    _showPointsMenuItem->setCheckable(true);
    _showPointsMenuItem->setChecked(true);
    _showPointsMenuItem->setShortcut(Qt::Key_P + Qt::CTRL);
    connect(_showPointsMenuItem, &QAction::triggered, _app, &MainWindow::changeGlyphView);
    
    QMenu* zoomMenu = menu->addMenu("&Magnification");
    
    QAction* fitAction = zoomMenu->addAction("Fit in &Window");
    
    zoomMenu->addSeparator();
    
    zoomMenu->addAction("6.25%")->setShortcut(Qt::Key_1 + Qt::CTRL);
    zoomMenu->addAction("12.5%")->setShortcut(Qt::Key_2 + Qt::CTRL);
    zoomMenu->addAction("25%")->setShortcut(Qt::Key_3 + Qt::CTRL);
    zoomMenu->addAction("50%")->setShortcut(Qt::Key_4 + Qt::CTRL);
    zoomMenu->addAction("100%")->setShortcut(Qt::Key_5 + Qt::CTRL);
    zoomMenu->addAction("200%")->setShortcut(Qt::Key_6 + Qt::CTRL);
    
    return menu;
}

QMenu* EditorMenu::createHelpMenu() {
    QMenu* menu = new QMenu("&Help");
    
    QAction* aboutAction = menu->addAction("&About");
    connect(aboutAction, &QAction::triggered, _app, &MainWindow::showAbout);
    
    return menu;
}

void EditorMenu::setSelectedFontCollection(net::java::dev::typecast::ot::OTFontCollection* fc) {
    _selectedFontCollection = fc;
    if (_selectedFontCollection) {
        _closeMenuItem->setText(QString("%1 \"%2\"").arg(_closeMenuString).arg(QString::fromStdString(_selectedFontCollection->getFileName())));
        _closeMenuItem->setEnabled(true);
    } else {
        _closeMenuItem->setText(_closeMenuString);
        _closeMenuItem->setEnabled(false);
    }
}

bool EditorMenu::isPreview() const {
    return _previewMenuItem && _previewMenuItem->isChecked();
}

bool EditorMenu::isShowPoints() const {
    return _showPointsMenuItem && _showPointsMenuItem->isChecked();
}

void EditorMenu::addMru(const QString& mru) {
    QString current = mru;
    for (int i = 0; i < 4; i++) {
        QString key = QString("MRU%1").arg(i);
        QString oldMru = _properties.value(key);
        _properties[key] = current;
        current = oldMru;
        if (current.isEmpty())
            break;
    }
}