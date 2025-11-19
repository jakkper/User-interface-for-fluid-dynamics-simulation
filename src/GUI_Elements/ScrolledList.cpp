#include "ScrolledList.h"

ScrolledList::ScrolledList(int _x, int _y, int _width, int _hight)
    : x(_x), y(_y), width(_width), hight(_hight)
{
    frame_Rect.x = _x;
    frame_Rect.y = _y;
    frame_Rect.width = _width;
    frame_Rect.height = _hight;

    tile_Rect.width = _width - (3 * 2);
    tile_Rect.height = hight_Of_tile;
    tile_Rect.x = _x + frame_width;

}

void ScrolledList::clear_objects()
{
    objects.clear();
}

void ScrolledList::onClick()
{
    int start_index = static_cast<int>(tiles_Offset / hight_Of_tile);
    int end_index = start_index + static_cast<int>(frame_Rect.height / hight_Of_tile) + 1;



    for (int i=0; i < objects.size(); i++) {

        if (objects[i].return_hover() && (!objects[i].return_state()))
        {
            objects[i].change_state(true);
            onClick_function(objects[i].getObject());
        }
        else if (objects[i].return_hover() && (objects[i].return_state()))
        {
            objects[i].change_state(false);
            unClick_function(nullptr);
        }
    }
}

void ScrolledList::latch_last_object()
{
    objects[objects.size()-1].change_state(true);
    onClick_function(objects[objects.size()-1].getObject());
}

void ScrolledList::load_font(std::string path) {
    font.load(path, 15);
}

void ScrolledList::render_List()
{
    ofNoFill();
    ofSetColor(frame_Color);
    ofSetLineWidth(frame_width);
    ofDrawRectangle(frame_Rect);
    ofFill();

    int start_index = static_cast<int>(tiles_Offset / hight_Of_tile);
    int end_index = start_index + static_cast<int>(frame_Rect.height / hight_Of_tile) + 1;
 
    glEnable(GL_SCISSOR_TEST);

    glScissor((frame_Rect.x+frame_width), ofGetHeight() - frame_Rect.y -frame_width- (frame_Rect.height-(2* frame_width)), (frame_Rect.width - (2 * frame_width)), (frame_Rect.height - (2 * frame_width)));

    for (int i = start_index; i < std::min(end_index, static_cast<int>(objects.size())); i++) {

        tile_Rect.y = y - tiles_Offset + (i * (hight_Of_tile + gap_size)) + gap_size;

        if (objects[i].return_hover() || objects[i].return_state())
            ofSetColor(hover_tile_Color);
        else
            ofSetColor(tile_Color);

        ofDrawRectangle(tile_Rect);

        ofSetColor(font_Color);
        font.drawString(enum_to_String(objects[i].getType()) + " " + std::to_string(objects[i].get_number()), x + 13, (y - tiles_Offset + ((i + 1) * (hight_Of_tile + gap_size)) - 8));
    }

    glDisable(GL_SCISSOR_TEST);

}

void ScrolledList::change_Offset(int change_value)
{
    if (((objects.size() * (hight_Of_tile + gap_size)) + gap_size) > frame_Rect.height)
    {
        tiles_Offset += (change_value * 5);
        if (tiles_Offset < 0)
            tiles_Offset = 0;

        int max_offset = ((objects.size() * (hight_Of_tile + gap_size)) + gap_size) - frame_Rect.height;

        if (tiles_Offset > max_offset)
            tiles_Offset = max_offset;
    }
    else
    {
        tiles_Offset = 0;
    }


}

bool ScrolledList::check_Hover(int mx, int my)
{

    if (frame_Rect.inside(mx, my))
    {
        hover = true;

        int start_index = static_cast<int>(tiles_Offset / hight_Of_tile);
        int end_index = start_index + static_cast<int>(frame_Rect.height / hight_Of_tile) + 1;

        for (int i = start_index; i < std::min(end_index, static_cast<int>(objects.size())); i++) {

            tile_Rect.y = y - tiles_Offset + (i * (hight_Of_tile + gap_size)) + gap_size;

            if (tile_Rect.inside(mx, my))
            {
                objects[i].change_hover(true);
            }
            else
            {
                objects[i].change_hover(false);
            }
        }


    }
    else
    {
        hover = false;

        for (int i = 0; i < objects.size(); i++) {
            objects[i].change_hover(false);
        }
    }
    return hover;
}

std::string ScrolledList::enum_to_String(object_Type type) {

    switch (type) {
    case CIRCLE: return "CIRCLE";
    case RECTANGLE: return "RECTANGLE";
    case TRIANGLE: return "TRIANGLE";
    case IMG: return "IMG";
    default: return "UNKNOWN";
    }
}

void ScrolledList::unClick_list()
{
    for (int i = 0; i < objects.size(); i++) {
        objects[i].change_state(false);
    }
}
