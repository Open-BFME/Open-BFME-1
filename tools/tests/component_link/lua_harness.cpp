/* Test driver for tools/component_link.py lua: EA's Lua 4.0.1 fork, the
   objects the census links, driven through its public headers; only the writer
   of compiled scripts below reads the library's own structures. argv[1] is a
   scratch directory for the file tests. Any symbol
   defined here that the component needs is a TEST DOUBLE and is listed in
   component_link.py's COMPONENTS["lua"]["doubles"]; the script reports each. */
#include <stdio.h>
#include <string.h>
extern "C" {
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
#include "luadebug.h"
#include "lobject.h"
#include "lopcodes.h"
#include "lundump.h"
}

/* TEST DOUBLE: luaB_print writes through the game's logger
   (retail ILT 0x0003EBAD -> 0x002E5090, game code outside the library).
   This one records what print() sends it. */
static char logged[1024];
extern "C" void Rva002E5090ScriptLogMessage(const char *message)
{
    if (strlen(logged) + strlen(message) < sizeof logged)
        strcat(logged, message);
}

/* TEST DOUBLE: liolib.c's function table names io_debug, which is the game's
   (LuaScriptEngine.cpp).  This only lets the library link; no check calls it. */
extern "C" int io_debug(lua_State *)
{
    return 0;
}

static int failures;

static void check(int ok, const char *what)
{
    printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok)
        failures++;
}

static double number(lua_State *L, const char *name)
{
    double value;
    lua_getglobal(L, name);
    value = lua_isnumber(L, -1) ? lua_tonumber(L, -1) : -12345.0;
    lua_pop(L, 1);
    return value;
}

static int string_is(lua_State *L, const char *name, const char *expected)
{
    int same;
    lua_getglobal(L, name);
    same = lua_isstring(L, -1) && strcmp(lua_tostring(L, -1), expected) == 0;
    lua_pop(L, 1);
    return same;
}

/* error() without the library's message on stderr */
static char last_error[512];
static int keep_error(lua_State *L)
{
    strncpy(last_error, lua_tostring(L, 1), sizeof last_error - 1);
    return 0;
}

static void run(lua_State *L, const char *chunk, const char *what)
{
    int rc = lua_dostring(L, chunk);
    char label[256];
    sprintf(label, rc ? "run: %s (lua_dostring -> %d, %.150s)" : "run: %s (lua_dostring -> %d)", what, rc, last_error);
    check(rc == 0, label);
}

/* The value of a Lua expression, as tostring() spells it. */
static void is(lua_State *L, const char *expression, const char *expected)
{
    char chunk[1024], label[1200];
    sprintf(chunk, "result = tostring(%s)", expression);
    int rc = lua_dostring(L, chunk);
    lua_getglobal(L, "result");
    const char *got = rc == 0 && lua_isstring(L, -1) ? lua_tostring(L, -1) : last_error;
    int same = strcmp(got, expected) == 0;
    sprintf(label, "%.500s = %.200s%s%.200s", expression, expected, same ? "" : ", got ", same ? "" : got);
    check(same, label);
    lua_pop(L, 1);
}

static void fails(lua_State *L, const char *chunk, int code, const char *message)
{
    char label[700];
    last_error[0] = '\0';
    int top = lua_gettop(L), rc = lua_dostring(L, chunk);
    sprintf(label, "%.200s: error %d with `%.100s'", chunk, code, message);
    if (rc != code || !strstr(last_error, message))
        sprintf(label + strlen(label), ", got %d `%.200s'", rc, last_error);
    check(rc == code && strstr(last_error, message) != 0 && lua_gettop(L) == top, label);
}

