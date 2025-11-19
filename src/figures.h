 #pragma once
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <iostream>
#include <math.h>  
#include <utility> 

class Lbm;

enum object_Type { CIRCLE, RECTANGLE, TRIANGLE, IMG ,NONE};

class Figure {
public:
	virtual void set_pos(int _x, int _y) = 0;
	virtual void change_Size(int mx, int my) = 0;
	virtual void render() const = 0;

	virtual void move_values(std::shared_ptr<Figure> other) = 0;

	virtual ~Figure() = default;

	virtual void add_to_lbm(Lbm& lbm) = 0;
	virtual void delete_from_lbm(Lbm& lbm) const = 0;
	virtual bool check_mouse_colision(int mx, int my) = 0;

	virtual std::pair<int, int> get_pos() const = 0;
	virtual std::pair<int, int> get_vec() const = 0;

	virtual object_Type get_type() const = 0;
};

class Image : public Figure
{
private:
	int x = 0;
	int y = 0;

	int _nx, _ny = 0;

	int window_multiplier = 1;

	std::string path = "";
	std::ifstream ppmfile;

	std::vector<std::vector<short>> image_grid;
public:
	Image() = default;

	void set_pos(int _x, int _y) override {
		x = _x;
		y = _y;
	}

	void change_Size(int mx, int my) override {	return;	}

	void render() const override;
	void add_to_lbm(Lbm& lbm) override;
	void delete_from_lbm(Lbm& lbm) const override;

	bool check_mouse_colision(int mx, int my) override;

	void move_values(std::shared_ptr<Figure> other) override;

	void load_file();
	void free_grid()	{	image_grid.clear();	}

	void set_path(std::string _path) { path = _path; }
	void set_multiplier(int _mult) { window_multiplier = _mult; };

	std::pair<int, int> get_pos() const override { return std::make_pair(x, y); };
	std::pair<int, int> get_vec() const override { return std::make_pair(0, 0); };
	object_Type get_type() const override {	return IMG;	}

};



class Circle : public Figure {
private:

	int x = 0;
	int y = 0;
	int radius = 0;

	int vec_x = 0;
	int vec_y = 0;

public:

	Circle() = default;

	void set_pos(int _x, int _y) override {
		x = _x;
		y = _y;
	}

	bool check_mouse_colision(int mx, int my) override;

	void move_values(std::shared_ptr<Figure> other) override;

	void change_Size(int mx, int my) override {
		radius = static_cast<int>(sqrt(pow(mx, 2) + pow(my, 2)));
		vec_x = mx;
		vec_y = my;
	}

	void render() const override;
	void add_to_lbm(Lbm& lbm) override;
	void delete_from_lbm(Lbm& lbm) const override;

	std::pair<int, int> get_pos() const override { return std::make_pair(x, y); };
	std::pair<int, int> get_vec() const override { return std::make_pair(vec_x, vec_y); };
	object_Type get_type() const override { return CIRCLE; }
};

class Rect : public Figure {
private:

	int x = 0, y = 0;
	int width = 0, height = 0;

public:
	Rect() = default;

	void set_pos(int _x, int _y) override {
		x = _x;
		y = _y;
	}
	bool check_mouse_colision(int mx, int my) override;

	void move_values(std::shared_ptr<Figure> other) override;

	void change_Size(int _width, int _height) override {
		width = _width;
		height = _height;
	}

	void render() const override;
	void add_to_lbm(Lbm& lbm) override;
	void delete_from_lbm(Lbm& lbm) const override;

	object_Type get_type() const override {	return RECTANGLE;	}
	std::pair<int, int> get_pos() const override { return std::make_pair(x, y); };
	std::pair<int, int> get_vec() const override { return std::make_pair(width, height); };
};

class Triangle : public Figure {
private:

	int x, y = 0;
	int x2, y2 = 0;
	int x3, y3 = 0;

	int h_x, h_y = 0;

public:
	Triangle() = default; 

	void set_pos(int _x, int _y) override {
		x = _x;
		y = _y;
	}

	bool check_mouse_colision(int mx, int my) override;

	void move_values(std::shared_ptr<Figure> other) override;

	void change_Size(int mx, int my) override {
		double h = sqrt(pow(mx, 2) + pow(my, 2));
		double a = (2.0 * h) / sqrt(3.0);
		h_x = mx;
		h_y = my;

		double ratio = static_cast<double>(mx) / static_cast<double>(my);
		double alfa = atan(ratio);
		double beta = (3.14 / 2.0) - alfa;

		double dx = sin(beta) * (a / 2.0);
		double dy = cos(beta) * (a / 2.0);

		x2 = x + (mx + dx);
		y2 = y + (my - dy);
		x3 = x + (mx - dx);
		y3 = y + (my + dy);
	}

	void render() const override;
	void add_to_lbm(Lbm& lbm) override;
	void delete_from_lbm(Lbm& lbm) const override;

	std::pair<int, int> get_pos() const override { return std::make_pair(x, y); };
	std::pair<int, int> get_vec() const override { return std::make_pair(h_x, h_y); };
	object_Type get_type() const override {	return TRIANGLE;	}
};
