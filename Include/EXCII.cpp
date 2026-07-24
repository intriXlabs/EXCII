#include <iostream>
#include <string>

class EXCII{
// i know all are strings and thank you for suggestion but i know why i doing it
// all the ansii codes and attributes relevant for the class
private:
    // base components
    const char separator = ';';
    const char colorAndStyleAttach = 'm';

    // basic escapeSequence codes
    const std::string openEscapeSequence = "\033[";

    // color related escapeSequences (these are also atributes but higher class)
        // 256 based colors
        const std::string fg256Prefix = "38;5;";
        const std::string bg256Prefix = "48;5;";
        // true rgb colors
        const std::string fgTrgbPrefix = "38;2;";
        const std::string bgTrgbPrefix = "48;2;";

    // these are standard16 colors which helps quiet a lot in work they get used with "m" after them.
        // 16 standard foreground colors
        const std::string standard16fgBlack = "30";
        const std::string standard16fgRed = "31";
        const std::string standard16fgGreen = "32";
        const std::string standard16fgYellow = "33";
        const std::string standard16fgBlue = "34";
        const std::string standard16fgMagenta = "35";
        const std::string standard16fgCyan = "36";
        const std::string standard16fgWhite = "37";
        const std::string standard16fgDefault = "39";
        const std::string standard16fgBrightBlack = "90";
        const std::string standard16fgBrightRed = "91";
        const std::string standard16fgBrightGreen = "92";
        const std::string standard16fgBrightYellow = "93";
        const std::string standard16fgBrightBlue = "94";
        const std::string standard16fgBrightMagenta = "95";
        const std::string standard16fgBrightCyan = "96";
        const std::string standard16fgBrightWhite = "97";

        // 16 standard background colors
        const std::string standard16bgBlack = "40";
        const std::string standard16bgRed = "41";
        const std::string standard16bgGreen = "42";
        const std::string standard16bgYellow = "43";
        const std::string standard16bgBlue = "44";
        const std::string standard16bgMagenta = "45";
        const std::string standard16bgCyan = "46";
        const std::string standard16bgWhite = "47";
        const std::string standard16bgDefault = "49";
        const std::string standard16bgBrightBlack = "100";
        const std::string standard16bgBrightRed = "101";
        const std::string standard16bgBrightGreen = "102";
        const std::string standard16bgBrightYellow = "103";
        const std::string standard16bgBrightBlue = "104";
        const std::string standard16bgBrightMagenta = "105";
        const std::string standard16bgBrightCyan = "106";
        const std::string standard16bgBrightWhite = "107";

    // atrubtes\decoration realted attributes
    const std::string attrReset = "0";
    const std::string attrBold = "1";
    const std::string attrDim = "2";
    const std::string attrItalic = "3";
    const std::string attrUnderline = "4";
    const std::string attrSlowBlink = "5";
    const std::string attrRapidBlink = "6";
    const std::string attrInverse = "7";
    const std::string attrHidden = "8";
    const std::string attrStrikethrough = "9";
    const std::string attrDoubleUnderline = "21";
    const std::string attrNoBoldDim = "22";
    const std::string attrNoItalic = "23";
    const std::string attrNoUnderline = "24";
    const std::string attrNoBlink = "25";
    const std::string attrNoInverse = "27";
    const std::string attrNoHidden = "28";
    const std::string attrNoStrikethrough = "29";

    // Cursor movement
    const std::string cursorUp = "A";
    const std::string cursorDown = "B";
    const std::string cursorForward = "C";
    const std::string cursorBack = "D";
    const std::string cursorNextLine = "E";
    const std::string cursorPrevLine = "F";
    const std::string cursorHorizontalAbs = "G";
    const std::string cursorPositionAttach = "H";  // Alternate: "f"
    const std::string cursorSave = "s";
    const std::string cursorRestore = "u";
    const std::string cursorHide = "?25l";
    const std::string cursorShow = "?25h";

    // Screen manipulation
    const std::string screenEraseToEnd = "0J";
    const std::string screenEraseToStart = "1J";
    const std::string screenEraseAll = "2J";
    const std::string screenEraseScrollback = "3J";
    const std::string lineEraseToEnd = "0K";
    const std::string lineEraseToStart = "1K";
    const std::string lineEraseAll = "2K";
    const std::string scrollUp = "S";
    const std::string scrollDown = "T";
    const std::string lineInsert = "L";
    const std::string lineDelete = "M";
    const std::string charInsert = "@";
    const std::string charDelete = "P";

    // Terminal modes
    const std::string modeAltScreenEnable = "?1049h";
    const std::string modeAltScreenDisable = "?1049l";
    const std::string modeLineWrapEnable = "?7h";
    const std::string modeLineWrapDisable = "?7l";
    const std::string modeBracketedPasteEnable = "?2004h";
    const std::string modeBracketedPasteDisable = "?2004l";

// relevant for internal structure to use RGB color
public:
    struct rgb
    {
        uint8_t r,g,b;
    };