static void test_language(lua_State *L)
{
    is(L, "2 ^ 10", "1024");
    is(L, "-7 + 2 * (3 - 1)", "-3");
    is(L, "'a' .. 1 .. 'b'", "a1b");
    is(L, "'10' + 5", "15");
    is(L, "[[two\nlines]]", "two\nlines");
    is(L, "'\\65\\n'", "A\n");
    is(L, "0.1", "0.1");
    is(L, "1e300 * 10", "1e+301");
    is(L, "'abc' < 'abd'", "true");
    is(L, "2 >= 3", "false");
    is(L, "{} == {}", "false");
    is(L, "1 ~= '1'", "true");
    run(L, "function va(...) return arg.n, arg[1], arg[2] end a, b, c = va(7, 8)", "variable arguments");
    is(L, "a .. b .. c", "278");
    run(L, "a, b = 1, 2 a, b = b, a", "swap");
    is(L, "a .. b", "21");
    run(L, "s = '' for i = 10, 1, -3 do s = s .. i .. ',' end", "for downwards");
    is(L, "s", "10,7,4,1,");
    run(L, "s = 0 i = 0 while 1 do i = i + 1 if i > 5 then break end s = s + i end", "while and break");
    is(L, "s", "15");
    run(L, "i = 0 repeat i = i + 1 until i >= 4", "repeat");
    is(L, "i", "4");
    run(L, "s = 0 for k, v in {5, 6; x = 7} do s = s + v end", "for over a table");
    is(L, "s", "18");
    run(L, "o = {n = 3} function o:add(x) self.n = self.n + x return self end o:add(4):add(5)", "methods");
    is(L, "o.n", "12");
    run(L, "t = {1, 2, 3; a = 'x', ['b c'] = 'y'}", "table constructor");
    is(L, "getn(t) .. t.a .. t['b c']", "3xy");
    run(L, "t = {} for i = 1, 300 do t[i] = i end t2 = {} for i = 1, 2000 do t2['k' .. i] = i end", "large tables");
    is(L, "t[300] + t2.k1999", "2299");
    run(L, "function deep(n) if n == 0 then return 'end' end return deep(n - 1) end", "recursive function");
    is(L, "deep(60)", "end");
}

static void test_booleans(lua_State *L)
{
    is(L, "1 == 1", "true");
    is(L, "true", "true");
    is(L, "false", "false");
    /* Retail's OP_NOT stores the number 1 or 0 under the boolean tag, and the
       half of it that a boolean reads is 0 either way. In a condition the
       compiler turns `not' into a jump, and there it works. */
    is(L, "not nil", "false");
    is(L, "not 1", "false");
    run(L, "function choose(x) if not x then return 'not' end return 'yes' end", "not in a condition");
    is(L, "choose(nil) .. choose(false) .. choose(0) .. choose(true)", "notnotyesyes");
    is(L, "true == (1 == 1)", "true");
    is(L, "false == nil", "false");
    is(L, "true == 1", "false");
    is(L, "false or 'x'", "x");
    is(L, "true and 'y'", "y");
    is(L, "nil and 'y'", "false");
    is(L, "false and 'y'", "false");
    is(L, "nil or false", "false");
    is(L, "false < true", "true");
    is(L, "'is ' .. tostring(true)", "is true");
    fails(L, "t = {} t[true] = 1", LUA_ERRRUN, "table index is nil");
    run(L, "n = 0 while n < 3 do n = n + 1 end if not (n ~= 3) then n = 'ok' end", "boolean conditions");
    is(L, "n", "ok");

    lua_pushboolean(L, 1);
    lua_pushboolean(L, 0);
    lua_pushnil(L);
    lua_pushnumber(L, 0);
    lua_pushstring(L, "");
    check(lua_type(L, -5) == 6, "lua_pushboolean pushes tag 6");
    check(Rva00990210Lookup(L, -5) == 1 && Rva00990210Lookup(L, -4) == 0, "truth of true and false");
    check(Rva00990210Lookup(L, -3) == 0, "truth of nil");
    check(Rva00990210Lookup(L, -2) == 1 && Rva00990210Lookup(L, -1) == 1, "0 and the empty string are true");
    check(Rva00990210Lookup(L, 100) == 0, "truth beyond the stack is false");
    check(!lua_equal(L, -5, -4) && lua_lessthan(L, -4, -5), "lua_equal and lua_lessthan on booleans");
    lua_settop(L, 0);

    bfmeGoUPC(L, 1234);
    check(lua_istable(L, -1) && Rva00990030Lookup(L, -1) == 1234, "a table keeps the number that it was made with");
    lua_pushnumber(L, 5);
    check(Rva00990030Lookup(L, -1) == 0 && Rva00990030Lookup(L, 100) == 0, "other values have no such number");
    lua_settop(L, 0);
}

static int add_upvalue(lua_State *L)
{
    lua_pushnumber(L, lua_tonumber(L, 1) + lua_tonumber(L, -1));
    return 1;
}

static int two_results(lua_State *L)
{
    lua_pushstring(L, "first");
    lua_pushnumber(L, lua_gettop(L));
    return 2;
}

static int raise(lua_State *L)
{
    lua_error(L, "raised in C");
    return 0;
}

