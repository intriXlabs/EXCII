#include <iostream>
#include "../Include/EXCII.hpp"

int main()
{
    EXCII excii;

    EXCII::rgb red   = {255, 0, 0};
    EXCII::rgb green = {0, 255, 0};
    EXCII::rgb blue  = {0, 0, 255};

    // Normal text
    std::cout << "Normal Text\n";

    // True RGB Foreground
    std::cout << excii.triggerTrgbFgColor(red)
              << "This text is RED"
              << "\033[0m\n";

    std::cout << excii.triggerTrgbFgColor(green)
              << "This text is GREEN"
              << "\033[0m\n";

    std::cout << excii.triggerTrgbFgColor(blue)
              << "This text is BLUE"
              << "\033[0m\n";

    // 256-color foreground
    std::cout << excii.trigger256FgColor(196)
              << "256 Color Red"
              << "\033[0m\n";

    std::cout << excii.trigger256FgColor(46)
              << "256 Color Green"
              << "\033[0m\n";

    std::cout << excii.trigger256FgColor(21)
              << "256 Color Blue"
              << "\033[0m\n";

    // Standard 16 colors
    std::cout << excii.triggerStandard16FgColor(EXCII::RED)
              << "Standard Red"
              << "\033[0m\n";

    std::cout << excii.triggerStandard16FgColor(EXCII::GREEN)
              << "Standard Green"
              << "\033[0m\n";

    std::cout << excii.triggerStandard16FgColor(EXCII::BLUE)
              << "Standard Blue"
              << "\033[0m\n";

    return 0;
}