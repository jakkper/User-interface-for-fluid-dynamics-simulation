#pragma once
#include "ofMain.h"
#include "Lbm.h"
#include "Particles.h"
#include "ShapesHandler.h"

#include "Gui_Elements/Button.h"
#include "Gui_Elements/ScrolledList.h"
#include "Gui_Elements/TextField.h"

class SimulationEngine;

class GuiApp : public ofBaseApp {
private:
    SimulationEngine& engine;
    Particles& particles;
    Lbm& lbm;
    ShapesHandler& shapeshandler;

    Button triangle_button;
    Button rect_button;
    Button circle_button;
    ButtonGroup shapes_group;

    Button pause_button;
    Button speed_up_button;
    Button slow_down_button;
    Button img_button;
    Button del_button;

    Button restart_button;

    ScrolledList list1;

    TextField t_indicator;


public:
    GuiApp(SimulationEngine& _engine, Particles& _particles, Lbm& _lbm, ShapesHandler& _shapeshandler);

    int test = 0;

    void setup();
    void update();
    void draw();

    void keyPressed(int key);
    void keyReleased(int key);
    void mouseMoved(int x, int y);
    void mouseDragged(int x, int y, int button);
    void mousePressed(int x, int y, int button);
    void mouseReleased(int x, int y, int button);
    void mouseEntered(int x, int y);
    void mouseExited(int x, int y);
    void windowResized(int w, int h);
    void mouseScrolled(ofMouseEventArgs& args);
    void dragEvent(ofDragInfo dragInfo);
    void gotMessage(ofMessage msg);
};

