// THIS CODE IS PARTIALLY FROM github.com/jmattaa/laser

#include "init_lua.h"
#include <stdio.h>
#include <string.h>

#define MAX_PATH_LEN 256

lua_State *L;

lua_State *init_lua(void)
{
    L = luaL_newstate();
    luaL_openlibs(L);

    return L;
}

void lua_load_script(const char *script_path)
{
    if (luaL_dofile(L, script_path) != LUA_OK)
    {
        printf("error loading Lua script: %s\n", lua_tostring(L, -1));
        lua_pop(L, 1);
    }
}

void lua_destroy(void)
{
    lua_settop(L, 0);
    lua_close(L);
}
