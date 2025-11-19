#include "GuiApp.h"
#include <functional>
#include <memory>
#include "figures.h"

GuiApp::GuiApp(SimulationEngine& _engine, Particles& _particles, Lbm& _lbm ,ShapesHandler& _shapeshandler)
    : engine(_engine), lbm(_lbm), particles(_particles), shapeshandler(_shapeshandler)
{

}


//--------------------------------------------------------------
void GuiApp::setup() {


    list1 = ScrolledList(10, 250, 250, 380);
    list1.load_font("../../fonts/verdana.ttf");
    shapeshandler.set_list(list1);
    list1.set_onClick_Function([&](std::shared_ptr<Figure> _figure) {
        engine.disable_creating_mode();
        shapes_group.un_Latch_Buttons();
        engine.enable_modify_mode();
        engine.change_shape_to_modify(_figure);
        del_button.change_activation(true);
        shapeshandler.change_display_state(true);
        shapeshandler.set_shape_to_render();
        });
    list1.set_unClick_Function([&](std::shared_ptr<Figure> _figure) {
        engine.disable_modify_mode();
        engine.change_shape_to_modify(_figure);
        del_button.change_activation(false);
        shapeshandler.change_display_state(false);
        });

    del_button = Button(10, 640, 250, 70);
    del_button.set_caption("../../fonts/verdana.ttf", "Delete");
    del_button.change_activation(false);
    del_button.set_onClick_Function([&]() {
        engine.get_modified_shape()->delete_from_lbm(lbm);
        shapeshandler.list_ptr->delete_Object(engine.get_modified_shape());
        particles.initpar();
        engine.disable_modify_mode();
        engine.delete_figure();
        engine.change_shape_to_modify(nullptr);
        del_button.change_activation(false);
        shapeshandler.reset_tempShape();
        shapeshandler.change_display_state(false);
        del_button.unHover();
        shapeshandler.update_lattice();
        });


    triangle_button = Button(10, 10, 70, 70);
    triangle_button.set_type(Type_Of_Button::LATCH);
    triangle_button.set_icon("../../icons/triangle.svg");
    triangle_button.set_onClick_Function([&]() {
        del_button.change_activation(false);
        if (engine.get_modify_state())
        {
            engine.disable_modify_mode();
            engine.change_shape_to_modify(nullptr);
            shapeshandler.change_display_state(false);
            list1.unClick_list();
        }
        engine.enable_creating_mode();
        engine.change_shape(TRIANGLE);
        });
    triangle_button.set_unClick_Function([&]() {
        engine.disable_creating_mode();
        engine.change_shape(NONE);
        });
    
    rect_button= Button(100, 10, 70, 70);
    rect_button.set_type(Type_Of_Button::LATCH);
    rect_button.set_icon("../../icons/rectangle.svg");
    rect_button.set_onClick_Function([&]() {
        del_button.change_activation(false);
        if (engine.get_modify_state())
        {
            engine.disable_modify_mode();
            engine.change_shape_to_modify(nullptr);
            shapeshandler.change_display_state(false);
            list1.unClick_list();
        }
        engine.enable_creating_mode();
        engine.change_shape(RECTANGLE);
        });
    rect_button.set_unClick_Function([&]() {
        engine.disable_creating_mode();
        engine.change_shape(NONE);
        });

    circle_button = Button(190, 10, 70, 70);
    circle_button.set_type(Type_Of_Button::LATCH);
    circle_button.set_icon("../../icons/circle.svg");
    circle_button.set_onClick_Function([&]() {
        del_button.change_activation(false);
        if (engine.get_modify_state())
        {
            engine.disable_modify_mode();
            engine.change_shape_to_modify(nullptr);
            shapeshandler.change_display_state(false);
            list1.unClick_list();
        }
        engine.enable_creating_mode();
        engine.change_shape(CIRCLE);
        });
    circle_button.set_unClick_Function([&]() {
        engine.disable_creating_mode();
        engine.change_shape(NONE);
        });

    pause_button = Button(10, 90, 70, 70);
    pause_button.set_type(Type_Of_Button::LATCH);
    pause_button.set_icon("../../icons/pause.svg");
    pause_button.set_onClick_Function([&]() {
        engine.change_pause_state(true);
        });
    pause_button.set_unClick_Function([&]() {
        engine.change_pause_state(false);
        });

    restart_button = Button(100, 170, 70, 70);
    restart_button.set_icon("../../icons/restart.svg");
    restart_button.set_onClick_Function([&]() {

        memset(engine.F, 0, sizeof(engine.F));
        memset(engine.U, 0, sizeof(engine.U));
        memset(engine.R, 0, sizeof(engine.R));
        memset(engine.V, 0, sizeof(engine.V));
        memset(engine.df, 0, sizeof(engine.df));
        lbm.initbnd();
        lbm.initlbm();
        particles.initpar();
        engine.min_velocity = 0.0;
        engine.max_velocity = 0.0;
        engine.clear_figures();
        list1.clear_objects();
        list1.unClick_list();
        del_button.change_activation(false);
        if (engine.get_modify_state())
        {
            engine.disable_modify_mode();
            engine.change_shape_to_modify(nullptr);
            shapeshandler.change_display_state(false);
            list1.unClick_list();
        }

        shapeshandler.reset_tempShape();

        shapeshandler.update_lattice();
            

        });


    speed_up_button = Button(100, 90, 70, 70);
    speed_up_button.set_caption("../../fonts/verdana.ttf", "x2");
    speed_up_button.set_onClick_Function([&]() {
        engine.change_dt(2.0);
        });


    slow_down_button = Button(190, 90, 70, 70);
    slow_down_button.set_caption("../../fonts/verdana.ttf", "x0.5");
    slow_down_button.set_onClick_Function([&]() {
        engine.change_dt(0.5);
        });


    shapes_group.addButton(&triangle_button);
    shapes_group.addButton(&rect_button);
    shapes_group.addButton(&circle_button);

  
    img_button = Button(10, 170, 70, 70);
    img_button.set_caption("../../fonts/verdana.ttf", "IMG");
    img_button.set_onClick_Function([&]() {
        ofFileDialogResult file = ofSystemLoadDialog();
        if (file.bSuccess) {
            string path = file.getPath();
            if (ofToLower(ofFilePath::getFileExt(path)) != "ppm") {
                return;
            }

            std::shared_ptr<Figure> tempImg= std::make_shared<Image>();
            std::dynamic_pointer_cast<Image>(tempImg)->set_path(path);
            std::dynamic_pointer_cast<Image>(tempImg)->load_file();
            tempImg->add_to_lbm(lbm);
            std::dynamic_pointer_cast<Image>(tempImg)->set_multiplier(engine.window_multiplier);

            engine.add_figure(tempImg);
            shapeshandler.list_ptr->add_Object(tempImg, IMG);
        }
        });

    t_indicator = TextField(10, 790, 20, 5);
    t_indicator.set_caption("../../fonts/verdana.ttf", "T value: ");
}

