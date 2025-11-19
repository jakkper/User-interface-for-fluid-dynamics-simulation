/**
 * Symulacje Komputerowe w Fizyce, wydanie 2 - rozszerzone
 * Metoda LBM - Implmentacja w C
 * Autor: Maciej Matyka, 2018-12-22
 **/

#include "Lbm.h"
#include "ofMain.h"
#include <algorithm> 

using namespace std;

int Lbm::c = 1;

Lbm::Lbm(SimulationEngine& _engine)
	:engine(_engine)
{
	fx = 0.0000025;
	tau = 0.55;
	vis = (2 * tau - 1) / 6.0;
}


void Lbm::add_ppm(int x, int y, const std::vector<std::vector<short>>& _grid)
{
	x = static_cast<int>(x / engine.window_multiplier);
	y = static_cast<int>(y / engine.window_multiplier);

	int _nx = _grid.size();
	int _ny = _grid.empty() ? 0 : _grid[0].size();

	for (int j = y; j < (_ny+y); j++) 
	{ 
		for (int i = x; i < (_nx+x); i++) 
		{
			if (i >= 0 && j >= 0 && i < engine.LX && j <= engine.LY && _grid[i - x][j - y] == 1)
				engine.F[i][engine.LY - j] = 1;
		}
	}

detect_boundries();
}


void Lbm::delete_ppm(int x, int y,const std::vector<std::vector<short>>& _grid)
{
	x = static_cast<int>(x / engine.window_multiplier);
	y = static_cast<int>(y / engine.window_multiplier);

	int _nx = _grid.size();
	int _ny = _grid.empty() ? 0 : _grid[0].size();

	for (int j = y; j < _ny + y; j++) {          // Read data
		for (int i = x; i < _nx + x; i++) {
			if (i >= 0 && j >= 0 && i < engine.LX && j <= engine.LY && _grid[i - x][j - y] == 1)
				engine.F[i][engine.LY - j] = 0;
		}
	}

	detect_boundries();
}

// Oblicz liczbe Reynoldsa Re = uL/mu na podstawie:
// - sredniej predkosci wzdluz przekroju
// - lepkosci kinematycznej
// - wielkosci ciala (np. srednicy)
float Lbm::Reynolds(void)
{
	// oblicz LENGTH (wysokosc w polowie ukladu)
	float LENGTH = 0;
	for (int j = engine.LY - 2; j >= 0 && engine.F[engine.LX / 2][j] != 1; j--)
	{
		LENGTH += 1;
	}
	LENGTH = engine.LY - LENGTH;		//	 BIERZEMY WYSOKOŚĆ AUTA

	// oblicz u srednie
	float u = 0;
	int s = 0;
	for (int j = 0; j < engine.LY; j++)
	{
		if (engine.F[2][j] == 0)		// plyn
		{
			s++;
			u = u + engine.U[2][j];
		}
	}
	u /= s;			// u srednie
	//float LENGTH = RADIUS;

	return u * LENGTH / vis;
}

void Lbm::initbnd()
{
	// czysc flagi (ustaw oznaczenia na siatce na 0 - "wszystkie z plynem")
	for (int i = 0; i < engine.LX; i++)
		for (int j = 0; j < engine.LY; j++)
			engine.F[i][j] = 0;

	// ustaw gorna i dolna powierzchnie jako sciane
	for (int i = 0; i < engine.LX; i++)
		engine.F[i][0] = engine.F[i][engine.LY - 1] = 1;
}




// A2
void Lbm::initlbm(void)
{
	// inicjalizacja df
	for (int i = 0; i < engine.LX; i++)
		for (int j = 0; j < engine.LY; j++)
			for (int k = 0; k < 9; k++)
				engine.df[0][i][j][k] = engine.df[1][i][j][k] = w[k];
}


// A4 - wartosci makroskopowe
void Lbm::macro(int c)
{
	for (int x = 0; x < engine.LX; x++)
		for (int y = 0; y < engine.LY; y++)
			if (engine.F[x][y] == 0)
			{
				float rho = 0, ux = 0, uy = 0;
				for (int i = 0; i < 9; i++)			// calculate density and velocity
				{
					rho = rho + engine.df[c][x][y][i];
					ux = ux + engine.df[c][x][y][i] * ex[i];
					uy = uy + engine.df[c][x][y][i] * ey[i];
				}
				ux /= rho;
				uy /= rho;

				engine.U[x][y] = ux;        // force
				engine.V[x][y] = uy;
				engine.R[x][y] = rho;
			}
			else
			{
				engine.U[x][y] = 0;
				engine.V[x][y] = 0;
				engine.R[x][y] = 0;
			}

}

