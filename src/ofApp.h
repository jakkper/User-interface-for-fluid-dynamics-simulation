#pragma once
#include "ofMain.h"
#include "Lbm.h"
#include "Particles.h"
#include "ShapesHandler.h"

class SimulationEngine;

class ofApp : public ofBaseApp {
private:
    SimulationEngine& engine; 
    Particles& particles;    
    Lbm& lbm;    
    ShapesHandler& shapeshandler;
public:
    ofApp(SimulationEngine& _engine, Particles& _particles, Lbm& _lbm, ShapesHandler& _shapeshandler);


    void setup();
    void update();
    void draw();

    void mouseDragged(int x, int y, int button);
    void mousePressed(int x, int y, int button);
    void mouseReleased(int x, int y, int button);
};