static int checked(lua_State *L)
{
    lua_pushnumber(L, luaL_check_number(L, 1) + luaL_opt_number(L, 2, 100));
    return 1;
}

static void test_c_interface(lua_State *L)
{
    size_t length;
    lua_settop(L, 0);
    lua_pushnumber(L, 1);
    lua_pushstring(L, "two");
    lua_pushlstring(L, "t\0e", 3);
    lua_pushnil(L);
    check(lua_gettop(L) == 4, "lua_gettop");
    check(lua_type(L, 1) == LUA_TNUMBER && lua_type(L, 2) == LUA_TSTRING && lua_type(L, 4) == LUA_TNIL
        && lua_type(L, 9) == LUA_TNONE, "lua_type");
    check(strcmp(lua_typename(L, LUA_TTABLE), "table") == 0 && strcmp(lua_typename(L, LUA_TNONE), "no value") == 0,
        "lua_typename");
    check(lua_strlen(L, 3) == 3 && memcmp(lua_tostring(L, 3), "t\0e", 4) == 0, "a string with a zero byte");
    check(luaL_check_lstr(L, 2, &length) && length == 3, "luaL_check_lstr gives the length");
    lua_pushvalue(L, 2);
    lua_insert(L, 1);
    check(lua_gettop(L) == 5 && strcmp(lua_tostring(L, 1), "two") == 0 && lua_tonumber(L, 2) == 1, "lua_insert");
    lua_remove(L, 2);
    check(lua_gettop(L) == 4 && strcmp(lua_tostring(L, 2), "two") == 0, "lua_remove");
    lua_settop(L, 6);
    check(lua_isnil(L, 5) && lua_isnil(L, 6), "lua_settop fills with nil");
    lua_settop(L, 0);

    lua_pushstring(L, "12.5");
    check(lua_isnumber(L, 1) && lua_tonumber(L, 1) == 12.5, "a numeric string is a number");
    lua_pushstring(L, "12x");
    check(!lua_isnumber(L, 2) && lua_tonumber(L, 2) == 0, "another string is none");
    lua_pushnumber(L, 12.5);
    check(lua_type(L, 1) == LUA_TNUMBER && lua_equal(L, 1, 3), "lua_isnumber made the string a number");
    lua_concat(L, 3);
    check(lua_gettop(L) == 1 && strcmp(lua_tostring(L, 1), "12.512x12.5") == 0, "lua_concat");
    lua_settop(L, 0);

    lua_pushnumber(L, 40);
    lua_pushcclosure(L, add_upvalue, 1);
    check(lua_iscfunction(L, 1) && lua_tocfunction(L, 1) == add_upvalue, "lua_pushcclosure");
    lua_setglobal(L, "add40");
    lua_register(L, "two_results", two_results);
    lua_register(L, "raise", raise);
    lua_register(L, "checked", checked);
    is(L, "add40(2)", "42");
    run(L, "p, q = two_results('x', 'y')", "two results from C");
    is(L, "p .. q", "first3");
    is(L, "checked(1) + checked(1, 2)", "104");
    fails(L, "raise()", LUA_ERRRUN, "raised in C");
    fails(L, "checked('x')", LUA_ERRRUN, "bad argument #1 to `checked'");

    lua_getglobal(L, "two_results");
    lua_pushstring(L, "x");
    check(lua_call(L, 1, LUA_MULTRET) == 0 && lua_gettop(L) == 2 && lua_tonumber(L, 2) == 2, "lua_call, all results");
    lua_settop(L, 0);
    lua_getglobal(L, "two_results");
    check(lua_call(L, 0, 3) == 0 && lua_gettop(L) == 3 && lua_isnil(L, 3), "lua_call, missing results are nil");
    lua_settop(L, 0);
    lua_getglobal(L, "raise");
    check(lua_call(L, 0, 0) == LUA_ERRRUN && lua_gettop(L) == 0, "lua_call returns the error and cleans the stack");

    bfmeGoUPC(L, 0);
    for (int i = 1; i <= 5; i++) {
        lua_pushnumber(L, i * i);
        lua_rawseti(L, 1, i);
    }
    lua_pushstring(L, "key");
    lua_pushstring(L, "value");
    lua_settable(L, 1);
    lua_rawgeti(L, 1, 4);
    lua_pushstring(L, "key");
    lua_gettable(L, 1);
    check(lua_tonumber(L, 2) == 16 && strcmp(lua_tostring(L, 3), "value") == 0, "table access from C");
    check(lua_getn(L, 1) == 5, "lua_getn");
    lua_settop(L, 1);
    int entries = 0;
    double sum = 0;
    lua_pushnil(L);
    while (lua_next(L, 1)) {
        entries++;
        if (lua_type(L, -1) == LUA_TNUMBER)
            sum += lua_tonumber(L, -1);
        lua_pop(L, 1);
    }
    check(entries == 6 && sum == 55 && lua_gettop(L) == 1, "lua_next visits every entry once");

    int reference = lua_ref(L, 1);
    lua_setgcthreshold(L, 0);
    check(lua_gettop(L) == 0 && lua_getref(L, reference) && lua_getn(L, 1) == 5, "a reference survives the collector");
    lua_unref(L, reference);
    lua_settop(L, 0);
    lua_pushnil(L);
    check(lua_ref(L, 1) == LUA_REFNIL && lua_gettop(L) == 0, "lua_ref of nil");

    int tag = lua_newtag(L), object = 7;
    lua_pushusertag(L, &object, tag);
    lua_pushusertag(L, &object, tag);
    check(lua_isuserdata(L, 1) && lua_tag(L, 1) == tag && lua_touserdata(L, 1) == &object, "userdata with a tag");
    check(lua_equal(L, 1, 2), "the same pointer and tag give the same userdata");
    void *block = lua_newuserdata(L, 64);
    memset(block, 0x5a, 64);
    check(lua_touserdata(L, 3) == block, "lua_newuserdata");
    lua_settop(L, 0);

    luaL_Buffer buffer;
    luaL_buffinit(L, &buffer);
    for (int k = 0; k < 3000; k++)
        luaL_putchar(&buffer, (char)('a' + k % 26));
    luaL_addstring(&buffer, "end");
    luaL_pushresult(&buffer);
    check(lua_strlen(L, -1) == 3003 && strcmp(lua_tostring(L, -1) + 2998, "ijend") == 0, "luaL_Buffer beyond its size");
    lua_settop(L, 0);

    check(lua_dobuffer(L, "buffered = 9", 12, "chunk") == 0 && number(L, "buffered") == 9, "lua_dobuffer");
    lua_State *other = lua_open(200);
    lua_baselibopen(other);
    check(lua_dostring(other, "x = 77") == 0 && number(other, "x") == 77 && number(L, "x") == 5.0,
        "two states do not share globals");
    lua_close(other);
}

