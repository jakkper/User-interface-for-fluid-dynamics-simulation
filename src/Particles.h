#ifndef PARTICLES_H
#define PARTICLES_H

#include <memory>
#include "SimulationEngine.h"


class Particles
{
private:
	SimulationEngine& engine;


public:
	static constexpr int NPARMAX = 16 * 4096;
	std::unique_ptr<double[]> par;
	std::unique_ptr<double[]> velocities;

	Particles(SimulationEngine& _engine);
	void drawpar(int mode);
	void initpar();
	void parrandom(int i);
	void movepar(double dt);
	void moveparinterpolate(double dt);
	void xytoij(int& i, int& j, float x, float y);
	double BilinearInterpolation(double x, double y, float x1, float x2, float y1, float y2, double f11, double f21, double f22, double f12);
	
	void update_vel_boundries();
};

#endif