// A5 - oblicz "f z tyld¹" - krok kolizji
void Lbm::collision(int c)
{
	float ux, uy, rho;
	for (int x = 0; x < engine.LX; x++)
		for (int y = 0; y < engine.LY; y++)
			if (engine.F[x][y] == 0)       // (model BGK bez relaksacji na komÃ³rkach brzegowych: Zou, He, 1997)
			{
				ux = engine.U[x][y];
				uy = engine.V[x][y];
				rho = engine.R[x][y];

				// si³a zewnetrzna             
			   //ux = ux + fx * tau / rho;		// wzor (4.54)                 ----->II, https://doi.org/10.1016/j.ijheatmasstransfer.2009.11.014

			   // Forcing thread 2: http://www.palabos.org/forum/read.php?3,1075,4792
			   // Kuzmin.pdf
			   // Fi=-3 omega_i rho c_i * F / c^2
				float feq;
				for (int i = 0; i < 9; i++)
				{
					// rÃ³wnanie 4.52		
					feq = w[i] * rho * (1.0f - (3.0f / 2.0f) * (ux * ux + uy * uy) + 3.0f * (ex[i] * ux + ey[i] * uy)
						+ (9.0f / 2.0f) * (ex[i] * ux + ey[i] * uy) * (ex[i] * ux + ey[i] * uy));
					// "f z tyldÂ¹" zapamiÃªtujemy w miejscu aktualnej funkcji rozkÂ³adu

					float Fi = 3 * w[i] * rho * (ex[i] * fx + ey[i] * 0);       // fy=0  // A.A. Mohamad, A. Kuzmin / International Journal of Heat and Mass Transfer 53 (2010) 990–996

					engine.df[c][x][y][i] = engine.df[c][x][y][i] - (1 / tau) * (engine.df[c][x][y][i] - feq) + Fi;
				}


			}
}

void Lbm::transport(int c)
{
	for (int x = 0; x < engine.LX; x++)
		for (int y = 0; y < engine.LY; y++)
			if (engine.F[x][y] == 0)
			{

				for (int i = 0; i < 9; i++)
				{
					int xp = (x + ex[i] + engine.LX) % (engine.LX);    
					int yp = (y + ey[i] + engine.LY) % (engine.LY);

					if (engine.F[xp][yp] == 1 || engine.F[xp][yp] == 2)
						engine.df[1 - c][x][y][inv[i]] = engine.df[c][x][y][i];
					else
						engine.df[1 - c][xp][yp][i] = engine.df[c][x][y][i];
				}
			}
}


void Lbm::lbm_exe(void)
{
	c = 1 - c;                       // wybierz na ktÃ³rej siatce pracujemy (1,0,1,0,1,0...)
	macro(c);
	collision(c);
	transport(c);
}


float Lbm::tortuosity(void)
{
	/*	// Skrypt Palabos
	   T calc_tortuositypal(MultiBlockLattice2D<T, DESCRIPTOR> &lat)
		{
			  Box2D crossection(0,0,0,L-1);
			  plint xComponent = 0;
			  //T q = computeSum(*computeVelocityComponent(lat, crossection, xComponent ) );
			  Box2D pm(MAR,MAR+L-1,0,L-1);
			  T absvelsum = computeSum(*computeVelocityNorm(lat, pm) );
			  T xvelsum = computeSum(*computeVelocityComponent(lat, pm, xComponent ));
			  //T t = absvelsum / ( q * L ) ;
			  T t = absvelsum / xvelsum;
			  return t;
		}
	  */

	  // calc absvelsum
	float absvelsum = 0, xvelsum = 0;

	for (int x = 0; x < engine.LX; x++)
		for (int y = 0; y < engine.LY; y++)
			if (engine.F[x][y] == 0)
			{
				absvelsum += sqrt(engine.U[x][y] * engine.U[x][y] + engine.V[x][y] * engine.V[x][y]);
				xvelsum += engine.U[x][y];
			}

	float t = 0;
	if (xvelsum) t = absvelsum / xvelsum;

	return t;
}

void Lbm::add_rect(int _x, int _y, int _width, int _height)
{
	int gx = static_cast<int>(_x / engine.window_multiplier);
	int gwidth = static_cast<int>(_width / engine.window_multiplier);
	int gheight = static_cast<int>(_height / engine.window_multiplier);

	int gy = engine.LY - static_cast<int>(_y / engine.window_multiplier) - gheight;

	for (int j = gy; j < gy + gheight; j++)
		for (int i = gx; i < gx + gwidth; i++)
		{
			if (i >= 0 && i < engine.LX && j >= 0 && j < engine.LY)
				engine.F[i][j] = 1;
		}
	detect_boundries();
}

void Lbm::delete_rect(int _x, int _y, int _width, int _height)
{
	int gx = static_cast<int>(_x / engine.window_multiplier);
	int gwidth = static_cast<int>(_width / engine.window_multiplier);
	int gheight = static_cast<int>(_height / engine.window_multiplier);

	int gy = engine.LY - static_cast<int>(_y / engine.window_multiplier) - gheight;

	for (int j = gy; j < gy + gheight; j++)
		for (int i = gx; i < gx + gwidth; i++)
		{
			if (i >= 0 && i < engine.LX && j >= 0 && j < engine.LY)
				engine.F[i][j] = 0;
		}
	detect_boundries();
}

