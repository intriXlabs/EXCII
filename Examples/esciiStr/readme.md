# exciiString

A C++ terminal string styling library that provides easy-to-use methods for coloring and formatting console output using ANSI escape codes.

## Overview

`exciiString` is a wrapper class built on top of the `EXCII` library that simplifies terminal text formatting. It provides intuitive methods for applying colors, gradients, and text styles (bold, italic, underline) to strings in terminal applications.

## Features

- **Solid Color Strings**: Render strings with custom hex colors
- **Rainbow Effect**: Automatic rainbow coloring across strings
- **Gradient Colors**: Smooth color transitions between two hex colors
- **Multi-Color Segments**: Color different parts of a string with different colors
- **Text Styling**: Bold, italic, and underline support
- **Color Reset Control**: Configurable automatic color reset after rendering
- **Hex Color Support**: Uses standard hex color codes (#RRGGBB)

## Class Structure

```cpp
class exciiString {
    // Core functionality methods
    int renderColorString(std::string str, std::string hexColor = "#ffffff");
    int renderRainbowString(std::string str);
    int renderGradientString(std::string str, std::string startHexColor, std::string endHexColor);
    int renderMultiColorSegmentString(std::string str, std::vector<multiColorSegmentHelper> colorSegments, 
                                      std::string defaultHexColor = "#ffffff", bool blendMode = false);
    
    // Style methods
    int boldString(std::string str);
    int setBold(bool enable);
    int setItalic(bool enable);
    int setUnderline(bool enable);
    
    // Configuration
    void setResetColorArgument(bool reset);
};
```

## Helper Structures

### colorRGB
```cpp
struct colorRGB {
    uint8_t r, g, b;  // Red, Green, Blue values (0-255)
};
```

### multiColorSegmentHelper
```cpp
struct multiColorSegmentHelper {
    int length;        // Number of characters to color
    colorRGB color;    // Color for this segment
};
```

## Installation

1. Ensure you have the `EXCII` library in your project
2. Include the header file:
```cpp
#include "exciiString.h"  // or the actual header filename
```

## Usage Examples

### Basic Color String
```cpp
exciiString es;
es.renderColorString("Hello, World!", "#FF5733");  // Orange-red text
es.renderColorString("Default white text");         // White text (default)
```

### Rainbow Effect
```cpp
es.renderRainbowString("Rainbow Text Effect!");
// Output: Each character cycles through rainbow colors
```

### Gradient Effect
```cpp
// Blue to red gradient
es.renderGradientString("Temperature: Hot to Cold", "#0000FF", "#FF0000");

// Green to purple gradient
es.renderGradientString("Nature Gradient", "#00FF00", "#800080");
```

### Multi-Color Segments
```cpp
std::vector<exciiString::multiColorSegmentHelper> segments = {
    {5, {255, 0, 0}},    // First 5 chars red
    {3, {0, 255, 0}},    // Next 3 chars green
    {4, {0, 0, 255}}     // Next 4 chars blue
};
es.renderMultiColorSegmentString("Hello World!", segments);

// With blend mode
es.renderMultiColorSegmentString("Hello World!", segments, "#ffffff", true);
```

### Text Styling
```cpp
// Bold text
es.boldString("Important Notice!");

// Toggle styles
es.setBold(true);
std::cout << "This text is bold";
es.setBold(false);

es.setItalic(true);
std::cout << "This text is italic";
es.setItalic(false);

es.setUnderline(true);
std::cout << "This text is underlined";
es.setUnderline(false);
```

### Color Reset Control
```cpp
// Disable automatic color reset
es.setResetColorArgument(false);
es.renderColorString("Red text", "#FF0000");
std::cout << "This text is also red!";  // Color persists

// Enable automatic color reset (default behavior)
es.setResetColorArgument(true);
es.renderColorString("Blue text", "#0000FF");
std::cout << "This text is normal color";  // Color resets automatically
```

## Comparison with Other Libraries

### vs. ANSI Escape Codes (Raw)
**Manual ANSI:**
```cpp
std::cout << "\033[38;2;255;0;0mRed Text\033[0m";
```
**exciiString:**
```cpp
es.renderColorString("Red Text", "#FF0000");
```
**Advantage**: More readable, less error-prone, no need to remember escape codes.

### vs. fmt library
**fmt:**
```cpp
#include <fmt/color.h>
fmt::print(fg(fmt::color::red), "Red text");
```
**exciiString:**
```cpp
es.renderColorString("Red text", "#FF0000");
```
**Advantage**: Hex color support, gradient/rainbow effects, more flexible color control.

### vs. termcolor
**termcolor:**
```cpp
#include <termcolor/termcolor.hpp>
std::cout << termcolor::red << "Red text" << termcolor::reset;
```
**exciiString:**
```cpp
es.renderColorString("Red text", "#FF0000");
```
**Advantage**: Custom colors via hex codes, advanced effects like gradients and multi-color segments.

### vs. rang
**rang:**
```cpp
#include <rang.hpp>
std::cout << rang::fg::red << "Red text" << rang::style::reset;
```
**exciiString:**
```cpp
es.renderColorString("Red text", "#FF0000");
```
**Advantage**: True color support (16.7 million colors), not limited to predefined color names.

## Feature Comparison Table

| Feature | exciiString | fmt | termcolor | rang | Raw ANSI |
|---------|-------------|-----|-----------|------|----------|
| Hex Colors | ✅ | ❌ | ❌ | ❌ | ✅ (manual) |
| RGB Colors | ✅ | ✅ | ❌ | ❌ | ✅ (manual) |
| Gradients | ✅ | ❌ | ❌ | ❌ | ❌ |
| Rainbow | ✅ | ❌ | ❌ | ❌ | ❌ |
| Multi-segment | ✅ | ❌ | ❌ | ❌ | ❌ |
| Blending | ✅ | ❌ | ❌ | ❌ | ❌ |
| Bold/Italic/Underline | ✅ | ✅ | ✅ | ✅ | ✅ (manual) |
| Cross-platform | Terminal dependent | ✅ | ✅ | ✅ | Terminal dependent |
| Ease of Use | High | High | High | High | Low |

## API Reference

### Color Rendering Methods

#### `renderColorString(std::string str, std::string hexColor = "#ffffff")`
Renders a string with a solid color.
- `str`: The text to render
- `hexColor`: Hex color code (default: white)
- Returns: 0 on success

#### `renderRainbowString(std::string str)`
Renders a string with rainbow cycling colors.
- `str`: The text to render
- Returns: 0 on success

#### `renderGradientString(std::string str, std::string startHexColor, std::string endHexColor)`
Renders a string with a smooth gradient between two colors.
- `str`: The text to render
- `startHexColor`: Starting color for gradient
- `endHexColor`: Ending color for gradient
- Returns: 0 on success

#### `renderMultiColorSegmentString(std::string str, std::vector<multiColorSegmentHelper> colorSegments, std::string defaultHexColor = "#ffffff", bool blendMode = false)`
Renders a string with different colors for different segments.
- `str`: The text to render
- `colorSegments`: Vector of segment definitions
- `defaultHexColor`: Color for unsegmented text (default: white)
- `blendMode`: If true, blends colors between segments (default: false)
- Returns: 0 on success

### Style Control Methods

#### `boldString(std::string str)`
Renders a string in bold.
- `str`: The text to render
- Returns: 0 on success

#### `setBold(bool enable)`
Enables/disables bold mode for subsequent output.
- `enable`: true to enable, false to disable
- Returns: 0 on success

#### `setItalic(bool enable)`
Enables/disables italic mode for subsequent output.
- `enable`: true to enable, false to disable
- Returns: 0 on success

#### `setUnderline(bool enable)`
Enables/disables underline mode for subsequent output.
- `enable`: true to enable, false to disable
- Returns: 0 on success

## Limitations

1. **Terminal Support**: Requires a terminal that supports true color (24-bit) ANSI escape codes
2. **Platform Dependent**: Some older terminals may not support all features
3. **No Return String**: All methods output directly to stdout, no string return values
4. **Performance**: Creating multiple colored outputs may have slight overhead

## Best Practices

1. Use `setResetColorArgument(true)` (default) to prevent color bleeding
2. Use hex color codes for precise color control
3. Consider terminal compatibility when using advanced features
4. Reset styles when done to prevent affecting subsequent output

(( mistakes are possible - i often use ai for readme to keep errors minimal and quick work while few readme are my own handmade. thank you))