static void test_libraries(lua_State *L)
{
    is(L, "strlower('MorDor')", "mordor");
    is(L, "strrep('ab', 3)", "ababab");
    is(L, "strsub('gandalf', -3)", "alf");
    is(L, "strbyte('A') .. strchar(66, 67)", "65BC");
    is(L, "format('%q', 'a\"b')", "\"a\\\"b\"");
    is(L, "format('%-5s|%05d|%x|%g', 'ab', 42, 255, 0.5)", "ab   |00042|ff|0.5");
    run(L, "b, e, k, v = strfind('name = frodo', '(%w+)%s*=%s*(%w+)')", "strfind with captures");
    is(L, "b .. ',' .. e .. ',' .. k .. ',' .. v", "1,12,name,frodo");
    is(L, "strfind('a.b', '.', 1, 1)", "2");
    is(L, "strfind('abc', 'x')", "nil");
    is(L, "strfind('x(a(b)c)y', '%b()')", "2");
    is(L, "gsub('one two', '(%w+) (%w+)', '%2 %1')", "two one");
    is(L, "gsub('abc', '(%w)', function(c) return strbyte(c) .. ' ' end)", "97 98 99 ");
    is(L, "gsub('aaa', 'a', 'b', 2)", "bba");
    is(L, "gsub('  trim  ', '^%s*(.-)%s*$', '%1')", "trim");
    fails(L, "strfind('a', '[a')", LUA_ERRRUN, "malformed pattern");

    is(L, "sin(90)", "1");
    is(L, "floor(cos(60) * 1000 + 0.5)", "500");
    is(L, "floor(-1.5) .. ceil(-1.5)", "-2-1");
    is(L, "max(3, 9, 4) .. min(3, 9, 4)", "93");
    is(L, "ldexp(3, 4)", "48");
    is(L, "frexp(48)", "0.75");
    is(L, "log10(1000) .. exp(0)", "31");
    is(L, "floor(deg(PI) + 0.5)", "180");
    is(L, "mod(-7, 3)", "-1");
    run(L, "randomseed(1) ok = 1 for i = 1, 500 do r = random(3, 6) if r < 3 or r > 6 or r ~= floor(r) then ok = 0 end end",
        "random");
    is(L, "ok", "1");

    run(L, "t = {5, 2, 8, 1} sort(t) s = '' foreachi(t, function(i, v) s = s .. v end)", "sort and foreachi");
    is(L, "s", "1258");
    /* sort_comp tests the result for nil only, so a comparison's false counts as true in retail. */
    run(L, "sort(t, function(a, b) if a > b then return 1 end end) tinsert(t, 9) tinsert(t, 1, 0) r = tremove(t) q = tremove(t, 1)",
        "sort with a function, tinsert, tremove");
    is(L, "t[1] .. t[4] .. r .. q .. getn(t)", "81904");
    run(L, "big = {} for i = 1, 500 do big[i] = mod(i * 7919, 1009) end sort(big) ok = 1 "
           "for i = 2, 500 do if big[i - 1] > big[i] then ok = 0 end end", "sort of 500 numbers");
    is(L, "ok", "1");
    fails(L, "sort({1, 'x', 2})", LUA_ERRRUN, "attempt to compare");
    is(L, "foreach({a = 1}, function(k, v) return k .. v end)", "a1");
    is(L, "tonumber('ff', 16) .. tonumber('777', 8) .. tostring(tonumber('zz', 10))", "255511nil");
    is(L, "type({}) .. type(print) .. type(nil) .. type('')", "tablefunctionnilstring");
    is(L, "next({})", "nil");
    is(L, "call(function(a, b) return a * b end, {6, 7})", "42");
    is(L, "call(error, {'x'}, 'x', nil)", "nil");
    is(L, "dostring('return 1 + 1')", "2");
    run(L, "setglobal('dyn', 3) rawset(globals(), 'raw', 4)", "setglobal and rawset");
    is(L, "getglobal('dyn') + rawget(globals(), 'raw')", "7");
    fails(L, "assert(nil, 'because')", LUA_ERRRUN, "assertion failed!  because");
}

