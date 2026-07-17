#include <iostream>
#include <string>

class EXCII{
private:

    // base components
    static constexpr const char saperator = ';';

    // basic escapeSequence codes
    static constexpr const char* openEscapeSequence = "\033[";

    // color related escapeSequences
        // 256 based colors
        static constexpr const char* fg256Prefix = "38;5;";
        static constexpr const char* bg256Prefix = "48;5;";
        // true rgb colors
        static constexpr const char* fgTRGBPrefix = "38;2;";
        static constexpr const char* bgTRGBPrefix = "48;2;";

    // 
    
};