#pragma once
#include "SimulationEngine.h"
#include "figures.h"
#include "Lbm.h"
#include "GUI_Elements/ScrolledList.h"

class ShapesHandler
{
public:
	ShapesHandler(SimulationEngine& _engine, Lbm& _lbm);
	void create_On(int mx,int my, object_Type type);

	void creating(int mx, int my);

	void create_Off(int mx, int my, object_Type type);

	void move_On(int mx, int my);

	void moving(int mx, int my);

	void move_Off(int mx, int my);

	void resize_On(int mx, int my);

	void resizing(int mx, int my);

	void resize_Off(int mx, int my);

	void change_display_state(bool _val) { display_shape_on_click = _val; };

	void reset_tempShape() { display_shape = false; tempShape = nullptr;};

	void render(object_Type type);

	void set_shape_to_render();

	bool get_display() { return display_shape || display_shape_on_click; };

	void set_list(ScrolledList& _list) { list_ptr = &_list; };

	bool check_figure_click(int mx, int my);

	void update_lattice();

	ScrolledList* list_ptr = nullptr;

private:
	SimulationEngine& engine;
	Lbm& lbm;
	
	std::shared_ptr<Figure> tempShape;
	object_Type currentType = NONE;


	int start_x;
	int start_y;
	int start_shape_x;
	int start_shape_y;


	bool display_shape = false;
	bool display_shape_on_click = false;

};

