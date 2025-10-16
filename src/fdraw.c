#include "fdraw.h"
#include "init_lua.h"

void draw_axis(struct plotrr *prr)
{
    int xAxis = (int)((prr->ymax) / (prr->ymax - prr->ymin) * prr->height);
    int yAxis = (int)((0 - prr->xmin) / (prr->xmax - prr->xmin) * prr->width);
    SDL_RenderLine(prr->ren, 0, xAxis, prr->width, xAxis);
    SDL_RenderLine(prr->ren, yAxis, 0, yAxis, prr->height);
}

void draw_fn(struct plotrr *prr, double(f)(double))
{
    int px = 0; // simplify the calculation done for cx

    double y = f(prr->xmin);
    int py =
        (int)((1 - (y - prr->ymin) / (prr->ymax - prr->ymin)) * prr->height);

    for (double x = prr->xmin + prr->step_size; x <= prr->xmax;
         x += prr->step_size)
    {
        double y = f(x);

        if (y < prr->ymin || y > prr->ymax)
            continue;

        int cx = (int)((x - prr->xmin) / (prr->xmax - prr->xmin) * prr->width);
        int cy = (int)((1 - (y - prr->ymin) / (prr->ymax - prr->ymin)) *
                       prr->height);
        SDL_RenderLine(prr->ren, px, py, cx, cy);

        px = cx;
        py = cy;
    }
}

void draw_full(struct plotrr *prr, double(f)(double))
{
    SDL_SetRenderDrawColor(prr->ren, 200, 200, 200, 255);
    draw_axis(prr);

    SDL_SetRenderDrawColor(prr->ren, 0, 0, 0, 255);
    draw_fn(prr, f);
    SDL_RenderPresent(prr->ren);
}

struct plotrr load_plot_settings(SDL_Renderer *ren, int width, int height,
                                 const char *script_path)
{
    // clear previous state if needed
    lua_load_script("default_plotr.lua");
    lua_load_script(script_path);

    lua_getglobal(L, "PL");
    if (!lua_istable(L, -1))
    {
        printf("warning: PL is not a table\n");
        lua_pop(L, 1);
        return (struct plotrr){ren, -6.28, 6.28,  -2,
                               2,   0.1,   width, height}; // defaults
    }

    int pl_index = lua_gettop(L);
    lua_getfield(L, pl_index, "xmin");
    double xmin = lua_tonumber(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, pl_index, "xmax");
    double xmax = lua_tonumber(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, pl_index, "ymin");
    double ymin = lua_tonumber(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, pl_index, "ymax");
    double ymax = lua_tonumber(L, -1);
    lua_pop(L, 1);
    lua_getfield(L, pl_index, "step");
    double step = lua_tonumber(L, -1);
    lua_pop(L, 1);
    lua_pop(L, 1); // pop table

    printf("Reloaded Lua: xmin=%.2f xmax=%.2f ymin=%.2f ymax=%.2f step=%.3f\n",
           xmin, xmax, ymin, ymax, step);

    return (struct plotrr){ren, xmin, xmax, ymin, ymax, step, width, height};
}
