#include "EXCII.cpp"

class abstractionOverEXCII{
private:
    EXCII excii;
    struct rgb{
        uint r,g,b;
    };
    rgb hexToRgb(std::string hex){
        rgb color;
        if(hex[0] == '#'){
            hex = hex.substr(1);
        }
        if(hex.length() != 6){
            throw std::invalid_argument("Invalid hex color format");
        }
        color.r = std::stoi(hex.substr(0, 2), nullptr, 16);
        color.g = std::stoi(hex.substr(2, 2), nullptr, 16);
        color.b = std::stoi(hex.substr(4, 2), nullptr, 16);
        return color;
    }
    int isHexValid(std::string hex){
        if(hex[0] == '#'){
            hex = hex.substr(1);
        }
        if(hex.length() != 6){
            return 0;
        }
        for(char c : hex){
            if(!isxdigit(c)){
                return 0;
            }
        }
        return 1;
    }

public:
};