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
//   ?getPlayerMask@PartitionFilterRelationship@@UAEHXZ is the vtable slot at
//   ??_7PartitionFilterRelationship@@6B@ (0x01085DC0) slot [2] = 0x004034DB =
//   ?j_000034db (target 0x001DC910), which is exactly the rowed non-virtual
//   ?getPlayerMask@PartitionFilterRelationship@@QAEHXZ (78 B) -- the same body
//   under its non-virtual spelling.
#pragma comment(linker, "/alternatename:?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HMHHH@Z=?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HHHHH@Z")

struct lua_State;
extern "C" int lua_type(lua_State *, int);
extern "C" double lua_tonumber(lua_State *, int);
extern "C" void lua_pushnil(lua_State *);
extern "C" void lua_pushnumber(lua_State *, double);
unsigned Rva00990030Lookup(lua_State *, int);

class Object { public: unsigned char m_pad00[0x38]; Coord3D m_position; };
class GameLogic { public: Object *findObjectByID(int); };
extern GameLogic *TheGameLogic;

void j_000034db();		// ILT onto the rowed ?getPlayerMask@PartitionFilterRelationship@@QAEHXZ (0x001DC910)

class PartitionFilter {
public:
  PartitionFilter() : m_next(0) {}
  virtual ~PartitionFilter() {}
  virtual Bool allow(Object *);
  virtual Int getPlayerMask();
  PartitionFilter *link(PartitionFilter *next);
  PartitionFilter *m_next;
};
class Rva0025ED50ObjectFilter : public PartitionFilter {
public:
  explicit Rva0025ED50ObjectFilter(Object *object) : m_object(object) {}
  virtual ~Rva0025ED50ObjectFilter() {}
  virtual Bool allow(Object *);
  Object *m_object;
};
class Rva0025ED50RootFilter : public PartitionFilter {
public:
  Rva0025ED50RootFilter() {}
  virtual ~Rva0025ED50RootFilter() {}
  virtual Bool allow(Object *);
};
class PartitionFilterRelationship : public PartitionFilter {
public:
  PartitionFilterRelationship(Object *object, Int flags, Bool match)
      : m_object(object), m_flags(flags), m_match(match) {}
  virtual ~PartitionFilterRelationship() {}
  virtual Bool allow(Object *);
  // vtable ??_7PartitionFilterRelationship@@6B@ (0x01085DC0) slot [2] is
  // 0x004034DB = ?j_000034db, the thunk onto the rowed non-virtual
  // ?getPlayerMask@PartitionFilterRelationship@@QAEHXZ (78 B, 0x001DC910).
  // The virtual spelling has no ledger row, so an /alternatename here is
  // unjudgeable; forward into the pinned thunk instead.
  virtual Int getPlayerMask()
  {
    typedef Int (__fastcall *Call)(void *);
    return ((Call)j_000034db)(this);
  }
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
struct BfmeWideResult {
  Rva009F39F0Payload *value;
  BfmeWideResult();
  BfmeWideResult(const BfmeWideResult &);
  ~BfmeWideResult() { if (--value->references == 0) delete value; }
};
class BfmeWideForwardC {
public: BfmeWideResult bfmeForwardWideC(int, float, int, int, int);
};
class PartitionManager;
extern PartitionManager *ThePartitionManager;


// ?ObjectCountNearbyEnemies@@YAHPAUlua_State@@@Z
int ObjectCountNearbyEnemies(lua_State *state) {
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
