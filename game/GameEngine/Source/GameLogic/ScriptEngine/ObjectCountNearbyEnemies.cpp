// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
// Retail RVA 0x002E8130, 449 bytes. The Lua registration at 0x002EC990
// binds ILT 0x0003D1FE to this callback as ObjectCountNearbyEnemies.

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"

// Two names this unit references had no body. Both are bound to the code retail
// actually reaches, measured from this row's own bytes (callees.py 0x002E8130):
//
//   ?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HMHHH@Z is this
//   file's own typing of the wide forwarder. Retail's call at 0x002E8130 goes to
//   0x009F2960, whose rowed name is the HHHHH spelling (57 B, matched,
//   BfmeWideResultForward.cpp) -- so the second slot is an Int in retail, not the
//   Float this TU declared.
//   ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ is the vtable slot at
//   ??_7PartitionFilterRelationship@@6B@ (0x01085DC0) slot [2] = 0x004034DB =
//   ?j_000034db (target 0x001DC910), which is exactly the rowed non-virtual
//   ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (78 B) -- the same body
//   under its non-virtual spelling.
#pragma comment(linker, "/alternatename:?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HMHHH@Z=?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HHHHH@Z")

struct lua_State;
extern "C" int lua_type(lua_State *, int);
extern "C" double lua_tonumber(lua_State *, int);
extern "C" void lua_pushnil(lua_State *);
extern "C" void lua_pushnumber(lua_State *, double);
extern "C" unsigned Rva00990030Lookup(lua_State *, int);

class Object { public: unsigned char m_pad00[0x38]; Coord3D m_position; };
class GameLogic { public: Object *findObjectByID(int); };
extern GameLogic *TheGameLogic;

void j_000034db();		// ILT onto the rowed ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (0x001DC910)

class PartitionFilter {
public:
  PartitionFilter() : m_next(0) {}
  virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
  PartitionFilter *link(PartitionFilter *next);
  PartitionFilter *m_next;
};
class Rva0025ED50ObjectFilter : public PartitionFilter {
public:
  explicit Rva0025ED50ObjectFilter(Object *object) : m_object(object) {}
  virtual ~Rva0025ED50ObjectFilter() {}
  virtual bool Allow(const Object &) const;
  Object *m_object;
};
class Rva0025ED50RootFilter : public PartitionFilter {
public:
  Rva0025ED50RootFilter() {}
  virtual ~Rva0025ED50RootFilter() {}
  virtual bool Allow(const Object &) const;
};
class PartitionFilterRelationship : public PartitionFilter {
public:
  PartitionFilterRelationship(Object *object, Int flags, Bool match)
      : m_object(object), m_flags(flags), m_match(match) {}
  virtual ~PartitionFilterRelationship() {}
  virtual bool Allow(const Object &) const;
  // vtable ??_7PartitionFilterRelationship@@6B@ (0x01085DC0) slot [2] is
  // 0x004034DB = ?j_000034db, the thunk onto the rowed non-virtual
  // ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (78 B, 0x001DC910).
  // The virtual spelling has no ledger row, so an /alternatename here is
  // unjudgeable; forward into the pinned thunk instead.
  virtual unsigned int AllowPlayer() const;
  Object *m_object;
  Int m_flags;
  Bool m_match;
};

struct Rva002E8130Entry { Object *object; unsigned distanceBits; };
struct Rva009F39F0Payload {
  _STL::vector<Rva002E8130Entry> entries;
  Rva002E8130Entry *current;
  int references;
};
struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { _STL::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct BfmeWideResult {
  Rva009F39F0Payload *value;
  BfmeWideResult();
  BfmeWideResult(const BfmeWideResult &);
  ~BfmeWideResult() { if (--value->references == 0) ::delete reinterpret_cast<BfmeObjectIterator *>(value); }
};
class BfmeWideForwardC {
public: BfmeWideResult bfmeForwardWideC(int, float, int, int, int);
};
class PartitionManager;
extern PartitionManager *ThePartitionManager;


class LuaScriptEngine
{
	static int ObjectCountNearbyEnemies(lua_State *state);
};

// ?ObjectCountNearbyEnemies@LuaScriptEngine@@CAHPAUlua_State@@@Z
int LuaScriptEngine::ObjectCountNearbyEnemies(lua_State *state) {
  unsigned objectID = Rva00990030Lookup(state, 1);
  if (!objectID && lua_type(state, 1) != 1) {
    lua_pushnil(state);
    return 0;
  }
  int radius = (int)lua_tonumber(state, 2);
  Object *object = TheGameLogic->findObjectByID((int)objectID);
  if (object != 0) {
    BfmeWideResult iterator = (*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
        (int)&object->m_position, (float)radius, 0,
        (int)PartitionFilterRelationship(object, 1, false).link(
            Rva0025ED50RootFilter().link(&Rva0025ED50ObjectFilter(object))),
        1);
    Rva009F39F0Payload *payload = iterator.value;
    int count = payload->entries.size();
    lua_pushnumber(state, (double)count);
    return 1;
  }
  lua_pushnumber(state, 0.0);
  return 1;
}
