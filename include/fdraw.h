#ifndef PLOTR_FDRAW_H
#define PLOTR_FDRAW_H

#include <SDL3/SDL.h>

struct plotrr
{
    SDL_Renderer *ren;
    double xmin;
    double xmax;
    double ymin;
    double ymax;
    double step_size;
    int width;
    int height;
};

void draw_axis(struct plotrr *prr);
void draw_fn(struct plotrr *prr, double(f)(double));
void draw_full(struct plotrr *prr, double(f)(double));
struct plotrr load_plot_settings(SDL_Renderer *ren, int width, int height,
                                 const char *script_path);

#endif
