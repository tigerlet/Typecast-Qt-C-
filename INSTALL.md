# Typecast C++ Installation and Usage Guide

## Directory Structure

```
typecast.c++/
├── README.md                 # Complete design documentation
├── INSTALL.md               # This installation guide
├── PROJECT_SUMMARY.md       # Project summary
├── QUICKSTART.md            # Quick start guide
├── CORRECTIONS.md           # Correction records
├── typecast.pro             # Qt project file
├── src/                     # C++ source code
│   ├── main.cpp             # Main program entry
│   ├── OTFont.cpp           # Font class
│   ├── OTFontCollection.cpp # Font collection
│   ├── Glyph.cpp            # Glyph class
│   ├── Point.cpp            # Point class
│   ├── TableDirectory.cpp   # Table directory
│   ├── TableFactory.cpp     # Table factory
│   ├── MainWindow.cpp       # Main window
│   ├── GlyphEdit.cpp        # Glyph editor
│   ├── GlyphPanel.cpp       # Glyph panel
│   ├── GlyphPanelToolBar.cpp # Toolbar
│   ├── GlyphPanelStatusBar.cpp # Status bar
│   ├── EditorMenu.cpp       # Menu system
│   ├── EditorPrefs.cpp      # Preferences
│   ├── SVGExporter.cpp      # SVG exporter
│   └── table/               # Table parsing module
│       ├── HeadTable.cpp    # Header table
│       ├── MaxpTable.cpp    # Maximum profile table
│       ├── HheaTable.cpp    # Horizontal header table
│       ├── HmtxTable.cpp    # Horizontal metrics table
│       ├── GlyfTable.cpp    # Glyph table
│       ├── LocaTable.cpp    # Glyph location table
│       ├── CmapTable.cpp    # Character mapping table
│       ├── NameTable.cpp    # Naming table
│       ├── Os2Table.cpp     # OS/2 table
│       └── PostTable.cpp    # PostScript table
├── include/                 # Header files
│   ├── OTFont.h
│   ├── OTFontCollection.h
│   ├── Glyph.h
│   ├── Point.h
│   ├── Table.h
│   ├── TableDirectory.h
│   ├── TableFactory.h
│   ├── DirectoryEntry.h
│   ├── MainWindow.h
│   ├── GlyphEdit.h
│   ├── GlyphPanel.h
│   ├── GlyphPanelToolBar.h
│   ├── GlyphPanelStatusBar.h
│   ├── EditorMenu.h
│   ├── EditorPrefs.h
│   ├── SVGExporter.h
│   └── table/               # Table headers
│       ├── HeadTable.h
│       ├── MaxpTable.h
│       ├── HheaTable.h
│       ├── HmtxTable.h
│       ├── GlyfTable.h
│       ├── LocaTable.h
│       ├── CmapTable.h
│       ├── NameTable.h
│       ├── Os2Table.h
│       └── PostTable.h
└── build/                   # Build output directory
```

## System Requirements

- **Compiler**: MSVC 2019+, GCC 8+, Clang 9+
- **Qt**: Qt 6.x (with Qt Widgets, Qt GUI modules)
- **Operating System**: Windows 10+, macOS 10.15+, Linux (Ubuntu 20.04+)
- **Build System**: qmake (included with Qt)

## Installation Steps

### 1. Install Qt

