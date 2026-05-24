#ifndef EDITORMENU_H
#define EDITORMENU_H

#include <QMenuBar>
#include <QMap>
#include <QString>

namespace net {
namespace java {
namespace dev {
namespace typecast {
namespace ot {
    class OTFontCollection;
}
}
}
}
}

class MainWindow;

class EditorMenu : public QObject {
    Q_OBJECT

public:
    EditorMenu(MainWindow* app, QMap<QString, QString>& properties);
    ~EditorMenu();

    QMenuBar* createMenuBar();

    net::java::dev::typecast::ot::OTFontCollection* getSelectedFontCollection() const { return _selectedFontCollection; }
    void setSelectedFontCollection(net::java::dev::typecast::ot::OTFontCollection* fc);

    bool isPreview() const;
    bool isShowPoints() const;

    void addMru(const QString& mru);

private:
    QMenu* createFileMenu();
    QMenu* createEditMenu();
    QMenu* createViewMenu();
    QMenu* createHelpMenu();

    MainWindow* _app;
    QMap<QString, QString>& _properties;
    net::java::dev::typecast::ot::OTFontCollection* _selectedFontCollection;
    QAction* _closeMenuItem;
    QString _closeMenuString;
    QAction* _previewMenuItem;
    QAction* _showPointsMenuItem;
};

#endif