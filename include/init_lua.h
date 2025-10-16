// THIS CODE IS PARTIALLY FROM github.com/jmattaa/laser

#ifndef PLOTR_INIT_LUA_H
#define PLOTR_INIT_LUA_H

#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>

extern lua_State *L;

lua_State *init_lua();
void lua_load_script(const char *fn);
void lua_destroy(void);

#endif