void Lbm::add_circle(int x, int y, int radius)
{
	int gx = static_cast<int>(x / engine.window_multiplier);
	int gradius = static_cast<int>(radius / engine.window_multiplier);
	int gy = engine.LY - static_cast<int>(y / engine.window_multiplier);

	for (int j = gy - gradius; j <= gy + gradius; j++)
		for (int i = gx - gradius; i <= gx + gradius; i++)
		{
			if (i >= 0 && i < engine.LX && j >= 0 && j < engine.LY)
			{
				double distance = sqrt((i - gx) * (i - gx) + (j - gy) * (j - gy));
				if (distance < gradius)
					engine.F[i][j] = 1;
			}
		}
	detect_boundries();
}

void Lbm::delete_circle(int x, int y, int radius)
{
	int gx = static_cast<int>(x / engine.window_multiplier);
	int gradius = static_cast<int>(radius / engine.window_multiplier);
	int gy = engine.LY - static_cast<int>(y / engine.window_multiplier);

	for (int j = gy - gradius; j <= gy + gradius; j++)
		for (int i = gx - gradius; i <= gx + gradius; i++)
		{
			if (i >= 0 && i < engine.LX && j >= 0 && j < engine.LY)
			{
				double distance = sqrt((i - gx) * (i - gx) + (j - gy) * (j - gy));
				if (distance < gradius)
					engine.F[i][j] = 0;
			}
		}
	detect_boundries();
}

void Lbm::add_triangle(int _x1, int _y1, int _x2, int _y2, int _x3, int _y3)
{
	int x1 = static_cast<int>(_x1 / engine.window_multiplier);
	int y1 = engine.LY - static_cast<int>(_y1 / engine.window_multiplier);

	int x2 = static_cast<int>(_x2 / engine.window_multiplier);
	int y2 = engine.LY - static_cast<int>(_y2 / engine.window_multiplier);

	int x3 = static_cast<int>(_x3 / engine.window_multiplier);
	int y3 = engine.LY - static_cast<int>(_y3 / engine.window_multiplier);


	auto P_inside = [&](int px, int py) {
		double s1 = (y3 - y1);
		double s2 = (x3 - x1);
		double s3 = (y2 - y1);
		double s4 = (py - y1);

		double w1 = (x1 * s1 + s4 * s2 - px * s1) / (s3 * s2 - (x2 - x1) * s1);
		double w2 = (s4 - w1 * s3) / s1;
		return w1 >= 0 && w2 >= 0 && (w1 + w2) <= 1;
		};

	for (int j = 0; j < engine.LY; j++)
		for (int i = 0; i < engine.LX; i++)
		{
			if (P_inside(i,j))
				engine.F[i][j] = 1;
		}
	detect_boundries();
}

void Lbm::delete_triangle(int _x1, int _y1, int _x2, int _y2, int _x3, int _y3)
{
	int x1 = static_cast<int>(_x1 / engine.window_multiplier);
	int y1 = engine.LY - static_cast<int>(_y1 / engine.window_multiplier);

	int x2 = static_cast<int>(_x2 / engine.window_multiplier);
	int y2 = engine.LY - static_cast<int>(_y2 / engine.window_multiplier);

	int x3 = static_cast<int>(_x3 / engine.window_multiplier);
	int y3 = engine.LY - static_cast<int>(_y3 / engine.window_multiplier);


	auto P_inside = [&](int px, int py) {
		double s1 = (y3 - y1);
		double s2 = (x3 - x1);
		double s3 = (y2 - y1);
		double s4 = (py - y1);

		double w1 = (x1 * s1 + s4 * s2 - px * s1) / (s3 * s2 - (x2 - x1) * s1);
		double w2 = (s4 - w1 * s3) / s1;
		return w1 >= 0 && w2 >= 0 && (w1 + w2) <= 1;
		};

	for (int j = 0; j < engine.LY; j++)
		for (int i = 0; i < engine.LX; i++)
		{
			if (P_inside(i, j))
				engine.F[i][j] = 0;
		}
	detect_boundries();
}

void Lbm::detect_boundries()
{
	for (int j = 1; j < engine.LY-1; j++)
		for (int i = 1; i < engine.LX-1; i++)
		{
			if ( (engine.F[i][j] == 1) && ( (engine.F[i-1][j] == 0) || (engine.F[i+1][j] == 0) || (engine.F[i][j-1] == 0) || (engine.F[i][j+1] == 0) || (engine.F[i-1][j-1] == 0) || (engine.F[i+1][j+1] == 0) || (engine.F[i-1][j+1] == 0) || (engine.F[i+1][j-1] == 0)) )
			{
				engine.F[i][j] = 2;
			}
		}
}

void Lbm::render_boundries()
{
	ofSetColor(0, 0, 0, 255);
	for (int j = 0; j < engine.LY; j++)
	{
		for (int i = 0; i < engine.LX; i++)
		{
			if (engine.F[i][j] == 2)
			{
				ofDrawRectangle(i * 2 * engine.window_multiplier, (engine.LY-j) * 2 * engine.window_multiplier, 2 * engine.window_multiplier, 2 * engine.window_multiplier);
			}
		}
	}
}