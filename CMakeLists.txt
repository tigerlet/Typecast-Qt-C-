cmake_minimum_required(VERSION 3.16)

project(TypecastEditor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(Qt6_DIR "C:/Qt1/6.11.1/mingw_64/lib/cmake/Qt6")
find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

qt_standard_project_setup()

set(PROJECT_SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/GlyphEdit.cpp
    src/GlyphPanel.cpp
    src/GlyphPanelToolBar.cpp
    src/GlyphPanelStatusBar.cpp
    src/EditorMenu.cpp
    src/EditorPrefs.cpp
    src/OTFont.cpp
    src/OTFontCollection.cpp
    src/Glyph.cpp
    src/Point.cpp
    src/TableDirectory.cpp
    src/TableFactory.cpp
    src/CmapTable.cpp
    src/CmapFormat0.cpp
    src/CmapFormat4.cpp
    src/CmapFormat6.cpp
    src/GlyfTable.cpp
    src/GlyfDescript.cpp
    src/GlyfSimpleDescript.cpp
    src/GlyfCompositeDescript.cpp
    src/HeadTable.cpp
    src/HheaTable.cpp
    src/HmtxTable.cpp
    src/LocaTable.cpp
    src/MaxpTable.cpp
    src/NameTable.cpp
    src/Os2Table.cpp
    src/PostTable.cpp
    src/SVGExporter.cpp
)

set(PROJECT_HEADERS
    include/MainWindow.h
    include/GlyphEdit.h
    include/GlyphPanel.h
    include/GlyphPanelToolBar.h
    include/GlyphPanelStatusBar.h
    include/EditorMenu.h
    include/EditorPrefs.h
    include/OTFont.h
    include/OTFontCollection.h
    include/Glyph.h
    include/Point.h
    include/TableDirectory.h
    include/TableFactory.h
    include/Table.h
    include/CmapTable.h
    include/CmapFormat.h
    include/CmapFormat0.h
    include/CmapFormat4.h
    include/CmapFormat6.h
    include/GlyfTable.h
    include/GlyphDescription.h
    include/GlyfDescript.h
    include/GlyfSimpleDescript.h
    include/GlyfCompositeDescript.h
    include/HeadTable.h
    include/HheaTable.h
    include/HmtxTable.h
    include/LocaTable.h
    include/MaxpTable.h
    include/NameTable.h
    include/Os2Table.h
    include/PostTable.h
    include/SVGExporter.h
)

add_executable(TypecastEditor
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
)

target_link_libraries(TypecastEditor PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui)

target_include_directories(TypecastEditor PRIVATE ${PROJECT_SOURCE_DIR}/include)

set_target_properties(TypecastEditor PROPERTIES
    WIN32_EXECUTABLE TRUE
)

install(TARGETS TypecastEditor
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)