#include "MainWindow.h"
#include "EditorMenu.h"
#include "GlyphPanel.h"
#include "GlyphEdit.h"
#include "OTFontCollection.h"
#include "OTFont.h"
#include "SVGExporter.h"
#include <QApplication>
#include <QFileDialog>
#include <QMessageBox>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QSplitter>
#include <QTabWidget>
#include <QTextEdit>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QScrollArea>
#include <iostream>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent),
    _menu(nullptr), _tree(nullptr), _splitPane(nullptr),
    _dumpTextArea(nullptr), _glyphPanel(nullptr),
    _tabbedPane(nullptr), _glyphPane(nullptr), _textPane(nullptr),
    _propertyPane(nullptr), _treeSelection(nullptr), _selectedFont(nullptr),
    _selectedCollectionNode(nullptr) {
    
    setWindowTitle("Typecast Editor");
    setWindowIcon(QIcon());
    resize(1024, 768);  // 修改主窗口大小，例如: resize(1200, 800);
    
    _menu = new EditorMenu(this, _properties);
    setMenuBar(_menu->createMenuBar());

    _tree = new QTreeWidget();
    _tree->setHeaderHidden(true);
    _tree->setStyleSheet("QTreeWidget { font-size: 12px; }");  // 修改字体树样式，可调整字体大小、最小宽度等
    
    QTreeWidgetItem* rootItem = new QTreeWidgetItem(_tree);
    rootItem->setText(0, "Fonts");
    
    QTreeWidgetItem* hintItem = new QTreeWidgetItem(rootItem);
    hintItem->setText(0, "Open a font file...");
    hintItem->setFlags(hintItem->flags() & ~Qt::ItemIsSelectable);
    hintItem->setForeground(0, QBrush(Qt::gray));
    
    _tree->expandAll();

    connect(_tree, &QTreeWidget::itemSelectionChanged, this, [this]() {
        QTreeWidgetItem* selected = _tree->currentItem();
        if (selected && selected->text(0).startsWith("Glyph ")) {
            void* fontPtr = selected->data(0, Qt::UserRole).value<void*>();
            int glyphIndex = selected->data(1, Qt::UserRole).toInt();
            
            net::java::dev::typecast::ot::OTFont* font = reinterpret_cast<net::java::dev::typecast::ot::OTFont*>(fontPtr);
            if (font && _glyphPanel) {
                Glyph* glyph = font->getGlyph(glyphIndex);
                if (glyph) {
                    _glyphPanel->getGlyphEdit()->setFont(font);
                    _glyphPanel->getGlyphEdit()->setGlyph(glyph);
                    _glyphPanel->getGlyphEdit()->update();
                }
            }
        }
    });

    createGlyphEditPane();
    createTextPane();
    createPropertyTable();

    _tabbedPane = new QTabWidget();
    _tabbedPane->addTab(_glyphPane, "Contours");
    _tabbedPane->addTab(_textPane, "Dump");
    _tabbedPane->addTab(_propertyPane, "Properties");
    _tabbedPane->setStyleSheet("QTabWidget::tab-bar { alignment: center; }");  // 修改标签页样式，可调整标签宽度、高度、对齐方式等

    _splitPane = new QSplitter(Qt::Horizontal);
    QScrollArea* treeScrollArea = new QScrollArea();
    treeScrollArea->setWidget(_tree);
    treeScrollArea->setWidgetResizable(true);
    _splitPane->addWidget(treeScrollArea);
    _splitPane->addWidget(_tabbedPane);
    _splitPane->setChildrenCollapsible(false);
    _splitPane->setStretchFactor(0, 1);  // 修改左侧字体树比例，当前为1份
    _splitPane->setStretchFactor(1, 4);  // 修改右侧内容面板比例，当前为4份，总和为5份

    setCentralWidget(_splitPane);
    
    setStyleSheet(R"(
        QMainWindow { background-color: #f5f5f5; }
        QSplitter::handle { background-color: #cccccc; width: 3px; }
        QSplitter::handle:hover { background-color: #999999; }
        QTabBar::tab { padding: 8px 16px; }
        QTabBar::tab:selected { background-color: #ffffff; }
    )");
}

void MainWindow::createTextPane() {
    _textPane = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(_textPane);
    _dumpTextArea = new QTextEdit();
    _dumpTextArea->setReadOnly(true);
    _dumpTextArea->setFont(QFont("Monospace", 12));
    layout->addWidget(_dumpTextArea);
}

MainWindow::~MainWindow() {
    delete _menu;
    delete _tree;
    delete _splitPane;
    delete _glyphPanel;
}

void MainWindow::createPropertyTable() {
    _propertyPane = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(_propertyPane);
    QTableWidget* table = new QTableWidget(5, 5);
    QStringList headers = {"First Name", "Last Name", "Sport", "# of Years", "Vegetarian"};
    table->setHorizontalHeaderLabels(headers);
    
    const char* names[] = {"Mary", "Alison", "Kathy", "Mark", "Angela"};
    const char* lastNames[] = {"Campione", "Huml", "Walrath", "Andrews", "Lih"};
    const char* sports[] = {"Snowboarding", "Rowing", "Chasing toddlers", "Speed reading", "Teaching high school"};
    int years[] = {5, 3, 2, 20, 4};
    bool vegetarian[] = {false, true, false, true, false};
    
    for (int i = 0; i < 5; i++) {
        table->setItem(i, 0, new QTableWidgetItem(names[i]));
        table->setItem(i, 1, new QTableWidgetItem(lastNames[i]));
        table->setItem(i, 2, new QTableWidgetItem(sports[i]));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(years[i])));
        table->setItem(i, 4, new QTableWidgetItem(vegetarian[i] ? "Yes" : "No"));
    }
    
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setStretchLastSection(true);
    
    layout->addWidget(table);
}

void MainWindow::createGlyphEditPane() {
    _glyphPanel = new GlyphPanel(_properties);
    _glyphPane = _glyphPanel;
}

void MainWindow::configTabbedPane(QObject* selection) {
    if (!selection || (!selection && !_treeSelection)) {
        _tabbedPane->clear();
    } else if (!_treeSelection || _treeSelection->metaObject()->className() != selection->metaObject()->className()) {
        _tabbedPane->clear();
        _tabbedPane->addTab(_glyphPane, "Contours");
        if (selection)
            _tabbedPane->addTab(_textPane, "Dump");
    }
    _treeSelection = selection;
}

void MainWindow::loadFont(const QString& pathName) {
    try {
        qDebug() << "Loading font:" << pathName;
        net::java::dev::typecast::ot::OTFontCollection* fc = net::java::dev::typecast::ot::OTFontCollection::create(pathName.toStdString());
        qDebug() << "Font collection created, num fonts:" << fc->getNumFonts();
        _fontCollections.push_back(fc);
        
        QTreeWidgetItem* rootItem = _tree->topLevelItem(0);
        if (rootItem) {
            for (int i = rootItem->childCount() - 1; i >= 0; i--) {
                QTreeWidgetItem* child = rootItem->child(i);
                if (child && child->text(0) == "Open a font file...") {
                    delete child;
                    break;
                }
            }
            
            QTreeWidgetItem* fontItem = new QTreeWidgetItem(rootItem);
            fontItem->setText(0, pathName.split('/').last().split('\\').last());
            fontItem->setData(0, Qt::UserRole, QVariant::fromValue((void*)fc));
            
            QTreeWidgetItem* glyphsItem = new QTreeWidgetItem(fontItem);
            glyphsItem->setText(0, "Glyphs");
            
            for (int i = 0; i < fc->getNumFonts(); i++) {
                net::java::dev::typecast::ot::OTFont* font = fc->getFont(i);
                if (font) {
                    int numGlyphs = font->getNumGlyphs();
                    for (int j = 0; j < numGlyphs; j++) {
                        QTreeWidgetItem* glyphItem = new QTreeWidgetItem(glyphsItem);
                        glyphItem->setText(0, QString("Glyph %1").arg(j));
                        glyphItem->setData(0, Qt::UserRole, QVariant::fromValue((void*)font));
                        glyphItem->setData(1, Qt::UserRole, j);
                    }
                }
            }
            
            _tree->expandAll();
        }
    } catch (...) {
        QMessageBox::critical(this, "Exception", "Failed to load font");
    }
}

void MainWindow::openFont() {
    QString filter = "OpenType Fonts (*.ttf *.ttc *.otf *.dfont)";
    QString path = QFileDialog::getOpenFileName(this, "Open Font", "", filter);
    if (!path.isEmpty()) {
        loadFont(path);
        _menu->addMru(path);
    }
}

void MainWindow::closeFont() {
    _fontCollections.pop_back();
    configTabbedPane(nullptr);
    _menu->setSelectedFontCollection(nullptr);
}

void MainWindow::exportFont() {
    if (_selectedFont) {
        QString filter = "Scalable Vector Graphics (*.svg)";
        QString path = QFileDialog::getSaveFileName(this, "Export SVG", "", filter);
        if (!path.isEmpty()) {
            try {
                SVGExporter exporter(_selectedFont);
                exporter.exportSVG(path.toStdString());
            } catch (...) {
                QMessageBox::critical(this, "Exception", "Failed to export SVG");
            }
        }
    }
}

void MainWindow::showAbout() {
    QMessageBox::about(this, "About Typecast", 
        "Typecast Editor\n\nOpenType font editor\n\nVersion 1.0.0");
}

void MainWindow::close() {
    QApplication::quit();
}

void MainWindow::changeGlyphView() {
    if (_glyphPanel) {
        _glyphPanel->getGlyphEdit()->setPreview(_menu->isPreview());
        _glyphPanel->getGlyphEdit()->setDrawControlPoints(_menu->isShowPoints());
        _glyphPanel->getGlyphEdit()->update();
    }
}

void MainWindow::selectElement(net::java::dev::typecast::ot::OTFont* font, void* tn) {
    _selectedFont = font;
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (_glyphPanel) {
        _glyphPanel->setProperties();
    }
    QMainWindow::closeEvent(event);
}

/* ============================================
 * 布局修改说明 - 如何调整程序界面布局
 * ============================================
 * 
 * 1. 修改主窗口大小
 *    修改位置: 第31行
 *    代码: resize(1024, 768);
 *    示例: resize(1200, 800);  // 增大窗口
 * 
 * 2. 修改分割面板比例
 *    修改位置: 第85-86行
 *    代码: 
 *      _splitPane->setStretchFactor(0, 1);  // 左侧字体树
 *      _splitPane->setStretchFactor(1, 4);  // 右侧内容面板
 *    示例: 
 *      _splitPane->setStretchFactor(0, 2);  // 左侧占2份
 *      _splitPane->setStretchFactor(1, 5);  // 右侧占5份
 *    可选: 设置初始分割位置
 *      _splitPane->setSizes({300, 700});  // 左侧300px, 右侧700px
 * 
 * 3. 修改字形面板布局
 *    修改文件: src/GlyphPanel.cpp
 *    使用 QVBoxLayout 的 setContentsMargins() 和 setSpacing()
 *    示例:
 *      layout->setContentsMargins(5, 5, 5, 5);  // 设置边距
 *      layout->setSpacing(5);                    // 设置间距
 *      layout->addWidget(_glyphEdit, 1);        // 编辑器占据大部分空间
 * 
 * 4. 修改工具栏按钮大小
 *    修改文件: src/GlyphPanelToolBar.cpp
 *    使用 setIconSize() 和 setStyleSheet()
 *    示例:
 *      setIconSize(QSize(24, 24));
 *      setStyleSheet("QToolButton { min-width: 80px; min-height: 30px; }");
 * 
 * 5. 修改字形编辑器尺寸
 *    修改文件: src/GlyphEdit.cpp
 *    使用 setMinimumSize() 和 setSizePolicy()
 *    示例:
 *      setMinimumSize(600, 400);
 *      setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
 * 
 * 6. 修改标签页样式
 *    修改位置: 第76行和第94-95行
 *    代码:
 *      _tabbedPane->setStyleSheet("QTabWidget::tab-bar { alignment: center; }");
 *    示例:
 *      _tabbedPane->setStyleSheet("QTabBar::tab { min-width: 100px; min-height: 35px; }");
 * 
 * 7. 修改字体树样式
 *    修改位置: 第38行
 *    代码:
 *      _tree->setStyleSheet("QTreeWidget { font-size: 12px; }");
 *    示例:
 *      _tree->setStyleSheet("QTreeWidget { font-size: 14px; min-width: 250px; }");
 *      _tree->setMinimumWidth(250);  // 设置最小宽度
 * ============================================ */