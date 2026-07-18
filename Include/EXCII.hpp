#ifndef EXCII_HPP
#define EXCII_HPP

#include <string>
#include <cstdint>

class EXCII {
private:
    // base components
    static constexpr char separator = ';';
    static constexpr char colorAttach = 'm';

    // basic escapeSequence codes
    static constexpr const char* openEscapeSequence = "\033[";

    // color related escapeSequences
    static constexpr const char* fg256Prefix = "38;5;";
    static constexpr const char* bg256Prefix = "48;5;";
    static constexpr const char* fgTrgbPrefix = "38;2;";
    static constexpr const char* bgTrgbPrefix = "48;2;";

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

    // attributes/decoration related attributes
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
    static constexpr const char* cursorPositionAttach = "H";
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

public:
    struct rgb {
        uint8_t r, g, b;
    };

    struct pos
    {
        int row, col;
    };

    enum standard16color {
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

private:
    std::string genStandard16FgColor(standard16color color);
    std::string genStandard16BgColor(standard16color color);
    std::string genTrgbColor(rgb& color);
    std::string gen256Color(uint8_t& color);
    std::string genRowColCursorPosition(pos positon);

public:
    // color related methods

        // standard colors
        std::string triggerColorFgStandard16(standard16color color);
        std::string triggerColorBgStandard16(standard16color color);

        //256 bases color
        std::string triggerColorFg256(uint8_t color);
        std::string triggerColorBg256(uint8_t color);

        // Trgb bases color
        std::string triggerColorFgTrgb(rgb color);
        std::string triggerColorBgTrgb(rgb color);

        // color reset
        std::string triggerColorReset();

    // position realted methods 

        // cursor row,col position abstraction
        std::string triggerCursorPosition(pos position);

        // cursor WASD positon movement abstraction
        std::string triggerCursorMoveForward(int colCount);
        std::string triggerCursorMoveBack(int colCount);
        std::string triggerCursorMoveUp(int rowCount);
        std::string triggerCursorMoveDown(int rowCount);

        // cursor line Based abstraction
        std::string triggerCursorMoveNextLine(int lineCount);
        std::string triggerCursorMovePrevLine(int lineCount);

        // cursor advacned abstraction
        std::string triggerCursorHide();
        std::string triggerCursorShow();

        // higher side abstraction
        std::string triggerCursorRestore();
        std::string triggerCursorSave();

    // screen related abs..
        // erase abs...
        std::string triggerScreenEraseCursorToEnd();
        std::string triggerScreenEraseCursorToStart();
        std::string triggerScreenEraseWhole();
        std::string triggerScreenEraseScrollbackHistory();

        // scroll based abs..
        std::string triggerScreenScrollUp();
        std::string triggerScreenScrollDown();

    // Line based abs..
        // erase based abs..
        std::string triggerLineEraseCursorToEnd();
        std::string triggerLineEraseCursorToStart();
        std::string triggerLineEraseWhole();

        // insert based abs..
        std::string triggerLineInsertBlank();
        std::string triggerLineDelete();

    // char based abs..
        std::string triggerCharacterInsertBlank();
        std::string triggerCharacterDelete();
    
    // terminal modes abs..
        std::string triggerTerminalModeAltScreenEnable();
        std::string triggerTerminalModeAltScreenDisable();
        std::string triggerTerminalModeLineWrapEnable();
        std::string triggerTerminalModeLineWrapDisable();
        std::string triggerTerminalModeBracketedPasteEnable();
        std::string triggerTerminalModeBracketedPasteDisable();

    // stye related
        std::string triggerStyleReset();
        std::string triggerStyleBold();
        std::string triggerStyleDim();
        std::string triggerStyleItalic();
        std::string triggerStyleUnderline();
        std::string triggerStyleSlowBlink();
        std::string triggerStyleRapidBlink();
        std::string triggerStyleInverse();
        std::string triggerStyleHidden();
        std::string triggerStyleStrikethrough();
        std::string triggerStyleDoubleUnderline();
        std::string triggerStyleNoBoldDim();
        std::string triggerStyleNoItalic();
        std::string triggerStyleNoUnderLine();
        std::string triggerStyleNoBlink();
        std::string triggerStyleNoInverse();
        std::string triggerStyleNoHidden();
        std::string triggerStyleNoStrikethrough();
};

#endif // EXCII_HPP