static void test_tag_methods(lua_State *L)
{
    run(L, "vt = newtag() function vec(x) local v = {x = x} settag(v, vt) return v end "
           "settagmethod(vt, 'add', function(a, b) return vec(a.x + b.x) end) "
           "settagmethod(vt, 'unm', function(a) return vec(-a.x) end) "
           "settagmethod(vt, 'lt', function(a, b) return a.x < b.x end) "
           "settagmethod(vt, 'concat', function(a, b) return 'joined' end) "
           "settagmethod(vt, 'index', function(t, k) return 'no ' .. k end) "
           "settagmethod(vt, 'function', function(f, a) return a * 2 end) "
           "function x_of(v) return v.x end a = vec(3) b = vec(4)", "tag methods");
    is(L, "x_of(a + b)", "7");
    is(L, "x_of(-a)", "-3");
    is(L, "a < b", "true");
    is(L, "a >= b", "false");
    is(L, "a .. b", "joined");
    is(L, "a.missing", "no missing");
    is(L, "a(21)", "42");
    is(L, "tag(a) == vt", "true");
    run(L, "ct = newtag() copytagmethods(ct, vt) c = {x = 1} settag(c, ct)", "copytagmethods");
    is(L, "c.other", "no other");
    run(L, "st = newtag() settagmethod(st, 'settable', function(t, k, v) rawset(t, k, v * 10) end) "
           "s = {} settag(s, st) s.x = 5", "settable");
    is(L, "s.x", "50");
    run(L, "gt = newtag() settagmethod(gt, 'getglobal', function(name, old) return name .. '!' end) "
           "watched = {} settag(watched, gt)", "getglobal");
    is(L, "watched", "watched!");
    fails(L, "x = {} + 1", LUA_ERRRUN, "attempt to perform arithmetic");
    fails(L, "x = nil .. 'a'", LUA_ERRRUN, "attempt to concat");
    fails(L, "nothing()", LUA_ERRRUN, "attempt to call global `nothing'");
    fails(L, "x = nothing.field", LUA_ERRRUN, "attempt to index global `nothing'");
    fails(L, "x = {} < {}", LUA_ERRRUN, "attempt to compare two table values");
}