    struct pos
    {
        int row, col;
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
    std::string genStandard16FgColor(standard16color color){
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

    std::string genStandard16BgColor(standard16color color){
        std::string colorStr;
        switch(color){
            case RED: colorStr = standard16bgRed; break;
            case BLACK: colorStr = standard16bgBlack; break;
            case GREEN: colorStr = standard16bgGreen; break;
            case YELLOW: colorStr = standard16bgYellow; break;
            case BLUE: colorStr = standard16bgBlue; break;
            case MAGENTA: colorStr = standard16bgMagenta; break;
            case CYAN: colorStr = standard16bgCyan; break;
            case WHITE: colorStr = standard16bgWhite; break;
            case BRIGHT_RED: colorStr = standard16bgBrightRed; break;
            case BRIGHT_BLACK: colorStr = standard16bgBrightBlack; break;
            case BRIGHT_GREEN: colorStr = standard16bgBrightGreen; break;
            case BRIGHT_YELLOW: colorStr = standard16bgBrightYellow; break;
            case BRIGHT_BLUE: colorStr = standard16bgBrightBlue; break;
            case BRIGHT_MAGENTA: colorStr = standard16bgBrightMagenta; break;
            case BRIGHT_CYAN: colorStr = standard16bgBrightCyan; break;
            case BRIGHT_WHITE: colorStr = standard16bgBrightWhite; break;
        }
        return colorStr;
    }

    std::string genTrgbColor(rgb &color){
        return
            std::to_string(color.r)+separator+std::to_string(color.g)+separator+std::to_string(color.b);
    }

    std::string gen256Color(uint8_t &color){
        return
            std::to_string(color);
    }

    std::string genRowColCursorPosition(pos positon){
        if(positon.row<0 || positon.col<0)
            return "";

        return
            std::to_string(positon.row)+separator+std::to_string(positon.col);
    }

public:
// trigger means to generate the escape sequence for the given color and return it as a string
    // color related methods
        std::string triggerColorFgStandard16(standard16color color){
            return
                openEscapeSequence + genStandard16FgColor(color) + colorAndStyleAttach;
        }
        std::string triggerColorBgStandard16(standard16color color){
            return
                openEscapeSequence + genStandard16BgColor(color) + colorAndStyleAttach;
        }

        std::string triggerColorFg256(uint8_t color){
            return
                openEscapeSequence + fg256Prefix + gen256Color(color) + colorAndStyleAttach;
        }
        std::string triggerColorBg256(uint8_t color){
            return
                openEscapeSequence + bg256Prefix + gen256Color(color) + colorAndStyleAttach;
        }

        std::string triggerColorFgTrgb(rgb color){
            return
                openEscapeSequence + fgTrgbPrefix + genTrgbColor(color) + colorAndStyleAttach;
        }
        std::string triggerColorBgTrgb(rgb color){
            return
                openEscapeSequence + bgTrgbPrefix + genTrgbColor(color) + colorAndStyleAttach;
        }
        std::string triggerColorReset(){
            return
                openEscapeSequence + attrReset + colorAndStyleAttach;
        }

    // position realted methods
        // row,col position
        std::string triggerCursorPosition(pos position){
            return
                openEscapeSequence + genRowColCursorPosition(position) + cursorPositionAttach;
        }

        // WASD level abstraction
        std::string triggerCursorMoveForward(int colCount){
            if(colCount<0)
                return "";

            return
                openEscapeSequence + std::to_string(colCount) + cursorForward;
        }
        std::string triggerCursorMoveBack(int colCount){
            if(colCount<0)
                return "";

            return
                openEscapeSequence + std::to_string(colCount) + cursorBack;
        }
        std::string triggerCursorMoveUp(int rowCount){
            if(rowCount<0)
                return "";

            return
                openEscapeSequence + std::to_string(rowCount) + cursorUp;
        }
        std::string triggerCursorMoveDown(int rowCount){
            if(rowCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(rowCount) + cursorDown;
        }

        // line based methods
        std::string triggerCursorMoveNextLine(int lineCount){
            if(lineCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(lineCount) + cursorNextLine;
        }
        std::string triggerCursorMovePrevLine(int lineCount){
            if(lineCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(lineCount) + cursorPrevLine;
        }

        // Advanced cursor abstraction
        std::string triggerCursorHide(){
            return
                openEscapeSequence + cursorHide;
        }
        std::string triggerCursorShow(){
            return
                openEscapeSequence + cursorShow;
        }

        // high level color abstraction
        std::string triggerCursorRestore(){
            return
                openEscapeSequence + cursorRestore;
        }
        std::string triggerCursorSave(){
            return
                openEscapeSequence + cursorSave;
        }

    // screen realted methods
        // erase abstractions
        std::string triggerScreenEraseCursorToEnd(){
            return
                openEscapeSequence + screenEraseToEnd;
        }
        std::string triggerScreenEraseCursorToStart(){
            return
                openEscapeSequence + screenEraseToStart;
        }
        std::string triggerScreenEraseWhole(){
            return
                openEscapeSequence + screenEraseAll;
        }
        std::string triggerScreenEraseScrollbackHistory(){
            return
                openEscapeSequence + screenEraseScrollback;
        }
        // scroll based abstractions
        std::string triggerScreenScrollUp(int lineCount){
            if(lineCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(lineCount) + scrollUp;
        }
        std::string triggerScreenScrollDown(int lineCount){
            if(lineCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(lineCount) + scrollDown;
        }

    // line realted methods
        // erase line based abstractions
        std::string triggerLineEraseCursorToEnd(){
            return
                openEscapeSequence + lineEraseToEnd;
        }
        std::string triggerLineEraseCursorToStart(){
            return
                openEscapeSequence + lineEraseToStart;
        }
        std::string triggerLineEraseWhole(){
            return
                openEscapeSequence + lineEraseAll;
        }

        //inser based abs..
        std::string triggerLineInsertBlank(int lineCount){
            if(lineCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(lineCount) + lineInsert;
        }
        std::string triggerLineDelete(int lineCount){
            if(lineCount<0)
                return "";
            return
                openEscapeSequence + std::to_string(lineCount) + lineDelete;
        }

    // char related methods
        std::string triggerCharacterInsertBlank(int count){
            if(count<0)
                return "";
            return
                openEscapeSequence + std::to_string(count) + charInsert;
        }
        std::string triggerCharacterDelete(int count){
            if(count<0)
                return "";
            return
                openEscapeSequence + std::to_string(count) + charDelete;
        }
    
    // terminal modes abs..
        std::string triggerTerminalModeAltScreenEnable(){
            return
                openEscapeSequence + modeAltScreenEnable;
        }
        std::string triggerTerminalModeAltScreenDisable(){
            return
                openEscapeSequence + modeAltScreenDisable;
        }
        std::string triggerTerminalModeLineWrapEnable(){
            return
                openEscapeSequence + modeLineWrapEnable;
        }
        std::string triggerTerminalModeLineWrapDisable(){
            return
                openEscapeSequence + modeLineWrapDisable;
        }
        std::string triggerTerminalModeBracketedPasteEnable(){
            return
                openEscapeSequence + modeBracketedPasteEnable;
        }
        std::string triggerTerminalModeBracketedPasteDisable(){
            return
                openEscapeSequence + modeBracketedPasteDisable;
        }

    // style based abs..

        std::string triggerStyleReset(){
            return
                openEscapeSequence + attrReset + colorAndStyleAttach;
        }
        std::string triggerStyleBold(){
            return
                openEscapeSequence + attrBold + colorAndStyleAttach;
        }
        std::string triggerStyleDim(){
            return
                openEscapeSequence + attrDim + colorAndStyleAttach;
        }
        std::string triggerStyleItalic(){
            return
                openEscapeSequence + attrItalic + colorAndStyleAttach;
        }
        std::string triggerStyleUnderline(){
            return
                openEscapeSequence + attrUnderline + colorAndStyleAttach;
        }
        std::string triggerStyleSlowBlink(){
            return
                openEscapeSequence + attrSlowBlink + colorAndStyleAttach;
        }
        std::string triggerStyleRapidBlink(){
            return
                openEscapeSequence + attrRapidBlink + colorAndStyleAttach;
        }
        std::string triggerStyleInverse(){
            return
                openEscapeSequence + attrInverse + colorAndStyleAttach;
        }
        std::string triggerStyleHidden(){
            return
                openEscapeSequence + attrHidden + colorAndStyleAttach;
        }
        std::string triggerStyleStrikethrough(){
            return
                openEscapeSequence + attrStrikethrough + colorAndStyleAttach;
        }
        std::string triggerStyleDoubleUnderline(){
            return
                openEscapeSequence + attrDoubleUnderline + colorAndStyleAttach;
        }std::string triggerStyleNoBoldDim(){
            return
                openEscapeSequence + attrNoBoldDim + colorAndStyleAttach;
        }
        std::string triggerStyleNoItalic(){
            return
                openEscapeSequence + attrNoItalic + colorAndStyleAttach;
        }
        std::string triggerStyleNoUnderLine(){
            return
                openEscapeSequence +attrNoUnderline + colorAndStyleAttach;
        }
        std::string triggerStyleNoBlink(){
            return
                openEscapeSequence + attrNoBlink + colorAndStyleAttach;
        }
        std::string triggerStyleNoInverse(){
            return
                openEscapeSequence + attrNoInverse + colorAndStyleAttach;
        }
        std::string triggerStyleNoHidden(){
            return
                openEscapeSequence + attrNoHidden + colorAndStyleAttach;
        }
        std::string triggerStyleNoStrikethrough(){
            return
                openEscapeSequence + attrNoStrikethrough + colorAndStyleAttach;
        }

};