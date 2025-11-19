#pragma once
#include "ofMain.h"
#include "ofxSVG.h"
#include <string>
#include <functional>

enum Type_Of_Button{CLICK, LATCH};

class Button
{
public:
	Button();
	Button(int _x, int _y, int _width, int _height);

	void check_Hover(int mx, int my);
	bool get_Hover() { return hover; };
	bool get_Latch() { return latched; }

	void render_Button();

	bool OnClick();

	void set_type(Type_Of_Button type) { button_Type = type; };
	void set_icon(std::string relative_path);

	void set_onClick_Function(std::function<void()> func) { onClick_function = func; };
	void set_unClick_Function(std::function<void()> func) { unClick_function = func; };

	void unLatch();
	void set_caption(std::string path, std::string caption);

	void change_activation(bool _activated) { activated = _activated; };
	void unHover() { hover = false; };

private:
	std::function<void()> onClick_function = []() {};
	std::function<void()> unClick_function = []() {};

	ofRectangle base_Rect;
	ofRectangle fill_Rect;

	ofxSVG Icon;

	double icon_scala_X;
	double icon_scala_Y;

	int curve_radius = 20;
	int border_width = 5;
	bool hover = false;
	bool just_clicked = false;
	bool latched = false;

	bool activated = true;

	Type_Of_Button button_Type = CLICK;

	ofTrueTypeFont font;
	std::string text;

	ofColor base_Color = ofColor(0, 0, 0);
	ofColor fill_Color = ofColor(140, 140, 130);	
	ofColor hover_Color = ofColor(170, 170, 170);
	ofColor font_Color = ofColor(0, 0, 0);
};

class ButtonGroup
{
public:
	ButtonGroup();

	void addButton(Button* button);
	void addButtons(const std::vector<Button*>& newButtons);

	void onClick();
	void render_Buttons();
	void check_Hover(int mx, int my);

	void un_Latch_Buttons()
	{
		for (int i = 0; i < buttons.size(); i++)
		{
			buttons[i]->unLatch();
		}
	}

private:
	std::vector<Button*> buttons;
};


//icon source https://www.iconfinder.com/search?q=triangle&price=free