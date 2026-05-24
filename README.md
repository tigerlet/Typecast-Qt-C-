# Typecast - OpenType Font Editor

## Project Overview

**Typecast** is a professional OpenType font viewing and editing tool that supports TTF, TTC, OTF, and DFont font formats. This project is developed in C++ with the Qt framework.

## Project Architecture

### 1. Overall Architecture Design

```
Typecast
├── Core Module (src/)
│   ├── OTFontCollection - Font collection management
│   ├── OTFont - Single font management
│   ├── Glyph - Glyph data model
│   ├── Point - Coordinate point model
│   └── TableDirectory - Table directory parsing
│
├── Table Parsing Module (src/ + include/)
│   ├── Table - Base table class
│   ├── DirectoryEntry - Directory entry
│   ├── GlyfTable - Glyph table
│   ├── LocaTable - Glyph location table
│   ├── HeadTable - Font header table
│   ├── HheaTable - Horizontal header table
│   ├── HmtxTable - Horizontal metrics table
│   ├── MaxpTable - Maximum profile table
│   ├── CmapTable - Character mapping table
│   ├── NameTable - Naming table
│   ├── Os2Table - OS/2 table
│   ├── PostTable - PostScript table
│   └── TableFactory - Table factory
│
├── UI Module (src/)
│   ├── MainWindow - Main window
│   ├── GlyphEdit - Glyph editor panel
│   ├── GlyphPanel - Glyph panel
│   ├── GlyphPanelToolBar - Edit toolbar
│   ├── GlyphPanelStatusBar - Status bar
│   └── EditorMenu - Menu system
│
└── Export Module (src/)
    └── SVGExporter - SVG export implementation
```

### 2. Design Patterns

#### 2.1 Factory Pattern
- **TableFactory**: Creates table instances based on table type

#### 2.2 Composite Pattern
- **TableDirectory**: Builds tree structure to display font table hierarchy

#### 2.3 Strategy Pattern
- **GlyphDescription**: Different glyph description strategies (simple/composite)

#### 2.4 MVC Pattern
- **Model**: OTFont, Glyph, Table and other data models
- **View**: GlyphEdit, QTreeView, QTableWidget and other views
- **Controller**: MainWindow, GlyphPanelToolBar and other controllers

## Core Algorithms

### 1. OpenType Font Parsing Algorithm

#### 1.1 Font Format Identification

```cpp
bool identifyFontFormat(const QString& filePath);
/**
 * Identify font file format
 * 1. Check file extension
 * 2. Read file header to determine type
 * 3. Supported formats: TTF, TTC, OTF, DFont
 */
```

#### 1.2 Table Directory Parsing Algorithm

```
Algorithm: TableDirectory::read()
1. Read version number (sfnt version)
2. Read table count (numTables)
3. Read search parameters (searchRange, entrySelector, rangeShift)
4. Loop to read numTables DirectoryEntry objects
   - Each Entry contains: tag, checksum, offset, length
5. Create corresponding table instance based on tag
```

**Key Data Structure**:
```cpp
class DirectoryEntry {
    quint32 tag;       // 4-byte tag (e.g., 'glyf' = 0x676C7966)
    quint32 checksum;  // Checksum
    quint32 offset;    // Table data offset
    quint32 length;    // Table data length
};
```

#### 1.3 Glyph Table Parsing Algorithm

```
Algorithm: GlyfTable::init(numGlyphs, loca)
1. Use LocaTable to locate each glyph
2. Read numberOfContours to determine type:
   - >= 0: Simple Glyph
   - < 0: Composite Glyph
3. Simple glyph parsing:
   - Read contour count and bounding box
   - Read end point indices array (endPtsOfContours)
   - Read flags array
   - Read coordinate arrays (xCoordinates, yCoordinates)
4. Composite glyph parsing:
   - Read component flags
   - Recursively parse component glyphs
```

### 2. Bezier Curve Rendering Algorithm

