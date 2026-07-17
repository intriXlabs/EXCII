#include <iostream>
#include <string>

class EXCII{

// all the ansii codes and attributes relevant for the class
private:
    // base components
    static constexpr const char saperator = ';';
    static constexpr const char colorAttach = 'm';

    // basic escapeSequence codes
    static constexpr const char* openEscapeSequence = "\033[";

    // color related escapeSequences (these are also atributes but higher class)
        // 256 based colors
        static constexpr const char* fg256Prefix = "38;5;";
        static constexpr const char* bg256Prefix = "48;5;";
        // true rgb colors
        static constexpr const char* fgTRGBPrefix = "38;2;";
        static constexpr const char* bgTRGBPrefix = "48;2;";

    // these are standard16 colors which helps quiet a lot in work they get used with "m" after them.
        // 16 standard foreground colors
        static constexpr const char* standard16fgBlack = "30";
        static constexpr const char* standard16fgRed = "31";
        static constexpr const char* standard16fgGreen = "32";
        static constexpr const char* standard16fgYellow = "33";
        static constexpr const char* standard16fgBlue = "34";
        static constexpr const char* standard16fgMagenta = "35";
        static constexpr const char* standard16fgCyan = "36";
        static constexpr const char* standard16fgWhite = "37";
        static constexpr const char* standard16fgDefault = "39";
        static constexpr const char* standard16fgBrightBlack = "90";
        static constexpr const char* standard16fgBrightRed = "91";
        static constexpr const char* standard16fgBrightGreen = "92";
        static constexpr const char* standard16fgBrightYellow = "93";
        static constexpr const char* standard16fgBrightBlue = "94";
        static constexpr const char* standard16fgBrightMagenta = "95";
        static constexpr const char* standard16fgBrightCyan = "96";
        static constexpr const char* standard16fgBrightWhite = "97";

        // 16 standard background colors
        static constexpr const char* standard16bgBlack = "40";
        static constexpr const char* standard16bgRed = "41";
        static constexpr const char* standard16bgGreen = "42";
        static constexpr const char* standard16bgYellow = "43";
        static constexpr const char* standard16bgBlue = "44";
        static constexpr const char* standard16bgMagenta = "45";
        static constexpr const char* standard16bgCyan = "46";
        static constexpr const char* standard16bgWhite = "47";
        static constexpr const char* standard16bgDefault = "49";
        static constexpr const char* standard16bgBrightBlack = "100";
        static constexpr const char* standard16bgBrightRed = "101";
        static constexpr const char* standard16bgBrightGreen = "102";
        static constexpr const char* standard16bgBrightYellow = "103";
        static constexpr const char* standard16bgBrightBlue = "104";
        static constexpr const char* standard16bgBrightMagenta = "105";
        static constexpr const char* standard16bgBrightCyan = "106";
        static constexpr const char* standard16bgBrightWhite = "107";

    // atrubtes\decoration realted attributes
    static constexpr const char* attrReset = "0";
    static constexpr const char* attrBold = "1";
    static constexpr const char* attrDim = "2";
    static constexpr const char* attrItalic = "3";
    static constexpr const char* attrUnderline = "4";
    static constexpr const char* attrSlowBlink = "5";
    static constexpr const char* attrRapidBlink = "6";
    static constexpr const char* attrInverse = "7";
    static constexpr const char* attrHidden = "8";
    static constexpr const char* attrStrikethrough = "9";
    static constexpr const char* attrDoubleUnderline = "21";
    static constexpr const char* attrNoBoldDim = "22";
    static constexpr const char* attrNoItalic = "23";
    static constexpr const char* attrNoUnderline = "24";
    static constexpr const char* attrNoBlink = "25";
    static constexpr const char* attrNoInverse = "27";
    static constexpr const char* attrNoHidden = "28";
    static constexpr const char* attrNoStrikethrough = "29";