static int collected;
static int count_collected(lua_State *L)
{
    collected += lua_isuserdata(L, 1);
    return 0;
}

static void test_collector(lua_State *L)
{
    int tag = lua_newtag(L);
    lua_pushcfunction(L, count_collected);
    lua_settagmethod(L, tag, "gc");
    static char objects[50];
    for (int i = 0; i < 50; i++) {
        lua_pushusertag(L, &objects[i], tag);
        if (i < 10)
            lua_ref(L, 1);
        else
            lua_pop(L, 1);
    }
    lua_setgcthreshold(L, 0);
    check(collected == 40, "the collector calls gc for the 40 objects without a reference");
    int before = lua_getgccount(L);
    run(L, "keep = {} for i = 1, 20000 do keep[i] = {i} end", "20000 tables");
    int full = lua_getgccount(L);
    run(L, "keep = nil", "drop them");
    lua_setgcthreshold(L, 0);
    check(full > before + 500 && lua_getgccount(L) < before + 100, "their memory is free again");
}

static void test_errors(lua_State *L)
{
    fails(L, "x = = 1", LUA_ERRSYNTAX, "<expression> expected");
    fails(L, "if x then", LUA_ERRSYNTAX, "`end' expected");
    fails(L, "x = 'open", LUA_ERRSYNTAX, "unfinished string");
    fails(L, "x = 3..4", LUA_ERRSYNTAX, "ambiguous syntax");
    fails(L, "function f() local v = 1 return function() return v end end", LUA_ERRSYNTAX,
        "cannot access a variable in outer scope");
    fails(L, "for i = 'a', 2 do end", LUA_ERRRUN, "`for' initial value must be a number");
    fails(L, "function r() return 1 + r() end r()", LUA_ERRRUN, "stack overflow");
    fails(L, "error('boom')", LUA_ERRRUN, "boom");
    is(L, "1 + 1", "2");
}

static char hooked[256];
static int lines, calls, returns;
static void line_hook(lua_State *, lua_Debug *) { lines++; }
static void call_hook(lua_State *, lua_Debug *activation)
{
    if (strcmp(activation->event, "call") == 0)
        calls++;
    else
        returns++;
}

static int inspect(lua_State *L)
{
    lua_Debug activation;
    const char *name;
    if (!lua_getstack(L, 1, &activation) || !lua_getinfo(L, "nSlu", &activation))
        return 0;
    name = lua_getlocal(L, &activation, 1);
    sprintf(hooked, "%s %s %s line %d from %d, %s = %s", activation.namewhat, activation.name, activation.what,
        activation.currentline, activation.linedefined, name, lua_tostring(L, -1));
    lua_pushstring(L, "changed");
    lua_setlocal(L, &activation, 1);
    return 0;
}

static void test_debug(lua_State *L)
{
    lua_Debug none;
    lua_settop(L, 0);
    check(!lua_getstack(L, 0, &none), "no function is active outside a call");
    lua_register(L, "inspect", inspect);
    run(L, "function outer(first)\n  inspect()\n  return first\nend\nr = outer('value')", "lua_getinfo and lua_getlocal");
    check(strcmp(hooked, "global outer Lua line 2 from 1, first = value") == 0, hooked);
    is(L, "r", "changed");

    lua_setlinehook(L, line_hook);
    lua_setcallhook(L, call_hook);
    lua_dostring(L, "x1 = 1\nx2 = 2\nx3 = strlen('abc')");
    lua_setlinehook(L, 0);
    lua_setcallhook(L, 0);
    check(lines == 3, "the line hook sees three lines");
    check(calls >= 2 && calls == returns, "the call hook sees every call and its return");

    lua_dblibopen(L);
    run(L, "i = getinfo(strlen)", "getinfo of a C function");
    is(L, "i.what .. i.currentline", "C-1");
    run(L, "function g(a, b) local c = 3 return getlocal(1, 3) end n, v = g(1, 2)", "getlocal");
    is(L, "n .. v", "c3");
}