Download and install Qt from the [official website](https://www.qt.io/download):

- Select Qt 6.x version (recommended: 6.5 or later)
- Include the following components:
  - Qt Widgets
  - Qt GUI
  - qmake
  - MinGW or MSVC compiler (depending on your platform)

### 2. Build the Project

#### Method 1: Using Qt Creator (Recommended)

1. Open Qt Creator
2. Click **File → Open File or Project**
3. Select `typecast.pro` from the project directory
4. Click **Configure Project**
5. Select the appropriate build kit (Desktop Qt 6.x)
6. Click **Build → Build All** (or press Ctrl+B)

#### Method 2: Using Command Line

```bash
# Create build directory
mkdir build && cd build

# Run qmake
qmake ..

# Build (Windows - MinGW)
mingw32-make

# Build (Windows - MSVC)
nmake

# Build (macOS/Linux)
make
```

### 3. Run the Application

#### From Qt Creator
- Click the **Run** button (green arrow)

#### From Command Line
```bash
# Windows
cd build/debug
typecast.exe

# macOS
cd build/Debug
./typecast.app/Contents/MacOS/typecast

# Linux
cd build/debug
./typecast
```

## Feature Description

### Implemented Features

1. **Font File Loading**
   - Supports TTF (TrueType Font)
   - Supports TTC (TrueType Collection)
   - Supports OTF (OpenType Font)
   - Supports DFont (Mac)

2. **Font Parsing**
   - Parse table directory structure
   - Read font header information
   - Parse glyph outline data
   - Extract glyph metrics

3. **User Interface**
   - Tree structure display of font tables
   - Glyph information display
   - Hex dump viewing
   - File open and export

4. **Glyph Editing**
   - Point selection and drag editing
   - Multi-point selection (Ctrl+Click)
   - Select all (Ctrl+A)
   - Real-time coordinate update
   - Grid and axis display
   - Zoom and pan controls

5. **Preview Mode**
   - Fill display mode
   - Outline display mode
   - Toggle shortcut support

6. **Export Functions**
   - SVG format export

### Features to be Implemented

- [ ] Undo/Redo functionality
- [ ] More export formats (PNG, PDF, etc.)
- [ ] Glyph modification and saving
- [ ] Glyph search functionality
- [ ] Batch processing

## Usage Guide

### Open Font File

1. Run the program
2. Click **File → Open** in the menu bar (or press `Ctrl+O`)
3. Select a font file (.ttf, .ttc, .otf, .dfont)
4. The font will be displayed in the tree view on the left

### View Glyph Information

1. Click the font name in the left tree view
2. View glyph statistics in the tabs on the right
3. Click the "Dump" tab to view detailed data

### Export as SVG

1. Select the font to export
2. Click **File → Export** in the menu bar
3. Choose save location and file name
4. Click "Save"

## Troubleshooting

### Problem: Qt Not Found

**Solutions**:
- Ensure Qt is properly installed and added to PATH
- Verify the Qt version in Qt Creator's kit configuration
- Check that the correct Qt path is specified in the project settings

### Problem: Build Failed

**Possible Causes**:
- Missing compiler (MSVC, MinGW, or GCC)
- Incorrect Qt version
- Missing Qt modules

**Solutions**:
- Install the required compiler
- Use Qt 6.x version
- Ensure Qt Widgets and Qt GUI modules are installed

### Problem: Cannot Open Font File

**Possible Causes**:
1. File path contains special characters
2. File is corrupted
3. File format not supported

**Solutions**:
1. Try copying the file to a simple path
2. Test with other font files
3. Check console error messages

### Problem: Program Unresponsive After Launch

**Possible Causes**:
1. Insufficient system resources
2. Font file is too large

**Solutions**:
1. Close other programs
2. Test with smaller font files

## Development Guide

### Adding New Table Types

1. Create a new header file in `include/` directory
2. Create a new source file in `src/` directory
3. Inherit from the `Table` base class
4. Register the new table type in `TableFactory.cpp`
5. Add getter method in `OTFont.cpp`

Example:

```cpp
// New table class example
#include "Table.h"

class NewTable : public Table {
public:
    NewTable(DirectoryEntry* entry, QDataStream& data);
    quint32 getType() const override;
};
```

### Adding New Export Formats

1. Create a new exporter class
2. Implement export logic
3. Add export menu option in `EditorMenu.cpp`

## License

This project follows the license of the original Typecast project.

## Contact and Feedback

If you encounter any issues or have suggestions, please provide feedback through:
- Submit issues on the project Issue page
- Send email to the project maintainer

## References

- [OpenType Specification](https://docs.microsoft.com/en-us/typography/opentype/spec/)
- [Qt 6 Documentation](https://doc.qt.io/qt-6/)
- [TrueType Reference Manual](https://developer.apple.com/fonts/TrueType-Reference-Manual/)

---

**Version**: 1.0.0
**Last Updated**: 2026-05-24
