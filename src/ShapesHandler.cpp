#include "ShapesHandler.h"
#include "ofMain.h"

ShapesHandler::ShapesHandler(SimulationEngine& _engine, Lbm& _lbm)
	: engine(_engine), lbm(_lbm)
{

}

bool ShapesHandler::check_figure_click(int mx ,int my)
{
	for (size_t i = 0; i < engine.figures.size(); i++)
	{
		if (engine.figures[i]->check_mouse_colision(mx, my))
		{
			engine.enable_modify_mode();
			engine.change_shape_to_modify(engine.figures[i]);
			engine.enable_modify_mode_on_click();
			return true;
		}	
	}
	return false;
}

void ShapesHandler::create_On(int mx, int my, object_Type type)
{
	start_x = mx;
	start_y = my;
	engine.change_pause_state(true);
	display_shape = true;

	if (type == RECTANGLE)
		tempShape = std::make_shared<Rect>();
	else if (type == CIRCLE)
		tempShape = std::make_shared<Circle>();
	else if (type == TRIANGLE)
		tempShape = std::make_shared<Triangle>();

	tempShape->set_pos(mx, my);
}

void ShapesHandler::creating(int mx, int my)
{
	if (!tempShape) return;

	tempShape->change_Size(mx - start_x, my - start_y);
}

void ShapesHandler::create_Off(int mx, int my, object_Type type)
{
	display_shape = false;
	engine.change_pause_state(false);

	if (!tempShape) return;

	engine.add_figure(tempShape);

	update_lattice();

	list_ptr->add_Object(tempShape, tempShape->get_type());
	list_ptr->latch_last_object();

}

void ShapesHandler::move_On(int mx, int my)
{
	display_shape = true;
	start_x = mx;
	start_y = my;
	engine.change_pause_state(true);
	if (!engine.get_modified_shape()) 
		return;

	if (engine.get_modified_shape()->get_type() == RECTANGLE)
		tempShape = std::make_shared<Rect>();
	else if (engine.get_modified_shape()->get_type() == CIRCLE)
		tempShape = std::make_shared<Circle>();
	else if (engine.get_modified_shape()->get_type() == TRIANGLE)
		tempShape = std::make_shared<Triangle>();
	else if (engine.get_modified_shape()->get_type() == IMG)
		tempShape = std::make_shared<Image>();

	tempShape->move_values(engine.get_modified_shape());
	start_shape_x = tempShape->get_pos().first;
	start_shape_y = tempShape->get_pos().second;
}

void ShapesHandler::moving(int mx, int my)
{
	if (!tempShape) return;
	if (!engine.get_modified_shape()) return;

	tempShape->set_pos(start_shape_x + mx - start_x, start_shape_y + my - start_y);
	tempShape->change_Size(tempShape->get_vec().first, tempShape->get_vec().second);
}

void ShapesHandler::move_Off(int mx, int my)
{
	display_shape = false;
	if (!engine.get_modified_shape()) return;

	engine.change_pause_state(false);

	engine.get_modified_shape()->delete_from_lbm(lbm);

	engine.get_modified_shape()->move_values(tempShape);
	update_lattice();

	if (!display_shape_on_click)
		tempShape = nullptr;
}

void ShapesHandler::resize_On(int mx, int my)
{

	if (engine.get_modified_shape()->get_type() == RECTANGLE)
		tempShape = std::make_shared<Rect>();
	else if (engine.get_modified_shape()->get_type() == CIRCLE)
		tempShape = std::make_shared<Circle>();
	else if (engine.get_modified_shape()->get_type() == TRIANGLE)
		tempShape = std::make_shared<Triangle>();
	else if (engine.get_modified_shape()->get_type() == IMG)
		return;

	tempShape->move_values(engine.get_modified_shape());

	start_shape_x = tempShape->get_pos().first;
	start_shape_y = tempShape->get_pos().second;

	display_shape = true;
	engine.change_pause_state(true);
}


void ShapesHandler::resizing(int mx, int my)
{
	if (engine.get_modified_shape()->get_type() == IMG)
	{
		return;
	}

	tempShape->change_Size((mx - start_shape_x), my - start_shape_y);


}

void ShapesHandler::resize_Off(int mx, int my)
{
	if (engine.get_modified_shape()->get_type() == IMG)
	{
			return;
	}

	display_shape = false;
	engine.change_pause_state(false);

	engine.get_modified_shape()->delete_from_lbm(lbm);
	engine.get_modified_shape()->move_values(tempShape);
	
	update_lattice();

	if (!display_shape_on_click)
		tempShape = nullptr;
}

void ShapesHandler::update_lattice()
{
	for (int i = 0; i < engine.figures.size(); i++)
	{
		engine.figures[i]->add_to_lbm(lbm);
	}
}

void ShapesHandler::set_shape_to_render()
{
	if (engine.get_modified_shape()->get_type() == RECTANGLE)
	{
		tempShape = make_shared<Rect>();
		tempShape->move_values(engine.get_modified_shape());
	}
	else if (engine.get_modified_shape()->get_type() == CIRCLE)
	{
		tempShape = make_shared<Circle>();
		tempShape->move_values(engine.get_modified_shape());
	}
	else if (engine.get_modified_shape()->get_type() == IMG)
	{
		tempShape = make_shared<Image>();
		tempShape->move_values(engine.get_modified_shape());
		std::dynamic_pointer_cast<Image>(tempShape)->load_file();
	}
	else if (engine.get_modified_shape()->get_type() == TRIANGLE)
	{
		tempShape = make_shared<Triangle>();
		tempShape->move_values(engine.get_modified_shape());
	}
}

void ShapesHandler::render(object_Type type)
{
	tempShape->render();
}