    // Cursor movement
    static constexpr const char* cursorUp = "A";
    static constexpr const char* cursorDown = "B";
    static constexpr const char* cursorForward = "C";
    static constexpr const char* cursorBack = "D";
    static constexpr const char* cursorNextLine = "E";
    static constexpr const char* cursorPrevLine = "F";
    static constexpr const char* cursorHorizontalAbs = "G";
    static constexpr const char* cursorPositionAttach = "H";  // Alternate: "f"
    static constexpr const char* cursorSave = "s";
    static constexpr const char* cursorRestore = "u";
    static constexpr const char* cursorHide = "?25l";
    static constexpr const char* cursorShow = "?25h";

    // Screen manipulation
    static constexpr const char* screenEraseToEnd = "0J";
    static constexpr const char* screenEraseToStart = "1J";
    static constexpr const char* screenEraseAll = "2J";
    static constexpr const char* screenEraseScrollback = "3J";
    static constexpr const char* lineEraseToEnd = "0K";
    static constexpr const char* lineEraseToStart = "1K";
    static constexpr const char* lineEraseAll = "2K";
    static constexpr const char* scrollUp = "S";
    static constexpr const char* scrollDown = "T";
    static constexpr const char* lineInsert = "L";
    static constexpr const char* lineDelete = "M";
    static constexpr const char* charInsert = "@";
    static constexpr const char* charDelete = "P";

    // Terminal modes
    static constexpr const char* modeAltScreenEnable = "?1049h";
    static constexpr const char* modeAltScreenDisable = "?1049l";
    static constexpr const char* modeLineWrapEnable = "?7h";
    static constexpr const char* modeLineWrapDisable = "?7l";
    static constexpr const char* modeBracketedPasteEnable = "?2004h";
    static constexpr const char* modeBracketedPasteDisable = "?2004l";

// relevant for internal structure to use RGB color
public:
    struct rgb
    {
        uint r,g,b;
    };

    enum standard16color{
        RED,
        BLACK,
        GREEN,
        YELLOW,
        BLUE,
        MAGENTA,
        CYAN,
        WHITE,
        BRIGHT_RED,
        BRIGHT_BLACK,
        BRIGHT_GREEN,
        BRIGHT_YELLOW,
        BRIGHT_BLUE,
        BRIGHT_MAGENTA,
        BRIGHT_CYAN,
        BRIGHT_WHITE
    };

// for internal abstraction functions to help in main abstractions    
private:
    // gen == generate
    std::string genStandard16Color(standard16color color){
        std::string colorStr;
        switch(color){
            case RED: colorStr = standard16fgRed; break;
            case BLACK: colorStr = standard16fgBlack; break;
            case GREEN: colorStr = standard16fgGreen; break;
            case YELLOW: colorStr = standard16fgYellow; break;
            case BLUE: colorStr = standard16fgBlue; break;
            case MAGENTA: colorStr = standard16fgMagenta; break;
            case CYAN: colorStr = standard16fgCyan; break;
            case WHITE: colorStr = standard16fgWhite; break;
            case BRIGHT_RED: colorStr = standard16fgBrightRed; break;
            case BRIGHT_BLACK: colorStr = standard16fgBrightBlack; break;
            case BRIGHT_GREEN: colorStr = standard16fgBrightGreen; break;
            case BRIGHT_YELLOW: colorStr = standard16fgBrightYellow; break;
            case BRIGHT_BLUE: colorStr = standard16fgBrightBlue; break;
            case BRIGHT_MAGENTA: colorStr = standard16fgBrightMagenta; break;
            case BRIGHT_CYAN: colorStr = standard16fgBrightCyan; break;
            case BRIGHT_WHITE: colorStr = standard16fgBrightWhite; break;
        }
        return colorStr;
    }

public:
    std::string makeStandard16Color(standard16color color){
        return
            openEscapeSequence + genStandard16Color(color) + colorAttach;
    }
    
    
};