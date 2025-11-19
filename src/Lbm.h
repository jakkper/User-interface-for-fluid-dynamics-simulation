#pragma once
#ifndef LBM_H
#define LBM_H

#include <windows.h>
#include <string>
#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <string>
#include <sstream>
#include <vector>
#include "SimulationEngine.h"

class Lbm
{
	private:
		SimulationEngine& engine;
		const int ex[9] = { 0,  1,0,-1, 0,  1,-1,-1, 1 };
		const int ey[9] = { 0,  0,1, 0,-1,  1, 1,-1,-1 };
		const int inv[9] = { 0, 3,4, 1, 2,  7, 8, 5, 6 };
		const float w[9] = { 4.0 / 9.0,  1.0 / 9.0,1.0 / 9.0,1.0 / 9.0,1.0 / 9.0,   1.0 / 36.0,1.0 / 36.0,1.0 / 36.0,1.0 / 36.0 };

		float fx;
		float tau;
		float vis;
		static int c;

	public:
		Lbm(SimulationEngine& _engine);
		float tortuosity(void);
		float Reynolds(void);
		void lbm_exe(void);
		void initlbm();
		void initbnd();
		void macro(int c);
		void collision(int c);
		void transport(int c);

		void add_ppm(int x, int y, const std::vector<std::vector<short>>& _grid);
		void delete_ppm(int x, int y, const std::vector<std::vector<short>>& _grid);

		void add_rect(int _x,int _y, int _width, int _height);
		void delete_rect(int _x, int _y, int _width, int _height);

		void add_circle(int x, int y, int radius);
		void delete_circle(int x, int y, int radius);

		void add_triangle(int x1,int y1, int x2, int y2, int x3, int y3);
		void delete_triangle(int x1, int y1, int x2, int y2, int x3, int y3);

		void detect_boundries();
		void render_boundries();


};		


#endif