/* Lua 4.0's luac writes these files; the library only reads them. */
struct Writer
{
    char data[16384];
    int size;
    void block(const void *from, int length) { memcpy(data + size, from, length); size += length; }
    void byte(int value) { data[size++] = (char)value; }
    void integer(int value) { block(&value, 4); }
    void string(const TString *value)
    {
        integer(value ? (int)value->len + 1 : 0);
        if (value)
            block(value->str, (int)value->len + 1);
    }
    void function(const Proto *f)
    {
        int i;
        string(f->source);
        integer(f->lineDefined);
        integer(f->numparams);
        byte(f->is_vararg);
        integer(f->maxstacksize);
        integer(f->nlocvars);
        for (i = 0; i < f->nlocvars; i++) {
            string(f->locvars[i].varname);
            integer(f->locvars[i].startpc);
            integer(f->locvars[i].endpc);
        }
        integer(f->nlineinfo);
        block(f->lineinfo, f->nlineinfo * 4);
        integer(f->nkstr);
        for (i = 0; i < f->nkstr; i++)
            string(f->kstr[i]);
        integer(f->nknum);
        block(f->knum, f->nknum * sizeof(Number));
        integer(f->nkproto);
        for (i = 0; i < f->nkproto; i++)
            function(f->kproto[i]);
        integer(f->ncode);
        block(f->code, f->ncode * sizeof(Instruction));
    }
    void chunk(const Proto *f)
    {
        Number test = TEST_NUMBER;
        size = 0;
        byte(ID_CHUNK);
        block(SIGNATURE, 3);
        byte(VERSION);
        byte(luaU_endianess());
        byte(sizeof(int));
        byte(sizeof(size_t));
        byte(sizeof(Instruction));
        byte(SIZE_INSTRUCTION);
        byte(SIZE_OP);
        byte(SIZE_B);
        byte(sizeof(Number));
        block(&test, sizeof test);
        function(f);
    }
};

static void test_compiled_scripts(lua_State *L)
{
    static Writer writer;
    run(L, "function source() local f = function(n) return n * 2.5 end compiled = f(4) .. ' ' .. tostring(1 == 1) end",
        "a function to compile");
    lua_getglobal(L, "source");
    writer.chunk(((const Closure *)lua_topointer(L, -1))->f.l);
    lua_settop(L, 0);
    check(lua_dobuffer(L, writer.data, writer.size, "binary") == 0, "a compiled script runs");
    is(L, "compiled", "10 true");

    last_error[0] = '\0';
    check(lua_dobuffer(L, writer.data, writer.size - 5, "cut") != 0 && strstr(last_error, "unexpected end of file"),
        "a cut one is refused");
    writer.data[1] = 'X';
    check(lua_dobuffer(L, writer.data, writer.size, "bad") != 0 && strstr(last_error, "bad signature"),
        "a wrong signature is refused");
    writer.data[1] = 'L';
    writer.data[4] = 0x50;
    check(lua_dobuffer(L, writer.data, writer.size, "new") != 0 && strstr(last_error, "too new"),
        "a newer version is refused");
    writer.data[4] = VERSION;
    writer.data[6] = 8;
    check(lua_dobuffer(L, writer.data, writer.size, "sizes") != 0 && strstr(last_error, "virtual machine mismatch"),
        "other sizes are refused");
    lua_settop(L, 0);
}

static void test_files(lua_State *L, const char *directory)
{
    char path[600];
    sprintf(path, "%.500s/lua_test.tmp", directory);
    lua_pushstring(L, path);
    lua_setglobal(L, "path");
    run(L, "f = openfile(path, 'w') write(f, 'first line\\n', 42, ' word\\n', 'rest') closefile(f)", "write a file");
    run(L, "f = openfile(path, 'r') a = read(f) b = read(f, '*n') c = read(f, '*w') d = read(f, '*a') "
           "e = read(f, '*l') closefile(f)", "read it");
    is(L, "a", "first line");
    is(L, "b + 1", "43");
    is(L, "c", "word");
    is(L, "d", "\nrest");
    is(L, "e", "nil");
    run(L, "f = openfile(path, 'r') size = seek(f, 'end') seek(f, 'set', 6) a = read(f, 4) closefile(f)", "seek");
    is(L, "size .. a", "25line");
    run(L, "appendto(path) write('\\nmore') writeto() readfrom(path) s = '' "
           "while 1 do local l = read() if not l then break end s = s .. '[' .. l .. ']' end readfrom()",
        "appendto and readfrom");
    is(L, "s", "[first line][42 word][rest][more]");
    run(L, "h, m, n = openfile(path .. '.none', 'r')", "open a missing file");
    is(L, "tostring(h) .. m .. n", "nilgeneric I/O error-1");
    run(L, "writeto(path) write('loaded = 1 + 2') writeto() dofile(path)", "dofile");
    is(L, "loaded", "3");
    check(lua_dofile(L, "no such file.lua") == LUA_ERRFILE, "lua_dofile of a missing file");
    run(L, "remove(path .. '2') rename(path, path .. '2') g = openfile(path, 'r') h = openfile(path .. '2', 'r') "
           "closefile(h) remove(path .. '2') h = openfile(path .. '2', 'r')", "rename and remove");
    is(L, "tostring(g) .. tostring(h)", "nilnil");
    is(L, "type(clock()) .. strlen(date('%Y'))", "number4");
    is(L, "getenv('NO SUCH VARIABLE')", "nil");
}