#### 2.1 Outline Construction

```cpp
void buildPath(Glyph* glyph, QPainterPath& path);
/**
 * Convert glyph points to Qt QPainterPath
 * Using Quadratic Bezier curves
 * 
 * Algorithm:
 * For each point in the outline:
 * 1. Determine current and next point types
 * 2. Determine curve type based on point types:
 *    - OnCurve + OnCurve: Straight line
 *    - OnCurve + OffCurve + OnCurve: Quadratic Bezier
 *    - OffCurve + OffCurve: Insert implicit OnCurve point
 * 3. Transform coordinates (Y-axis flip)
 */
```

#### 2.2 Bezier Curve Interpolation

```cpp
QPointF quadraticBezier(const QPointF& p0, const QPointF& p1, 
                        const QPointF& p2, qreal t);
/**
 * Quadratic Bezier curve formula:
 * B(t) = (1-t)²P0 + 2(1-t)tP1 + t²P2
 * 
 * Where:
 * - P0: Start point (OnCurve)
 * - P1: Control point (OffCurve)
 * - P2: End point (OnCurve)
 * - t: Parameter [0, 1]
 */
```

### 3. Fixed-Point Arithmetic

OpenType uses 16.16 fixed-point format for decimals:

```cpp
class Fixed {
    /**
     * 16.16 fixed-point format
     * High 16 bits: Integer part
     * Low 16 bits: Fractional part
     * 
     * Examples:
     * 0x00010000 = 1.0
     * 0x00008000 = 0.5
     * 0x0000C000 = 0.75
     */
    
    static qreal floatValue(quint32 fixedInt) {
        return fixedInt / 65536.0;
    }
    
    static quint32 intValue(qreal floatVal) {
        return static_cast<quint32>(floatVal * 65536);
    }
};
```

### 4. Coordinate Scaling Algorithm

```cpp
void scaleGlyph(Glyph* glyph, qreal factor);
/**
 * Glyph scaling algorithm (for preview)
 * 
 * Note: Use shift operations to maintain precision
 * Formula: new_value = (old_value << 10) * factor >> 26
 * 
 * This avoids floating-point operations,
 * maintaining 26-bit intermediate precision
 */
```

## Data Structures

### 1. Core Data Structures

#### Point
```cpp
class Point {
    int x;               // X coordinate
    int y;               // Y coordinate
    bool onCurve;        // Whether on curve (true=OnCurve, false=OffCurve)
    bool endOfContour;   // Whether end of contour
};
```

#### Glyph
```cpp
class Glyph {
    QList<Point*> points;    // All points of the glyph
    int advanceWidth;        // Advance width
    int leftSideBearing;     // Left side bearing
    
    int getPointCount() const;
    void scale(qreal factor);
};
```

#### Table (Base Class)
```cpp
class Table {
    DirectoryEntry* directoryEntry;
    quint32 type;  // Table type tag
    
    quint32 getType() const;
    DirectoryEntry* getDirectoryEntry() const;
};
```

### 2. OpenType Table Types

| Table Name | Tag | Purpose |
|------------|-----|---------|
| cmap | 0x636D6170 | Character to glyph index mapping |
| glyf | 0x676C7966 | Glyph outline data |
| head | 0x68656164 | Font header information |
| hhea | 0x68686561 | Horizontal header (metrics) |
| hmtx | 0x686D7478 | Horizontal metrics |
| loca | 0x6C6F6361 | Glyph location index |
| maxp | 0x6D617870 | Maximum profile |
| name | 0x6E616D65 | Naming table |
| OS/2 | 0x4F532F32 | OS/2 and Windows specific metrics |
| post | 0x706F7374 | PostScript information |
| cvt | 0x63767420 | Control value table |
| fpgm | 0x6670676D | Font program |
| gasp | 0x67617370 | Grid-fitting/Scan conversion |
| kern | 0x6B65726E | Kerning |
| prep | 0x70726570 | Control value program |
| GPOS | 0x47504F53 | Glyph positioning |
| GSUB | 0x47535542 | Glyph substitution |

