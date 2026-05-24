QT       += core gui widgets

TARGET = TypecastEditor
TEMPLATE = app
CONFIG += console

CONFIG += c++17

SOURCES += \
    src/main.cpp \
    src/MainWindow.cpp \
    src/GlyphEdit.cpp \
    src/GlyphPanel.cpp \
    src/GlyphPanelToolBar.cpp \
    src/GlyphPanelStatusBar.cpp \
    src/EditorMenu.cpp \
    src/EditorPrefs.cpp \
    src/OTFont.cpp \
    src/OTFontCollection.cpp \
    src/Glyph.cpp \
    src/Point.cpp \
    src/TableDirectory.cpp \
    src/TableFactory.cpp \
    src/CmapTable.cpp \
    src/CmapFormat0.cpp \
    src/CmapFormat4.cpp \
    src/CmapFormat6.cpp \
    src/GlyfTable.cpp \
    src/GlyfDescript.cpp \
    src/GlyfSimpleDescript.cpp \
    src/GlyfCompositeDescript.cpp \
    src/HeadTable.cpp \
    src/HheaTable.cpp \
    src/HmtxTable.cpp \
    src/LocaTable.cpp \
    src/MaxpTable.cpp \
    src/NameTable.cpp \
    src/Os2Table.cpp \
    src/PostTable.cpp \
    src/SVGExporter.cpp

HEADERS += \
    include/MainWindow.h \
    include/GlyphEdit.h \
    include/GlyphPanel.h \
    include/GlyphPanelToolBar.h \
    include/GlyphPanelStatusBar.h \
    include/EditorMenu.h \
    include/EditorPrefs.h \
    include/OTFont.h \
    include/OTFontCollection.h \
    include/Glyph.h \
    include/Point.h \
    include/TableDirectory.h \
    include/TableFactory.h \
    include/Table.h \
    include/CmapTable.h \
    include/CmapFormat.h \
    include/CmapFormat0.h \
    include/CmapFormat4.h \
    include/CmapFormat6.h \
    include/GlyfTable.h \
    include/GlyphDescription.h \
    include/GlyfDescript.h \
    include/GlyfSimpleDescript.h \
    include/GlyfCompositeDescript.h \
    include/HeadTable.h \
    include/HheaTable.h \
    include/HmtxTable.h \
    include/LocaTable.h \
    include/MaxpTable.h \
    include/NameTable.h \
    include/Os2Table.h \
    include/PostTable.h \
    include/SVGExporter.h

INCLUDEPATH += $$PWD/include

DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc

QMAKE_CXXFLAGS += -Wall -Wextra
LIBS += -LC:/Qt1/Tools/mingw1120_64/lib/gcc/x86_64-w64-mingw32/11.2.0 -lssp -lssp_nonshared