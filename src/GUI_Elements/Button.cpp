#include "Button.h"
#include <iostream>

Button::Button()
{

}

Button::Button(int _x, int _y, int _width, int _height)
{
    base_Rect.x = _x;
    base_Rect.y = _y;
    base_Rect.width = _width;
    base_Rect.height = _height;

    fill_Rect.x = _x+border_width;
    fill_Rect.y = _y+ border_width;
    fill_Rect.width = _width-(2* border_width);
    fill_Rect.height = _height - (2 * border_width);
}

void Button::check_Hover(int mx, int my)
{
    if (!activated)
        return;

    if (base_Rect.inside(mx, my))
    {
        hover = true;
    }
    else
    {
        hover = false;
    }
}

void Button::set_caption(std::string path, std::string caption)
{
    font.load(path, (fill_Rect.height-20));
    text = caption;


    int maxFontSize = fill_Rect.height - 10;
    int minFontSize = 6; 

    for (int fontSize = maxFontSize; fontSize >= minFontSize; --fontSize)
    {
        font.load(path, fontSize);
        float textWidth = font.stringWidth(text);
        float textHeight = font.stringHeight(text);

        if (textWidth <= fill_Rect.width - 10 && textHeight <= fill_Rect.height - 10)
        {
            break;
        }
    }
}

bool Button::OnClick()
{

    if (!hover)
        return false;

    just_clicked = true;

    if (button_Type == CLICK)
        onClick_function();

    if ((button_Type == LATCH) && !(latched))
    {
        latched = true;
        onClick_function();
        return true;
    }
    else if (button_Type == LATCH && (latched))
    {
        latched = false;
        unClick_function();
    }

    return false;
}

void Button::render_Button()
{
    if (!activated)
        return;

    if (just_clicked)
    {
        fill_Rect.x = fill_Rect.x+1;
        fill_Rect.y = fill_Rect.y + 1;
        fill_Rect.width = fill_Rect.width-2;
        fill_Rect.height = fill_Rect.height-2;
    }

    ofSetColor(base_Color);
    ofDrawRectRounded(base_Rect, curve_radius);
    if (hover || latched)
    {
        ofSetColor(hover_Color);
        ofDrawRectRounded(fill_Rect, curve_radius - border_width);
    }
    else
    {
        ofSetColor(fill_Color);
        ofDrawRectRounded(fill_Rect, curve_radius-border_width);
    }

    if (just_clicked)
    {
        fill_Rect.x = fill_Rect.x - 1;
        fill_Rect.y = fill_Rect.y - 1;
        fill_Rect.width = fill_Rect.width + 2;
        fill_Rect.height = fill_Rect.height + 2;
    }
    just_clicked = false;

    if (Icon.getNumPath() != 0)
    {
        ofPushMatrix();
        ofTranslate(fill_Rect.x, fill_Rect.y);
        ofScale(icon_scala_X, icon_scala_X);
        Icon.draw();
        ofPopMatrix();
    }
    else if (!text.empty())
    {
        ofSetColor(font_Color);

        float textWidth = font.stringWidth(text);
        float textHeight = font.stringHeight(text);

        float centerX = fill_Rect.x + fill_Rect.width / 2.0;
        float centerY = fill_Rect.y + fill_Rect.height / 2.0;

        font.drawString(text, centerX - textWidth / 2.0, centerY + textHeight / 2.0);
    }
}

void Button::set_icon(std::string relative_path)
{
    ofBuffer buffer = ofBufferFromFile(relative_path.c_str());
    if (buffer.size() == 0) {
        std::cout << "Failed to load an icon" << std::endl;
        return;
    }
    Icon.load(relative_path.c_str());

    icon_scala_X = fill_Rect.width / Icon.getWidth();
    icon_scala_Y = fill_Rect.height / Icon.getHeight();
}

void Button::unLatch()
{
    latched = false;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////

ButtonGroup::ButtonGroup()
{

}

void ButtonGroup::addButton(Button* button)
{
    buttons.push_back(button);
}

void ButtonGroup::addButtons(const std::vector<Button*>& newButtons)
{
    buttons.insert(buttons.end(), newButtons.begin(), newButtons.end());
}

void ButtonGroup::onClick()
{
    int latchedIndex = -1;

    for (int i = 0; i < buttons.size(); i++)
    {
        if (buttons[i]->OnClick())
        {
            latchedIndex = i;
            break;
        }
    }

    if (latchedIndex != -1)
    {
        for (int j = 0; j < buttons.size(); j++)
        {
            if (j != latchedIndex && buttons[j]->get_Latch())
                buttons[j]->unLatch();
        }
    }

}

void ButtonGroup::render_Buttons()
{
    for (Button* btn : buttons)
    {
        btn->render_Button();
    }
}

void ButtonGroup::check_Hover(int mx, int my)
{
    for (Button* btn : buttons)
    {
        btn->check_Hover(mx, my);
    }
}