## Functional Modules

### 1. Font File Loading

#### 1.1 Single Font File (TTF/OTF)
```cpp
OTFont* loadSingleFont(const QString& filePath);
// 1. Open file stream
// 2. Read Table Directory
// 3. Parse all tables
// 4. Create OTFont object
```

#### 1.2 Font Collection (TTC)
```cpp
OTFontCollection* loadFontCollection(const QString& filePath);
// 1. Read TTC Header
// 2. Get directory count
// 3. Create OTFont instance for each directory
```

### 2. Glyph Editing

#### 2.1 Point Editing
- **PointTool**: Control point dragging
- **SelectCommand**: Point selection
- **Supported Features**:
  - Single point selection
  - Multi-point selection (Ctrl+Click)
  - Point dragging
  - Control point editing

#### 2.2 View Controls
- **Zoom**: Mouse wheel zoom
- **Pan**: Canvas dragging
- **Grid**: Show/hide guidelines

### 3. Export Functions

#### 3.1 SVG Export
```cpp
class SVGExporter {
public:
    void exportFont(OTFont* font, QIODevice* outputStream);
    // 1. Create SVG document header
    // 2. Define viewport
    // 3. Generate <path> elements for each glyph
    // 4. Use path building logic
    // 5. Transform coordinates to SVG coordinate system
};
```

#### 3.2 Export Options
- Export all glyphs or selected glyphs
- Set export scale factor
- Custom viewport size

### 4. User Interface

#### 4.1 Main Window Layout
```
┌──────────────────────────────────────┐
│ Menu Bar                            │
├────────────┬─────────────────────────┤
│            │  TabbedPane             │
│ QTreeView  │  ┌─────────────────┐   │
│ (Font table│  │ GlyphEdit Panel  │   │
│  tree)     │  │ (Glyph editing) │   │
│            │  ├─────────────────┤   │
│            │  │ Dump Panel       │   │
│            │  │ (Hex dump)       │   │
│            │  └─────────────────┘   │
├────────────┴─────────────────────────┤
│ Status Bar                          │
└──────────────────────────────────────┘
```

#### 4.2 Menu Structure
- **File**: Open, Save, Export, Close
- **Edit**: Undo, Redo, Copy, Paste
- **View**: Preview, Show control points, Zoom
- **Help**: About

#### 4.3 Preferences
- Window position and size
- Split panel position
- Recent files list
- User custom properties

## Technology Stack

- **Language**: C++17
- **UI Framework**: Qt 6.x
- **Graphics**: Qt Graphics View Framework
- **Build System**: qmake
- **IDE**: Qt Creator

## File Format Details

### 1. TrueType Outline Format

TrueType uses quadratic Bezier curves to describe glyph outlines:

```
Outline point sequence:
[On1] [Off1] [Off2] [On2] [On3] [Off3] [Off4] [On4]

Curve segments:
1. On1 → (Off1, Off2) → On2  (Quadratic Bezier)
2. On2 → On3          (Straight line)
3. On3 → (Off3, Off4) → On4  (Quadratic Bezier)
```

**Point Flags**:
- Bit 0: On Curve (1=OnCurve, 0=OffCurve)
- Bit 1: X Short Vector
- Bit 2: Y Short Vector
- Bit 3: Repeat
- Bit 4: X Same/Short
- Bit 5: Y Same/Short

### 2. Composite Glyphs

Composite glyphs consist of multiple simple glyphs:

```
Component flags:
bit 0: ARG_1_AND_2_ARE_WORDS
bit 1: ARGS_ARE_XY_VALUES
bit 5: WE_HAVE_A_SCALE
bit 8: WE_HAVE_AN_X_AND_Y_SCALE
bit 9: WE_HAVE_A_TWO_BY_TWO
```

### 3. Character Mapping (cmap)

