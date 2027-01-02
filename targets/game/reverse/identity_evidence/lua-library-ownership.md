# Which Lua functions are the library's and which are the game's

| RVA | Name | File | Was in |
|---|---|---|---|
| 0x002E5090 | `_Rva002E5090ScriptLogMessage` | ScriptEngine/LuaScriptEngine.cpp | Rva002E5090ScriptLogMessage.cpp |
| 0x00990030 | `_Rva00990030Lookup` | Lua/lapi.c | Common/Rva00990030RecordLookup.cpp |
| 0x00990210 | `_Rva00990210Lookup` | Lua/lapi.c | Common/Rva00990210RecordLookup.cpp |
| 0x009903E0 | `_lua_pushboolean` | Lua/lapi.c | Common/BfmeConv1039.cpp, as `?bfmeGo1039E@@YAXPAUBfmeQ1039@@H@Z` |
| 0x00993330 | `_io_open` | Lua/liolib.c | Common/BfmeConv1373.cpp, as `?bfmeOpenVIF@@YAHPAUBfmeLuaVHR@@@Z` |
| 0x009945A0 | `_luaB_print` | Lua/lbaselib.c | Lua/luaB_print.cpp |
| 0x00997C60 | `_Rva00997C60Truth` | Lua/lvm.c | Lua/Rva00997C60Truthy.cpp, as `?truthy@Rva00997C60Value@@QBEHXZ` |

Established from BFME 1:

- Logger: worldbuilder.exe has it at 0x003B90CA. LuaScriptEngine.cpp's 109 assertion path uses run from 0x003B694E to
  0x003BFFFE with no other .cpp path between them. In retail it lies behind that file's first path use (0x002E2AC7) and
  before its last one (0x002E61E0). C linkage: Lua's print() calls it, and lbaselib.c is C.
- print(): retail's base function table (0x00D40398) points to 0x009945A0, which lies between lbaselib.c's
  luaB__ERRORMESSAGE and luaB_tonumber. WorldBuilder's (0x00A1DB28) also lies before its tonumber, and calls the logger
  three times.
- io_open: the `openfile` entry of retail's io table (0x00D40068) points to 0x00993330, and liolib.c's io_open, which was
  there already, compiles to its bytes. It lies between file_collect and io_fromto, as in upstream.
- 0x00990030 lies between lua_isnumber and lua_isstring, 0x00990210 between lua_tonumber and lua_tostring, 0x009903E0
  between lua_pushnil and lua_pushnumber: all lapi.c. Written with lapi.c's own luaA_indexAcceptable and api_incr_top,
  they compile to retail's bytes. C linkage follows from the file.

- 0x00997C60 lies between lvm.c's adjust_varargs and luaV_execute. As a static inline function there, called by
  luaV_execute's OP_NOT and its four conditional jumps, it compiles to retail's 25 bytes, and luaV_execute keeps its 3124
  without the _WriteBarrier and the volatile read that it needed before. The argument is in ecx because the compiler
  chooses that for a static function: it is no C++ member. Nothing in retail calls the copy.
- Upstream's lua_newtable is not in retail: bfmeGoUPC (0x00990780) is in its place, and nothing used ours.

Not established: EA's names of the logger, of the three lapi.c functions, of 0x00997C60 and of io_debug. Lua's functions have no thunks
that the thunk table could test. `lua_pushboolean` is Lua 5.0's name and was the project's pin already; the old row's
bfmeGo1039E was a placeholder. The thunk table contradicts io_debug as an external name at 0x002E55A0 (known debt).

Donor: open-bfme-2 e2e999599 has the boolean push in lapi.c (identity_evidence/00747540-lua-push-boolean.md), and
BFME2-Rebuild d4b755ce6 has both boolean functions there and the shared truth test in lvm.c. Their addresses and names were not taken over.
