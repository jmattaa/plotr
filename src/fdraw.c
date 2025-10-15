#include "fdraw.h"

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
