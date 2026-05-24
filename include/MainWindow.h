#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include <QString>
#include <vector>
#include <QTreeWidget>
#include <QSplitter>
#include <QTextEdit>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {
    class OTFontCollection;
    class OTFont;
}
}
}
}
}

class EditorMenu;
class GlyphPanel;
class GlyfDescript;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    void loadFont(const QString& pathName);
    void openFont();
    void closeFont();
    void exportFont();
    void showAbout();
    void close();
    void changeGlyphView();

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void createTextPane();
    void createPropertyTable();
    void createGlyphEditPane();
    void configTabbedPane(QObject* selection);
    void selectElement(net::java::dev::typecast::ot::OTFont* font, void* tn);

    EditorMenu* _menu;
    QTreeWidget* _tree;
    QSplitter* _splitPane;
    QTextEdit* _dumpTextArea;
    GlyphPanel* _glyphPanel;
    std::vector<net::java::dev::typecast::ot::OTFontCollection*> _fontCollections;
    QMap<QString, QString> _properties;
    QTabWidget* _tabbedPane;
    QWidget* _glyphPane;
    QWidget* _textPane;
    QWidget* _propertyPane;
    QObject* _treeSelection;
    net::java::dev::typecast::ot::OTFont* _selectedFont;
    void* _selectedCollectionNode;
};

#endif