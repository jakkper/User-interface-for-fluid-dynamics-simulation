#include "ofMain.h"
#include "ofApp.h"
#include "GuiApp.h"
#include <iostream>

#include <windows.h>
#include <iostream>

SimulationEngine engine;

int main()
{
    SimulationEngine* engine = new SimulationEngine();

    Particles particles(*engine);
    Lbm lbm(*engine);
    ShapesHandler shapeshandler(*engine, lbm);

    ofGLWindowSettings settings;

    settings.setSize(engine->LX* engine->window_multiplier, engine->LY * engine->window_multiplier);
    settings.setPosition(ofVec2f(20, 100));
    auto mainWindow = ofCreateWindow(settings);

    settings.setSize(270, 800);
    settings.setPosition(ofVec2f(20, 20));
    auto guiWindow = ofCreateWindow(settings);

    auto mainApp = make_shared<ofApp>(*engine, particles, lbm, shapeshandler);
    auto guiApp = make_shared<GuiApp>(*engine, particles, lbm, shapeshandler);

    ofRunApp(guiWindow, guiApp);
    ofRunApp(mainWindow, mainApp);
    ofRunMainLoop();

    delete engine;
    return 0;
}
