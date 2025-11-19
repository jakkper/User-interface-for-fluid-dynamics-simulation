#include "TextField.h"
#include <sstream> 
#include <iomanip> 

TextField::TextField(int _x, int _y, int _size, int _round)
	: x(_x), y(_y), size(_size), round(_round)
{

}

void TextField::set_caption(std::string _path, std::string _caption)
{
	font.load(_path, size);
	caption = _caption;
}

void TextField::render()
{
    ofSetColor(font_Color);

    std::ostringstream oss;
    oss << caption << std::fixed << std::setprecision(round) << value;

    std::string text = oss.str();
    font.drawString(text, x, y);
}