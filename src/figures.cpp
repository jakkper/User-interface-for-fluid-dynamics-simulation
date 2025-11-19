#include "figures.h"
#include "ofMain.h"
#include "Lbm.h"

void Rect::add_to_lbm(Lbm& lbm) {
	if (width < 0) {
		width = abs(width);
		x -= width;
	}
	if (height < 0) {
		height = abs(height);
		y -= height;
	}

	lbm.add_rect(x, y, width, height);
}

void Rect::delete_from_lbm(Lbm& lbm) const {
	lbm.delete_rect(x, y, width, height);
}

void Rect::render() const {
	ofPushStyle();
	ofEnableAlphaBlending();

	ofSetColor(0, 0, 0, 255);
	ofFill();

	ofDrawRectangle(x * 2, y * 2, width * 2, height * 2);
	ofPopStyle();
}

bool Rect::check_mouse_colision(int mx, int my)
{
	return ( ((mx>x) && (mx < (x+width))) && ((my>y) && (my<(y+height))) );
}

void Rect::move_values(std::shared_ptr<Figure> other)
{
	x = std::dynamic_pointer_cast<Rect>(other)->x;
	y = std::dynamic_pointer_cast<Rect>(other)->y;
	width = std::dynamic_pointer_cast<Rect>(other)->width;
	height = std::dynamic_pointer_cast<Rect>(other)->height;
}


void Image::load_file()
{
	ppmfile = std::ifstream(path.c_str());

	std::string line;

	std::getline(ppmfile, line);	
	getline(ppmfile, line);
	std::istringstream iss(line);
	iss >> _nx >> _ny;

	image_grid = std::vector<std::vector<short>>(_nx, std::vector<short>(_ny, 0));

	getline(ppmfile, line);
	getline(ppmfile, line);

	for (int j = 0; j < _ny; j++) {
		for (int i = 0; i < _nx; i++) {
			ppmfile >> line;
			int red = atoi(line.c_str());
			ppmfile >> line;
			int green = atoi(line.c_str());
			ppmfile >> line;
			int blue = atoi(line.c_str());


			if ( red == 255 && green==255 && blue==255)
				image_grid[i][j] = 0;
			else
				image_grid[i][j] = 1;

		}
	}

	ppmfile.close();
}

void Image::render() const
{
	ofSetColor(0, 0, 0, 255);
	for (int j = 0; j < _ny; j++) {
		for (int i = 0; i < _nx; i++) {
			if (image_grid[i][j] == 1)
			{

				ofDrawRectangle(x*2 +i*2* window_multiplier, y*2+j*2* window_multiplier, 2* window_multiplier, 2* window_multiplier);
			}
		}
	}
}

bool Image::check_mouse_colision(int mx, int my)
{
	if ((((mx >= x) && (mx <= (x + (_nx * window_multiplier)))) && ((my >= y) && (my <= (y + (_ny * window_multiplier))))));
	{
		for (int j = 0; j < _ny; j++) {
			for (int i = 0; i < _nx; i++) {
				if (image_grid[i][j] == 1)
				{
					int _x = x  + i  * window_multiplier;
					int _y = y  + j  * window_multiplier;
					int _a =  window_multiplier;
					if ((((mx >= _x) && (mx <= (_x + (_a)))) && ((my >= _y) && (my <= (_y + _a)))))
					{
						return true;
					}

				}
			}
		}
	}
	return false;
}


void Image::add_to_lbm(Lbm &lbm)
{
	lbm.add_ppm(x, y, image_grid);
}

void Image::delete_from_lbm(Lbm& lbm) const
{
	lbm.delete_ppm(x, y, image_grid);
}

void Image::move_values(std::shared_ptr<Figure> other)
{
	x = std::dynamic_pointer_cast<Image>(other)->x;
	y = std::dynamic_pointer_cast<Image>(other)->y;
	_nx = std::dynamic_pointer_cast<Image>(other)->_nx;
	_ny = std::dynamic_pointer_cast<Image>(other)->_ny;
	path = std::dynamic_pointer_cast<Image>(other)->path;
	window_multiplier = std::dynamic_pointer_cast<Image>(other)->window_multiplier;
	image_grid = std::dynamic_pointer_cast<Image>(other)->image_grid;
}

void Circle::add_to_lbm(Lbm& lbm)	{

	lbm.add_circle(x, y, radius);
}

void Circle::delete_from_lbm(Lbm& lbm) const {
	lbm.delete_circle(x, y, radius);
}

bool Circle::check_mouse_colision(int mx, int my)
{
	return sqrt((x - mx) * (x - mx) + (y - my) * (y - my))<radius;
}

void Circle::move_values(std::shared_ptr<Figure> other)
{
	x = std::dynamic_pointer_cast<Circle>(other)->x;
	y = std::dynamic_pointer_cast<Circle>(other)->y;
	radius = std::dynamic_pointer_cast<Circle>(other)->radius;
	vec_x = std::dynamic_pointer_cast<Circle>(other)->vec_x;
	vec_y = std::dynamic_pointer_cast<Circle>(other)->vec_y;
}

void Circle::render() const {
	ofPushStyle();
	ofEnableAlphaBlending();

	ofSetColor(0, 0, 0, 255);
	ofFill();

	ofDrawCircle(x * 2, y * 2, radius * 2);
	ofPopStyle();
}

void Triangle::render() const {
	ofPushStyle();
	ofEnableAlphaBlending();

	ofSetColor(0, 0, 0, 255);
	ofFill();

	ofDrawTriangle(x *2 ,y * 2,x2 * 2,y2 * 2,x3 * 2,y3 * 2);
	ofPopStyle();
}

void Triangle::add_to_lbm(Lbm& lbm) {
	lbm.add_triangle(x,y,x2,y2,x3,y3);
}

void Triangle::delete_from_lbm(Lbm& lbm) const {
	lbm.delete_triangle(x, y, x2, y2, x3, y3);
}

bool Triangle::check_mouse_colision(int mx, int my)
{
		double s1 = (y3 - y);
		double s2 = (x3 - x);
		double s3 = (y2 - y);
		double s4 = (my - y);

		double w1 = (x * s1 + s4 * s2 - mx * s1) / (s3 * s2 - (x2 - x) * s1);
		double w2 = (s4 - w1 * s3) / s1;

		return w1 >= 0 && w2 >= 0 && (w1 + w2) <= 1;
		
}

void Triangle::move_values(std::shared_ptr<Figure> other)
{
	x = std::dynamic_pointer_cast<Triangle>(other)->x;
	y = std::dynamic_pointer_cast<Triangle>(other)->y;
	x2 = std::dynamic_pointer_cast<Triangle>(other)->x2;
	y2 = std::dynamic_pointer_cast<Triangle>(other)->y2;
	x3 = std::dynamic_pointer_cast<Triangle>(other)->x3;
	y3 = std::dynamic_pointer_cast<Triangle>(other)->y3;

	h_x = std::dynamic_pointer_cast<Triangle>(other)->h_x;
	h_y = std::dynamic_pointer_cast<Triangle>(other)->h_y;
}