Supports multiple mapping formats:

- **Format 0**: 256-byte mapping table
- **Format 2**: Segment mapping (multi-byte encoding)
- **Format 4**: Segment mapping (Unicode)
- **Format 6**: Trimmed mapping table

## Performance Optimization

### 1. Caching Strategy
- Glyph path caching (avoid rebuilding)
- Image caching
- Table data caching

### 2. Lazy Loading
- On-demand table data parsing
- Virtualized tree view

### 3. Graphics Optimization
- Double buffering
- Dirty rectangle redraw
- Batch rendering

## Extensibility Design

### 1. Table Factory Pattern
```cpp
class TableFactory {
    static QMap<quint32, Table*(*)()> tableTypes;
    
public:
    static Table* create(DirectoryEntry* entry, QDataStream& dataInput);
};
```

### 2. Exporter Pattern
```cpp
class Exporter {
public:
    virtual void exportFont(OTFont* font, QIODevice* outputStream) = 0;
};

class SVGExporter : public Exporter {
public:
    void exportFont(OTFont* font, QIODevice* outputStream) override;
    // SVG specific implementation
};
```

### 3. Tool Pattern
```cpp
class Tool {
public:
    virtual void pressed(const QPoint& point) {}
    virtual void dragged(const QPoint& point) {}
    virtual void released(const QPoint& point) {}
};

class PointTool : public Tool {
    // Point editing implementation
};

class SelectTool : public Tool {
    // Selection tool implementation
};
```

## Testing Strategy

### 1. Unit Testing
- Table parsing correctness
- Mathematical operation precision
- Path building algorithm

### 2. Integration Testing
- Font file loading
- UI interaction flow
- Export functionality

### 3. Compatibility Testing
- Multiple font formats
- Different operating systems
- Qt version compatibility

## Usage Examples

```bash
# Build with qmake
mkdir build && cd build
qmake ..
make

# Run
./typecast

# Or run from Qt Creator
# Open typecast.pro in Qt Creator
# Click "Run" button
```

## Project Structure

```
typecast.c++/
├── src/                  # C++ source code
│   ├── main.cpp          # Entry point
│   ├── OTFont.cpp        # Font class
│   ├── OTFontCollection.cpp  # Font collection class
│   ├── Glyph.cpp         # Glyph class
│   ├── Point.cpp         # Point class
│   ├── TableDirectory.cpp # Table directory
│   ├── TableFactory.cpp  # Table factory
│   ├── MainWindow.cpp    # Main window
│   ├── GlyphEdit.cpp     # Glyph editor
│   ├── GlyphPanel.cpp    # Glyph panel
│   ├── GlyphPanelToolBar.cpp # Toolbar
│   ├── GlyphPanelStatusBar.cpp # Status bar
│   ├── EditorMenu.cpp    # Menu system
│   ├── EditorPrefs.cpp   # Preferences
│   ├── SVGExporter.cpp   # SVG exporter
│   └── table/            # Table implementation
│       ├── HeadTable.cpp
│       ├── MaxpTable.cpp
│       ├── HheaTable.cpp
│       ├── HmtxTable.cpp
│       ├── GlyfTable.cpp
│       ├── LocaTable.cpp
│       ├── CmapTable.cpp
│       ├── NameTable.cpp
│       ├── Os2Table.cpp
│       └── PostTable.cpp
├── include/              # Header files
│   └── *.h               # All header files
├── build/                # Build directory
├── typecast.pro          # Qt project file
└── README.md             # Documentation
```

## License

This project follows the license of the original Typecast project.

## References

- [OpenType Specification 1.9](https://docs.microsoft.com/en-us/typography/opentype/spec/)
- [TrueType Reference Manual](https://developer.apple.com/fonts/TrueType-Reference-Manual/)
- [Qt Graphics View Framework](https://doc.qt.io/qt-6/graphicsview.html)
- [Qt 6 Documentation](https://doc.qt.io/qt-6/)
