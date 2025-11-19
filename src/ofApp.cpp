#include "ofApp.h"


ofApp::ofApp(SimulationEngine& _engine, Particles& _particles, Lbm& _lbm, ShapesHandler& _shapeshandler)
    : engine(_engine), lbm(_lbm), particles(_particles), shapeshandler(_shapeshandler)
{

}

//--------------------------------------------------------------
void ofApp::setup() {

    lbm.initlbm();
    lbm.initbnd();
    cout << "# initialize lbm loop " << endl;
    for (int i = 0; i < 1e2; i++) lbm.lbm_exe();
    cout << "# done" << endl;
    particles.initpar();
    cout << "# done2" << endl;
}          

//--------------------------------------------------------------
void ofApp::update() {
    if (engine.pause == 0)
    {
            lbm.lbm_exe();
            particles.moveparinterpolate(engine.dt);
    }
}

//--------------------------------------------------------------
void ofApp::draw() {
    particles.drawpar(engine.mode);
    lbm.render_boundries();

    if (shapeshandler.get_display())
        shapeshandler.render(engine.get_shape());
}

void ofApp::mouseDragged(int x, int y, int button) {

    if (button == 0)
    {
        if (engine.get_creating_state())
        {
            shapeshandler.creating(ofGetMouseX(), ofGetMouseY());
        }
        else if (engine.get_modify_state())
        {
            shapeshandler.moving(ofGetMouseX(), ofGetMouseY());
        }
    }
    else if (button == 2)
    {
        if (engine.get_modify_state())
        {
        shapeshandler.resizing(ofGetMouseX(), ofGetMouseY());
        }
    }
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

    if (button == 0)
    {
        if (engine.get_creating_state())
        {
            shapeshandler.create_On(ofGetMouseX(), ofGetMouseY(), engine.get_shape());
        }
        else if (engine.get_modify_state())
        {
            shapeshandler.move_On(ofGetMouseX(), ofGetMouseY());
        }
        else if (shapeshandler.check_figure_click(ofGetMouseX(), ofGetMouseY()) )
            shapeshandler.move_On(ofGetMouseX(), ofGetMouseY());
    }
    else if (button==2)
    {
        if (engine.get_modify_state())
        {
            shapeshandler.resize_On(ofGetMouseX(), ofGetMouseY());
        }
        else if (shapeshandler.check_figure_click(ofGetMouseX(), ofGetMouseY()))
            shapeshandler.resize_On(ofGetMouseX(), ofGetMouseY());
    }
}

void ofApp::mouseReleased(int x, int y, int button) {

    if (button == 0)
    {
        if (engine.get_creating_state())
        {
            shapeshandler.create_Off(ofGetMouseX(), ofGetMouseY(), engine.get_shape());
            particles.initpar();
        }
        else if (engine.get_modify_state())
        {
            shapeshandler.move_Off(ofGetMouseX(), ofGetMouseY());
            particles.initpar();
        }
    }
    else if (button == 2)
    {
        if (engine.get_modify_state())
        {
            shapeshandler.resize_Off(ofGetMouseX(), ofGetMouseY());
            particles.initpar();
        }
    }

    if (engine.get_modify_state_on_click())
    {
        engine.disable_modify_mode_on_click();
        engine.disable_modify_mode();
        engine.change_shape_to_modify(nullptr);
    }
}
