#pragma once
#include <vector>
#include <memory> 
#include <algorithm>
#include "../figures.h"
#include "ofMain.h"

class SimulationEngine;


class Object_Info
{
public:
    Object_Info(std::shared_ptr<Figure> _obj, object_Type _type)
        : obj(_obj), type(_type)
    {
        switch (type)
        {
        case CIRCLE:   number = number_Of_Circles++; break;
        case IMG:      number = number_Of_Img++; break;
        case RECTANGLE:number = number_Of_Rects++; break;
        case TRIANGLE: number = number_Of_Triangles++; break;
        default:       number = -1;
        }
    }

    std::shared_ptr<Figure> getObject() const {
        return obj;
    }

    object_Type getType() const { return type; }
    int get_number() const { return number; }
    void change_state(bool _checked) { checked = _checked; }
    bool return_state() const { return checked; }
    void change_hover(bool _hover) { hover = _hover; }
    bool return_hover() const { return hover; }

private:
    std::shared_ptr<Figure> obj; 
    object_Type type;
    int number;

    static int number_Of_Circles;
    static int number_Of_Triangles;
    static int number_Of_Rects;
    static int number_Of_Img;

    bool checked = false;
    bool hover = false;
};

int Object_Info::number_Of_Circles = 0;
int Object_Info::number_Of_Triangles = 0;
int Object_Info::number_Of_Rects = 0;
int Object_Info::number_Of_Img = 0;


class ScrolledList
{
public:
    ScrolledList(int _x, int _y, int _width, int _height);

    ScrolledList() {  };

    void render_List();
    bool check_Hover(int mx, int my);
    void onClick();

    void unClick_list();

    void add_Object(std::shared_ptr<Figure> _object, object_Type _type)
    {
        objects.push_back(Object_Info(_object, _type));
    }

    void delete_Object(std::shared_ptr<Figure> _object)
    {
        for (int i = 0; i < objects.size(); i++)
        {
            if (objects[i].getObject() == _object)
            {
                objects[i] = objects[objects.size() - 1];
                objects.pop_back();
                break;
            }
        }
    }

    void latch_last_object();

    void load_font(std::string path);

    void change_Offset(int change_value);

    bool is_hovered() { return hover; };

    void set_onClick_Function(std::function<void(std::shared_ptr<Figure>)> func) {
        onClick_function = func;
    }
    void set_unClick_Function(std::function<void(std::shared_ptr<Figure>)> func) {
        unClick_function = func;
    }

    void clear_objects();

private:
    int x=0;
    int y=0;
    int width=0;
    int hight=0;
    bool hover = false;

    int hight_Of_tile = 30;
    int tiles_Offset = 0;
    int gap_size = 3;
    int frame_width = 3;

    ofTrueTypeFont font;

    ofRectangle tile_Rect;

    ofRectangle frame_Rect;
    ofColor frame_Color = ofColor(0, 0, 0);
    ofColor font_Color = ofColor(0, 0, 0);
    ofColor tile_Color = ofColor(140, 140, 130);
    ofColor hover_tile_Color = ofColor(170, 170, 170);

    std::vector<Object_Info> objects;

    std::function<void(std::shared_ptr<Figure>)> onClick_function;
    std::function<void(std::shared_ptr<Figure>)> unClick_function;

    std::string enum_to_String(object_Type type);
};