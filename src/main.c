#include "fdraw.h"
#include "init_lua.h"
#include <SDL3/SDL.h>
#include <stdio.h>

#define SDL_Panic(...)                                                         \
    {                                                                          \
        printf("SDL error: %s\n", SDL_GetError());                             \
        __VA_ARGS__;                                                           \
    }

static double lua_f(double x)
{
    lua_getglobal(L, "PL");
    if (!lua_istable(L, -1))
    {
        lua_pop(L, 1);
        return 0;
    }

    lua_getfield(L, -1, "f");
    if (!lua_isfunction(L, -1))
    {
        lua_pop(L, 2);
        return 0;
    }

    lua_pushnumber(L, x);
    if (lua_pcall(L, 1, 1, 0) != LUA_OK)
    {
        printf("Lua error: %s\n", lua_tostring(L, -1));
        lua_pop(L, 1);
        lua_pop(L, 1);
        return 0;
    }

    double result = lua_tonumber(L, -1);
    lua_pop(L, 2); // pop result and PL table
    return result;
}

int main(int argc, char **argv)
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
    if (!win)
        SDL_Panic({
            SDL_Quit();
            return 1;
        });
    if (!ren)
        SDL_Panic({
            SDL_DestroyWindow(win);
            SDL_Quit();
            return 1;
        });
    if (!SDL_RaiseWindow(win))
        printf("warning: could not raise window %s\n", SDL_GetError());

    const char *script_path = argc > 1 ? argv[1] : "./plotr.lua";
    if (!init_lua())
    {
        printf("error initializing lua\n");
        SDL_DestroyWindow(win);
        SDL_DestroyRenderer(ren);
        SDL_Quit();
        return 1;
    }

    // draw everything once and let the loop only handle events
    // TODO: make this be triggred on key event or lua change?
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderClear(ren);

    struct plotrr prr = load_plot_settings(ren, width, height, script_path);
    draw_full(&prr, lua_f);

    int running = 1;
    while (running)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_EVENT_QUIT:
                running = 0;
            case SDL_EVENT_KEY_DOWN:
                if (e.key.key == SDLK_R)
                {
                    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
                    SDL_RenderClear(ren);
                    prr = load_plot_settings(ren, width, height, script_path);
                    draw_full(&prr, lua_f);
                }
            }
        }

        SDL_Delay(16);
    }

    lua_destroy();
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
