#pragma once
#ifndef SIMULATIONENGINE_H
#define SIMULATIONENGINE_H

#include "GUI_Elements/ScrolledList.h"
#include <vector>
#include "figures.h"
#include <memory>


class SimulationEngine
	{
	public:
		SimulationEngine();

		void change_pause_state(bool new_val) { pause = new_val; };
		void change_dt(double multiplier) { dt *= multiplier; };

		void enable_creating_mode() { creating_mode = true; };
		void disable_creating_mode() { creating_mode = false; };
		bool get_creating_state() { return creating_mode; };

		void enable_modify_mode() { modify_mode = true; };
		void disable_modify_mode() { modify_mode = false; };
		bool get_modify_state() { return modify_mode; };

		void enable_modify_mode_on_click() { modifing_on_click = true; };
		void disable_modify_mode_on_click() { modifing_on_click = false; };
		bool get_modify_state_on_click() { return modifing_on_click; };

		void change_shape(object_Type type) { shape_to_add = type; };
		object_Type get_shape() { return shape_to_add; };

		void change_shape_to_modify(std::shared_ptr<Figure> _figure) { modified_shape = _figure; };
		std::shared_ptr<Figure> get_modified_shape() { return modified_shape; };

		void add_figure(std::shared_ptr<Figure> figure);

		void delete_figure();

		void clear_figures();

		static constexpr int PC = 2;
		static constexpr int LX = 600;
		static constexpr int LY = 200;
		static constexpr int L0 = LY;

		float mnoznik_alpha;
		int npar;
		int mode;
		double probrand_part;

		double min_velocity;
		double max_velocity;

		static const int W = LX / L0;		
		static const int H = LY / L0;


		int F[LX][LY];
		float U[LX][LY];
		float R[LX][LY];
		float V[LX][LY];
		float df[2][LX][LY][9];
		float w[9] = { 4.0 / 9.0, 1.0 / 9.0, 1.0 / 9.0, 1.0 / 9.0, 1.0 / 9.0, 1.0 / 36.0, 1.0 / 36.0, 1.0 / 36.0, 1.0 / 36.0 };
		float omega;
		float fx;

		const int window_multiplier = 3;


		std::vector<std::shared_ptr<Figure>> figures;

		int pause = 0;
		float dt = 1.0;

		object_Type shape_to_add = object_Type::NONE;

	private:
		std::shared_ptr<Figure> modified_shape = nullptr;
		bool creating_mode = false;
		bool modify_mode = false;
		bool modifing_on_click = false;
};


#endif