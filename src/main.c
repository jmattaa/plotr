#include "fdraw.h"
#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>

#define SDL_Panic(...)                                                         \
    {                                                                          \
        printf("SDL error: %s\n", SDL_GetError());                             \
        __VA_ARGS__;                                                           \
    }

// TODO: make this in lua
static double f(double x) { return sin(x); }

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        SDL_Panic(return 1;);

    SDL_Window *win = NULL;
    SDL_Renderer *ren = NULL;

    const int width = 800, height = 800;
    if (!SDL_CreateWindowAndRenderer("Plotr", width, height, 0, &win, &ren))
        SDL_Panic({
            SDL_Quit();
            return 1;
        });
    SDL_RaiseWindow(win);

    // TODO: these should be defined in lua
    const double step_size = 0.01;
    const double xmin = -6.28, xmax = 6.28;
    const double ymin = -1, ymax = 1;

    // draw everything once and let the loop only handle events
    // TODO: make this be triggred on key event or lua change?
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderClear(ren);

    struct plotrr prr = {ren, xmin, xmax, ymin, ymax, step_size, width, height};
    SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);
    draw_axis(&prr);

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    draw_fn(&prr, f);
    SDL_RenderPresent(ren);

    int running = 1;
    while (running)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_EVENT_QUIT)
                running = 0;
        }

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
