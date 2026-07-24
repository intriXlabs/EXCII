#include "../Include/EXCII.cpp"
#include <iostream>
#include <string>
#include <vector>

class exciiString{
private:
    EXCII excii;
    struct colorRGB
    {
        uint8_t r,g,b;
    };
    struct multiColorSegmentHelper{
        int length;
        colorRGB color;
    };
private:
    colorRGB hexToRGB(std::string hexColor){
        if(hexColor.empty()) {
            return {0, 0, 0};
        }

        if(hexColor[0] == '#') {
            hexColor.erase(0, 1); // Remove the '#' character
        }

        if(hexColor.length() != 6) {
            return {0, 0, 0}; // Invalid hex color
        }

        try {
            colorRGB color;
            color.r = static_cast<uint8_t>(std::stoi(hexColor.substr(0, 2), nullptr, 16));
            color.g = static_cast<uint8_t>(std::stoi(hexColor.substr(2, 2), nullptr, 16));
            color.b = static_cast<uint8_t>(std::stoi(hexColor.substr(4, 2), nullptr, 16));

            return color;
        } catch (...) {
            return {0, 0, 0};
        }
    }

public:
    int renderColorString(std::string str, std::string hexColor = "#ffffff"){
        colorRGB color = hexToRGB(hexColor);
        EXCII::rgb rgbColor = {color.r, color.g, color.b};

        std::cout << excii.triggerColorFgTrgb(rgbColor) << str << excii.triggerColorReset() << std::flush;
        return 0;
    }

    int renderRainbowString(std::string str){
        const std::vector<std::string> rainbowColors = {
            "#FF0000", // Red
            "#FF7F00", // Orange
            "#FFFF00", // Yellow
            "#00FF00", // Green
            "#0000FF", // Blue
            "#4B0082", // Indigo
            "#8B00FF"  // Violet
        };

        std::string output;
        for(size_t i = 0; i < str.length(); ++i){
            std::string hexColor = rainbowColors[i % rainbowColors.size()];
            colorRGB color = hexToRGB(hexColor);
            EXCII::rgb rgbColor = {color.r, color.g, color.b};
            output += excii.triggerColorFgTrgb(rgbColor);
            output += str[i];
        }
        output += excii.triggerColorReset();
        std::cout << output << std::flush;
        return 0;
    }

    int renderGradientString(std::string str, std::string startHexColor, std::string endHexColor){
        colorRGB startColor = hexToRGB(startHexColor);
        colorRGB endColor = hexToRGB(endHexColor);

        std::string output;
        for(size_t i = 0; i < str.length(); ++i){
            float ratio = static_cast<float>(i) / (str.length() - 1);
            uint8_t r = static_cast<uint8_t>(startColor.r + ratio * (endColor.r - startColor.r));
            uint8_t g = static_cast<uint8_t>(startColor.g + ratio * (endColor.g - startColor.g));
            uint8_t b = static_cast<uint8_t>(startColor.b + ratio * (endColor.b - startColor.b));

            EXCII::rgb rgbColor = {r, g, b};
            output += excii.triggerColorFgTrgb(rgbColor);
            output += str[i];
        }
        output += excii.triggerColorReset();
        std::cout << output << std::flush;
        return 0;
    }

    int renderMultiColorSegmentString(std::string str, std::vector<multiColorSegmentHelper> colorSegments, std::string defaultHexColor = "#ffffff", bool blendMode=false){
        // blend means the colors will be blended together for the segments, while "solid" means each segment will have its own color without blending.
        colorRGB defaultColor = hexToRGB(defaultHexColor);
        std::string output;
        size_t currentIndex = 0;

        auto appendColoredChar = [&](char ch, const colorRGB& c) {
            EXCII::rgb rgbColor = {c.r, c.g, c.b};
            output += excii.triggerColorFgTrgb(rgbColor);
            output += ch;
        };

        if(str.empty()) {
            std::cout << excii.triggerColorReset() << std::flush;
            return 0;
        }

        for(size_t segmentIndex = 0; segmentIndex < colorSegments.size() && currentIndex < str.length(); ++segmentIndex){
            const auto& segment = colorSegments[segmentIndex];
            size_t segmentLength = segment.length > 0 ? static_cast<size_t>(segment.length) : 0;
            if(segmentLength == 0) {
                continue;
            }

            size_t endIndex = std::min(currentIndex + segmentLength, str.length());

            if(blendMode && endIndex > currentIndex) {
                colorRGB startColor = segment.color;
                colorRGB endColor = (segmentIndex + 1 < colorSegments.size()) ? colorSegments[segmentIndex + 1].color : defaultColor;
                size_t span = endIndex - currentIndex;

                for(size_t i = 0; i < span; ++i) {
                    float ratio = (span <= 1) ? 0.0f : static_cast<float>(i) / static_cast<float>(span - 1);
                    colorRGB blendedColor;
                    blendedColor.r = static_cast<uint8_t>(startColor.r + ratio * (endColor.r - startColor.r));
                    blendedColor.g = static_cast<uint8_t>(startColor.g + ratio * (endColor.g - startColor.g));
                    blendedColor.b = static_cast<uint8_t>(startColor.b + ratio * (endColor.b - startColor.b));
                    appendColoredChar(str[currentIndex + i], blendedColor);
                }
            } else {
                for(size_t i = currentIndex; i < endIndex; ++i) {
                    appendColoredChar(str[i], segment.color);
                }
            }

            currentIndex = endIndex;
        }

        for(; currentIndex < str.length(); ++currentIndex) {
            appendColoredChar(str[currentIndex], defaultColor);
        }

        output += excii.triggerColorReset();
        std::cout << output << std::flush;
        return 0;
    }

    

};

int main(){
    exciiString exciiStr;
    exciiStr.renderColorString("Hello, World!\n", "#ff5733"); // Example usage with a hex color
    exciiStr.renderColorString("This is a test string.\n", "#00ff00");
    exciiStr.renderColorString("Another string with a different color.\n", "#0000ff");
    exciiStr.renderRainbowString("Rainbow Text Example\n");
    exciiStr.renderGradientString("Gradient Text Example\n", "#ff0000", "#0000ff");
    exciiStr.renderGradientString("Another Gradient Example\n", "#00ff00", "#ff00ff");
    exciiStr.renderGradientString("Yet Another Gradient Example\n", "#ffff00", "#00ffff");
    exciiStr.renderMultiColorSegmentString("Multi-Color Segment Example\n", {
        {5, {255, 0, 0}},   // Red for "Multi"
        {6, {0, 255, 0}},   // Green for "-Color"
        {7, {0, 0, 255}}    // Blue for " Segment"
    });
    exciiStr.renderMultiColorSegmentString("Another Multi-Color Example\n", {
        {7, {255, 165, 0}}, // Orange for "Another"
        {6, {75, 0, 130}},  // Indigo for " Multi"
        {8, {238, 130, 238}}},
        "#00ffe1", true
    );
    return 0;
}