//--------------------------------------------------------------
void GuiApp::update() {
    shapes_group.check_Hover(ofGetMouseX(), ofGetMouseY());

    pause_button.check_Hover(ofGetMouseX(), ofGetMouseY());
    speed_up_button.check_Hover(ofGetMouseX(), ofGetMouseY());
    slow_down_button.check_Hover(ofGetMouseX(), ofGetMouseY());
    img_button.check_Hover(ofGetMouseX(), ofGetMouseY());
    del_button.check_Hover(ofGetMouseX(), ofGetMouseY());
    restart_button.check_Hover(ofGetMouseX(), ofGetMouseY());

    list1.check_Hover(ofGetMouseX(), ofGetMouseY());

    t_indicator.change_value(lbm.tortuosity());
}

//--------------------------------------------------------------
void GuiApp::draw() {
    shapes_group.render_Buttons();

    pause_button.render_Button();
    del_button.render_Button();
    speed_up_button.render_Button();
    slow_down_button.render_Button();
    img_button.render_Button();
    restart_button.render_Button();
    list1.render_List();
    t_indicator.render();
}

//--------------------------------------------------------------
void GuiApp::keyPressed(int key) {
  
}

//--------------------------------------------------------------
void GuiApp::keyReleased(int key) {

}

//--------------------------------------------------------------
void GuiApp::mouseMoved(int x, int y) {

}

//--------------------------------------------------------------
void GuiApp::mouseDragged(int x, int y, int button) {

}

//--------------------------------------------------------------
void GuiApp::mousePressed(int x, int y, int button) {
    shapes_group.onClick();

    pause_button.OnClick();
    speed_up_button.OnClick();
    slow_down_button.OnClick();
    img_button.OnClick();
    del_button.OnClick();
    restart_button.OnClick();

    if (list1.check_Hover(ofGetMouseX(), ofGetMouseY()))
    {
        list1.onClick();
    }
}

//--------------------------------------------------------------
void GuiApp::mouseReleased(int x, int y, int button) {

}

//--------------------------------------------------------------
void GuiApp::mouseEntered(int x, int y) {

}

//--------------------------------------------------------------
void GuiApp::mouseExited(int x, int y) {

}

void GuiApp::mouseScrolled(ofMouseEventArgs& args)
{
    if (list1.is_hovered())
    {
        list1.change_Offset(args.scrollY);
    }
}

//--------------------------------------------------------------
void GuiApp::windowResized(int w, int h) {

}

//--------------------------------------------------------------
void GuiApp::gotMessage(ofMessage msg) {

}

//--------------------------------------------------------------
void GuiApp::dragEvent(ofDragInfo dragInfo) {

}