int main(int argc, char **argv)
{
    setvbuf(stdout, 0, _IONBF, 0);
    lua_State *L = lua_open(0);
    check(L != 0, "lua_open");
    lua_baselibopen(L);
    lua_strlibopen(L);
    lua_mathlibopen(L);
    lua_iolibopen(L);

    run(L, "x = 1 + 2 * 3 - 8 / 4", "arithmetic");
    check(number(L, "x") == 5.0, "arithmetic result");

    run(L, "function fib(n) if n < 2 then return n end return fib(n - 1) + fib(n - 2) end r = fib(20)",
        "recursion");
    check(number(L, "r") == 6765.0, "fib(20) = 6765");

    run(L, "t = {} for i = 1, 100 do t[i] = i * i end s = 0 for i = 1, getn(t) do s = s + t[i] end",
        "tables and loops");
    check(number(L, "s") == 338350.0, "sum of squares 1..100");

    run(L, "function mk(a) return function(b) return %a + b end end add5 = mk(5) u = add5(10)", "upvalues");
    check(number(L, "u") == 15.0, "closure over an upvalue");

    run(L, "up = strupper('mordor') .. strlen('abc') g = gsub('hello world', 'o', '0') "
           "f = format('%5.2f|%d|%s', 3.14159, 42, 'x') sub = strsub('gandalf', 2, 4)",
        "string library");
    check(string_is(L, "up", "MORDOR3"), "strupper .. strlen");
    check(string_is(L, "g", "hell0 w0rld"), "gsub");
    check(string_is(L, "f", " 3.14|42|x"), "format");
    check(string_is(L, "sub", "and"), "strsub");

    run(L, "m = floor(sqrt(81)) + mod(10, 3) + abs(-2)", "math library");
    check(number(L, "m") == 12.0, "floor(sqrt(81)) + mod(10,3) + abs(-2)");

    /* EA's boolean: comparisons and the true/false keywords. */
    run(L, "if 1 == 1 then c = 1 else c = 2 end if 1 == 2 then d = 1 else d = 2 end "
           "if false then e = 1 else e = 2 end if true then h = 1 else h = 2 end "
           "if not false then k = 1 else k = 2 end",
        "EA boolean tag");
    check(number(L, "c") == 1.0 && number(L, "d") == 2.0, "comparison results branch correctly");
    check(number(L, "e") == 2.0 && number(L, "h") == 1.0 && number(L, "k") == 1.0, "true/false keywords");
    lua_getglobal(L, "d");
    lua_pop(L, 1);
    lua_dostring(L, "bt = (1 == 1)");
    lua_getglobal(L, "bt");
    check(lua_type(L, -1) == 6, "a comparison yields EA's boolean tag 6");
    lua_pop(L, 1);

    run(L, "print('ring', 1, nil)", "print");
    check(strcmp(logged, "ring\t1\tnil\n") == 0, "print sends tostring of each argument, tab-separated, to the logger");

    run(L, "n = 0 for i = 1, 20000 do local s = 'garbage' .. i n = n + strlen(s) end", "string churn");
    run(L, "collectgarbage()", "collectgarbage");
    check(number(L, "n") > 200000.0, "string churn result");

    check(lua_dostring(L, "x = = 1") != 0, "a syntax error is reported");
    check(lua_dostring(L, "error('boom')") != 0, "a runtime error is reported");
    check(number(L, "x") == 5.0, "state survives the errors");

    lua_register(L, "_ERRORMESSAGE", keep_error);
    test_language(L);
    test_booleans(L);
    test_c_interface(L);
    test_libraries(L);
    test_tag_methods(L);
    test_collector(L);
    test_errors(L);
    test_debug(L);
    test_compiled_scripts(L);
    test_files(L, argc > 1 ? argv[1] : ".");

    lua_close(L);
    printf("%s: %d failure(s)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}
