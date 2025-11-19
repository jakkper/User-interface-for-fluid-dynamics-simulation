#pragma once
#include "ofMain.h"

class TextField
{
public:
	TextField() {};
	TextField(int _x, int _y, int _size, int _round);

	int x, y = 0;
	int size = 0;
	void set_caption(std::string _path, std::string _caption);
	void change_value(float _val) { value = _val; };

	void render();

	std::string caption="";
	float value=0;
	int round = 5;

private:
	ofTrueTypeFont font;
	ofColor font_Color = ofColor(0, 0, 0);
};

