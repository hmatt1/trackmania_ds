/*
** $Id: lmathlib.c,v 1.56 2003/03/11 12:30:37 roberto Exp $
** Standard mathematical library
** See Copyright Notice in lua.h
*/

/*
** TM: the game's version. lua_Number is an int holding fx32 (tm_prefix.h), so the
** library is rewritten on the NitroSDK fixed-point helpers and keeps only abs, sin,
** cos, mod, sqrt, deg and rad. PI is cut to an int before it is made fx32, so math.pi
** is exactly 3.0, and sin and cos repeat every 6.0. There is no __pow.
*/


#include <stdlib.h>
#include <math.h>

#define lmathlib_c

#include "lua.h"

#include "lauxlib.h"
#include "lualib.h"


#undef PI
#define PI (3.14159265358979323846)

/* TM: the NitroSDK fixed-point helpers (nitro/fx/fx.h, fx_cp.h, fx_trig.h). FX_Mod and
   FX_MulInline are inline functions there, and must be here: the ROM evaluates their
   arguments right to left, as CodeWarrior does for an inline call. */
int FX_Div(int numer, int denom);
int FX_Inv(int denom);
int FX_Sqrt(int x);
int FX_ModS32(int a, int b);
extern const short FX_SinCosTable_[];
static inline int FX_MulInline(int v1, int v2) { return (int)(((long long)(v1) * v2 + 0x800LL) >> 12); }
static inline int FX_Mod(int numer, int denom) { return FX_ModS32(numer, denom); }
#define FX_SinIdx(idx) (FX_SinCosTable_[((idx) >> 4) << 1])
#define FX_CosIdx(idx) (FX_SinCosTable_[(((idx) >> 4) << 1) + 1])

/* TM: fx32 of an int */
#define l_fx32(x) ((lua_Number)(x) << 12)

/* TM: a whole turn, 2*PI, with PI cut to 3 */
#define TWO_PI (2 * l_fx32(PI))

/* TM: set by luaopen_math (names ours). In this order: the compiler emits them in reverse,
   and the ROM has deg_per_rad first. */
static lua_Number rad_per_deg;
static lua_Number deg_per_rad;


static int math_abs (lua_State *L) {
  lua_Number n = luaL_checknumber(L, 1);  /* TM */
  if (n < 0) n = -n;
  lua_pushnumber(L, n);
  return 1;
}

/* TM: as in the ROM, a negative angle gives a negative index (FX_ModS32 keeps the sign
   of the angle, and nothing masks it), so sin and cos then read before FX_SinCosTable_.
   Keep it: a u16 cast or a check here changes the code and breaks the match. */
static int math_sin (lua_State *L) {
  lua_Number a = FX_ModS32(luaL_checknumber(L, 1), TWO_PI);  /* TM */
  lua_pushnumber(L, FX_SinIdx((a << 16) / TWO_PI));
  return 1;
}

static int math_cos (lua_State *L) {
  lua_Number a = FX_ModS32(luaL_checknumber(L, 1), TWO_PI);  /* TM */
  lua_pushnumber(L, FX_CosIdx((a << 16) / TWO_PI));
  return 1;
}

static int math_mod (lua_State *L) {
  lua_pushnumber(L, FX_Mod(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));  /* TM */
  return 1;
}

static int math_sqrt (lua_State *L) {
  lua_pushnumber(L, FX_Sqrt(luaL_checknumber(L, 1)));  /* TM */
  return 1;
}

static int math_deg (lua_State *L) {
  lua_pushnumber(L, FX_MulInline(luaL_checknumber(L, 1), deg_per_rad));  /* TM */
  return 1;
}

static int math_rad (lua_State *L) {
  lua_pushnumber(L, FX_MulInline(luaL_checknumber(L, 1), rad_per_deg));  /* TM */
  return 1;
}


static const luaL_reg mathlib[] = {
  {"abs",   math_abs},
  {"sin",   math_sin},
  {"cos",   math_cos},
  {"mod",   math_mod},
  {"sqrt",  math_sqrt},
  {"deg",   math_deg},
  {"rad",   math_rad},
  {NULL, NULL}
};


/*
** Open math library
*/
LUALIB_API int luaopen_math (lua_State *L) {
  luaL_openlib(L, LUA_MATHLIBNAME, mathlib, 0);
  lua_pushliteral(L, "pi");
  lua_pushnumber(L, l_fx32(PI));  /* TM */
  lua_settable(L, -3);
  rad_per_deg = FX_Div(l_fx32(PI), l_fx32(180));  /* TM */
  deg_per_rad = FX_Inv(rad_per_deg);
  return 1;
}

