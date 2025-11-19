#include "SimulationEngine.h"

SimulationEngine::SimulationEngine()
{
    npar = 1536 * 6;
    mnoznik_alpha = 0.0f;
    mode = 1;
    omega = 1.0f;
    fx = 0.0f;
    min_velocity = 0;
    max_velocity = 0.00000000001;
    probrand_part = 0.0;
    min_velocity = 0.0;
    max_velocity = 0.0;



    memset(F, 0, sizeof(F));
    memset(U, 0, sizeof(U));
    memset(R, 0, sizeof(R));
    memset(V, 0, sizeof(V));
    memset(df, 0, sizeof(df));  
}

void SimulationEngine::delete_figure()
{
    for (int i = 0; i < figures.size(); i++)
    {
        if (figures[i] == modified_shape)
        {
            figures[i] = figures[figures.size() - 1];
            figures.pop_back();
            break;
        }
    }
}

void SimulationEngine::clear_figures()
{
    figures.clear();
}

void SimulationEngine::add_figure(std::shared_ptr<Figure> figure) {
    figures.push_back(figure);
}
