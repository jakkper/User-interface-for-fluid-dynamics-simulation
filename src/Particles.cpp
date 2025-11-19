
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "Lbm.h"
#include "Particles.h"
#include <iostream>
#include "ofApp.h"



Particles::Particles(SimulationEngine& _engine)
	: engine(_engine)
{
	par = std::make_unique<double[]>(NPARMAX * engine.PC);
	velocities = std::make_unique<double[]>(NPARMAX);
}

void Particles::parrandom(int i)
{
	par[i * engine.PC] = engine.W* (rand() / double(RAND_MAX)); // x
	par[i * engine.PC + 1] = engine.H* (rand() / double(RAND_MAX)); // y
}

void Particles::initpar(void)
{
	for (int k = 0; k < engine.npar; k++)
		parrandom(k);
}

void Particles::xytoij(int& i, int& j, float x, float y)
{
	i = int(floor(x * engine.L0));	
	j = int(floor(y * engine.L0));  
}

void Particles::update_vel_boundries()
{
	for (int i = 0; i < (NPARMAX * engine.PC); i++)
	{
		if (velocities[i] > engine.max_velocity)
			engine.max_velocity = velocities[i];
	}
}


void Particles::movepar(double dt)
{
	int i, j, k, ip, jp;
	double x, y, xp, yp;

	for (k = 0; k < engine.npar; k++)
	{
		x = par[k * engine.PC];
		y = par[k * engine.PC + 1];
		xytoij(i, j, x, y);

		while (engine.F[i][j] == 1)
		{
			parrandom(k);
			x = par[k * engine.PC];
			y = par[k * engine.PC + 1];
			xytoij(i, j, x, y);
		}

		x = x + engine.U[i][j] * dt;
		y = y + engine.V[i][j] * dt;

		double v = sqrt( pow(engine.U[i][j],2) + pow(engine.V[i][j], 2));
		

		if ((round(v * 100) / 100) > engine.max_velocity)
			engine.max_velocity = round(v * 100) / 100;

		if (engine.max_velocity == engine.min_velocity) {
			velocities[k] = 240;
		}
		else {
			velocities[k] = 240 * (1 - (v * 100) / 100 - engine.min_velocity) / (engine.max_velocity - engine.min_velocity);
		}

		// warunki periodyczne
		while (x < 0) x = engine.W + x;
		while (y < 0) y = engine.H + y;
		while (x > engine.W) x = x - engine.W;
		while (y > engine.H) y = y - engine.H;

		par[k * engine.PC] = x;
		par[k * engine.PC + 1] = y;
	}
}


double Particles::BilinearInterpolation(double x, double y, float x1, float x2, float y1, float y2, double f11, double f21, double f22, double f12)
{
	// @Numerical Recipes
	double t = (x - x1) / (x2 - x1);
	double u = (y - y1) / (y2 - y1);
	return (1 - t) * (1 - u) * f11 + t * (1 - u) * f21 + t * u * f22 + (1 - t) * u * f12;
}

void Particles::moveparinterpolate(double dt)
{
	int i, j, k;
	int ip, jp;
	double x, y;
	for (k = 0; k < engine.npar; k++)
	{
		x = par[k * engine.PC];
		y = par[k * engine.PC + 1];
		xytoij(i, j, x, y);    
		// zamie� x,y -> i,j 

		if (i >= 0 && i < engine.LX && j >= 0 && j < engine.LY)
		{
			while (engine.F[i][j] == 1) {
				parrandom(k);
				x = par[k * engine.PC];
				y = par[k * engine.PC + 1];
				xytoij(i, j, x, y);

				if ( i < 0 && i == engine.LX && j < 0 && j == engine.LY)
					break;
			}
		}

		double temp;
		float fracx = x * engine.L0 - i;
		float fracy = y * engine.L0 - j;

		if (fracx >= 0.5) 	ip = i + 1; //int(x * (L-1) + L ) % (L);	// x=0 => i = 0, x=1 => L-2
		else 		ip = i - 1;

		if (fracy >= 0.5)
			jp = j + 1; //int(x * (L-1) + L ) % (L);	// x=0 => i = 0, x=1 => L-2
		else
			jp = j - 1;

		ip = int(ip + engine.LX) % (engine.LX);		// i=0 => 0, i=-1 => L-1
		jp = int(jp + engine.LY) % (engine.LY);		// i=L-1 => L-1, L => 0

		if (i > ip) { int k = i; i = ip; ip = k; }
		if (j > jp) { int k = j; j = jp; jp = k; }

		float x1, x2, y1, y2;

		x1 = i + 0.5;       x2 = ip + 0.5;
		y1 = j + 0.5;       y2 = jp + 0.5;

		if (y * engine.L0 < 0.5)
		{
			y1 = 0.5;
			y2 = -0.5;
		}
		if (x * engine.L0 < 0.5)
		{
			x1 = -0.5;
			x2 = 0.5;
		}

		x = x + BilinearInterpolation(x * engine.L0, y * engine.L0, x1, x2, y1, y2, engine.U[i][j], engine.U[ip][j], engine.U[ip][jp], engine.U[i][jp]) * dt;
		y = y + BilinearInterpolation(x * engine.L0, y * engine.L0, x1, x2, y1, y2, engine.V[i][j], engine.V[ip][j], engine.V[ip][jp], engine.V[i][jp]) * dt;

		while (x < 0) 	x = engine.W + x;
		while (y < 0)	y = engine.H + y;
		while (x > engine.W)	x = x - engine.W;
		while (y > engine.H)	y = y - engine.H;
		par[k * engine.PC] = x;
		par[k * engine.PC + 1] = y;

		double v = sqrt(pow(engine.U[i][j], 2) + pow(engine.V[i][j], 2));

		if (v> engine.max_velocity)
			engine.max_velocity = v;
		velocities[k] = v;
	}
}

void Particles::drawpar(int mode)
{
	ofColor color;
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_POINT_SMOOTH);
	glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
	glPointSize(2);

	float a = 0.7;
	if (mode == 0)
		a = engine.mnoznik_alpha * 0.125;
	glEnable(GL_BLEND);

	float scaleX = ofGetWidth() / engine.W;
	float scaleY = ofGetHeight() / engine.H;
	glBegin(GL_POINTS);
	 for ( int k=0; k< engine.npar; k++)
	  {
		 int value;

			 value = 240 * (1 - (velocities[k] - engine.min_velocity) / (engine.max_velocity - engine.min_velocity));
		 
		 color.setHsb(ofMap(value, 0, 360, 0, 255), 200, 200);
		 glColor4f(color.r / 255.0, color.g / 255.0, color.b / 255.0, a);
		 glVertex2f(par[k * engine.PC] * scaleX, (engine.H - par[k * engine.PC + 1]) * scaleY);
	  }
	 glEnd();   

	 glScalef(0.5,0.5,1.0);   
	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(2, GL_DOUBLE, 0, par.get());
	glDrawArrays(GL_POINTS, 0, engine.npar);
	glDisableClientState(GL_VERTEX_ARRAY);

}
