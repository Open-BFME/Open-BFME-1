// ?canDoSpecialPowerAtLocation@ActionManager@@QAE_NPBVObject@@PBUCoord3D@@W4CommandSourceType@@PBVSpecialPowerTemplate@@0I_N@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
#define __PLACEMENT_VEC_NEW_INLINE
#include "basetype.h"
#include <new>
#include <string.h>
#include <math.h>
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
#define KU_(v)                                                                 \
  {                                                                            \
    if (v)                                                                     \
      _ReadWriteBarrier();                                                     \
    else                                                                       \
      _ReadWriteBarrier();                                                     \
  }
#define KW_(v)                                                                 \
  {                                                                            \
    if (v)                                                                     \
      _WriteBarrier();                                                         \
    else                                                                       \
      _WriteBarrier();                                                         \
  }
#define KU4_(v) KU_(v) KU_(v) KU_(v) KU_(v)
#define KW4_(v) KW_(v) KW_(v) KW_(v) KW_(v)
#define KW16_(v) KW4_(v) KW4_(v) KW4_(v) KW4_(v)
// Decides if a special power may be used at a map position: layer, water,
// castle distance, shroud and blocked ground tests by special power type.
// Code is 3094 bytes at RVA 0x000C6930, followed by 2 bytes of alignment and
// 351 bytes of switch tables.
//
// KU_ and KW_ emit nothing. They only raise the use count of a value, which
// decides the register it gets.
enum CommandSourceType { CMD_FROM_PLAYER = 0 };
enum SpecialPowerType { Rva000C6930PowerNone = 0 };
enum KindOfType { KINDOF_STRUCTURE = 7 };
enum NameKeyType { NAMEKEY_INVALID = 0 };
enum PathfindLayerEnum { LAYER_GROUND = 0 };
enum ObjectID { INVALID_ID = 0 };
enum IterOrderType { ITER_FASTEST = 0, ITER_NEAR_TO_FAR = 1 };
enum DistanceCalculationType { FROM_CENTER_2D = 0 };
enum CellShroudStatus { CELLSHROUD_CLEAR = 0, CELLSHROUD_SHROUDED = 2 };
class Object;
class SpecialPowerTemplate;
class Module;
extern "C" void __cdecl __identifier("?bfmeGo1275@BfmeA1275@@QAEHHHHH@Z")() throw(...);
extern void j_0002fe0f(), j_00043464();
class BfmeThingCAD {
public:
  void bfmeGoCAD();
};
class BfmeRefCF {
public:
  BfmeRefCF *bfmeAssignCF(const BfmeRefCF &);
};
class BfmeThingEOF {
public:
  void *bfmeGoEOF();
};
class BfmeG1166 {
public:
  BfmeG1166(int, unsigned, unsigned, unsigned, unsigned);
  unsigned words[6];
};
class BfmeJ1166 {
public:
  BfmeJ1166(int, unsigned, unsigned);
  unsigned words[6];
};
class Overridable {
public:
  Overridable *friend_getFinalOverride() throw();
  const Overridable *getFinalOverride() const throw();
  const Overridable *finalOne() const {
    if (m_nextOverride)
      return m_nextOverride->getFinalOverride();
    return this;
  }
  const Overridable *finalTemplate() const {
    Overridable *p = m_nextOverride;
    if (p) {
      if (p->m_nextOverride)
        return p->m_nextOverride->friend_getFinalOverride();
      return p;
    }
    return this;
  }
  void *m_vtable;
  Overridable *m_nextOverride;
};
class SpecialPowerTemplate : public Overridable {
public:
  SpecialPowerType getSpecialPowerType() const {
    return ((const SpecialPowerTemplate *)finalTemplate())->m_type;
  }
  unsigned char m_08[12];
  SpecialPowerType m_type;
};
class BfmeThingEOG {
public:
  float bfmeGoEOG() throw();
};
class BfmeThingEGF {
public:
  bool bfmeGoEGFa();
};
class NameKeyGenerator {
public:
  NameKeyType nameToKey(const char *);
};
extern NameKeyGenerator *TheNameKeyGenerator;
class SpecialPowerModuleInterface {
public:
  virtual void slot00();
  virtual void slot04();
  virtual float getPercentReady();
  virtual void slot0c();
  virtual void slot10();
  virtual void slot14();
  virtual void slot18();
  virtual void slot1c();
  virtual void slot20();
  virtual void slot24();
  virtual void slot28();
  virtual void slot2c();
  virtual void slot30();
  virtual void slot34();
  virtual void slot38();
  virtual void slot3c();
  virtual void slot40();
  virtual void slot44();
  virtual void slot48();
  virtual void slot4c();
  virtual void slot50();
  virtual void slot54();
  virtual bool rva000C6930Slot58(const Coord3D *);
};
template <int N> class BitFlags {
public:
  enum BogusInitType { kInit = 0 };
  BitFlags(BogusInitType, int);
  BitFlags(BogusInitType, int, int, int, int);
  unsigned int words[6];
};
template <int N>
__declspec(noinline) BitFlags<N>::BitFlags(BogusInitType, int a) {
  memset(words, 0, sizeof(words));
  words[(unsigned)a >> 5] |= 1u << ((unsigned)a & 31);
}
template <int N>
__declspec(noinline) BitFlags<N>::BitFlags(BogusInitType, int a, int b, int c,
                                           int d) {
  memset(words, 0, sizeof(words));
  words[(unsigned)a >> 5] |= 1u << ((unsigned)a & 31);
  words[(unsigned)b >> 5] |= 1u << ((unsigned)b & 31);
  words[(unsigned)c >> 5] |= 1u << ((unsigned)c & 31);
  words[(unsigned)d >> 5] |= 1u << ((unsigned)d & 31);
}
template BitFlags<192>::BitFlags(BitFlags<192>::BogusInitType, int);
template BitFlags<192>::BitFlags(BitFlags<192>::BogusInitType, int, int, int,
                                 int);
typedef BitFlags<192> KindOfMask192;
// Retail builds the one-index masks through ILT 0x00008D0F, the alternate thunk to
// the constructor copy 0x000C4B00, not the canonical 0x001C5450. This TU-only
// subclass binds that thunk.
class KindOfMaskTypeAltThunk : public KindOfMask192 {
public:
  KindOfMaskTypeAltThunk(BogusInitType, int);
};
#pragma comment(linker, "/alternatename:??0KindOfMaskTypeAltThunk@@QAE@W4BogusInitType@?$BitFlags@$0MA@@@H@Z=?j_00008d0f@@YAXXZ")
extern const KindOfMask192 KINDOFMASK_NONE;
extern "C" void __identifier("??0BfmeJ1166@@QAE@HII@Z")() throw(...);
// Recorded name of the constructor that sets two bits of the same mask.
class KindOfMask {
public:
  __forceinline KindOfMask(int a1, int a2, int a3)
  {
      union { void (*symbol)(); void (KindOfMask::*member)(int, int, int); } call;
      call.symbol = &__identifier("??0BfmeJ1166@@QAE@HII@Z");
      (this->*call.member)(a1, a2, a3);
  }
  unsigned int words[6];
};
class Thing {
public:
  bool isKindOf(KindOfType) const;
  bool isAnyKindOf(const BitFlags<116> &) const;
};
class Player {
public:
  unsigned char m_00[0x24];
  int m_playerIndex;
};
class BfmeSub1CC_EC3 {
public:
  float effectiveMaxSpeed(void *);
};
class Rva001BDFF0 {
public:
  int get();
};
class Rva0036CD30Owner {
public:
  float value() const;
  unsigned char m_00[0x9c];
  void *m_9c;
};
class Object : public Thing {
public:
  bool hasSpecialPower(SpecialPowerType) const;
  SpecialPowerModuleInterface *
  getSpecialPowerModule(const SpecialPowerTemplate *) const;
  Player *getControllingPlayer() const;
  Module *findModule(NameKeyType) const throw();
  const Overridable *getTemplate() const {
    const Overridable *t = m_template;
    if (!t)
      return 0;
    return t->finalOne();
  }
  unsigned char m_00[4];
  Overridable *m_template;
  unsigned char m_08[0x30];
  Coord3D m_cachedPos;
  unsigned char m_44[0x1c0];
  BfmeThingEGF *m_ai;
};
class Pathfinder {
public:
  int getLayer(const Coord3D *);
  bool slowDoesPathExistRva003EDF90(Object *, const Coord3D *, const Coord3D *,
                                    ObjectID);
  bool isCellTypeFiveOrOutsideRva003D95A0(const Coord3D *, PathfindLayerEnum);
};
class AI {
public:
  unsigned char m_00[12];
  Pathfinder *m_pathfinder;
  Pathfinder *pathfinder() const { return m_pathfinder; }
};
extern AI *TheAI;
class TerrainLogic {
public:
  virtual void s00();
  virtual void s04();
  virtual void s08();
  virtual void s0c();
  virtual void s10();
  virtual void s14();
  virtual void s18();
  virtual void s1c();
  virtual void s20();
  virtual void s24();
  virtual void s28();
  virtual void s2c();
  virtual void s30();
  virtual void s34();
  virtual void s38();
  virtual void s3c();
  virtual void s40();
  virtual void s44();
  virtual void s48();
  virtual bool isUnderwater(float, float, float *, void **);
  virtual bool rva000C6930Slot50(float, float);
  virtual bool rva000C6930Slot54(float, float);
  PathfindLayerEnum getLayerForDestination(Object *, const Coord3D *);
  Coord3D *rva001A62D0(const Coord3D *p, float f, bool a, bool b) {
    typedef Coord3D *(TerrainLogic::*M)(const Coord3D *, float, bool, bool);
    union {
      void (*f)();
      M m;
    } u;
    u.f = __identifier("?bfmeGo1275@BfmeA1275@@QAEHHHHH@Z");
    return (this->*u.m)(p, f, a, b);
  }
};
extern TerrainLogic *TheTerrainLogic;
class PartitionFilter {
public:
  PartitionFilter() : m_next(0) {}
  virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
  PartitionFilter *link(PartitionFilter *);
  PartitionFilter *m_next;
};
class Rva0025ED50RootFilter : public PartitionFilter {
public:
  Rva0025ED50RootFilter() {}
  virtual ~Rva0025ED50RootFilter() {}
  virtual bool Allow(const Object &) const;
};
class PartitionFilterAcceptByKindOf : public PartitionFilter {
public:
  PartitionFilterAcceptByKindOf(const KindOfMask192 &a, const KindOfMask192 &b);
  virtual ~PartitionFilterAcceptByKindOf() {}
  virtual bool Allow(const Object &) const;
  KindOfMask192 m_yes, m_no;
};
inline __declspec(noinline)
PartitionFilterAcceptByKindOf::PartitionFilterAcceptByKindOf(
    const KindOfMask192 &a, const KindOfMask192 &b)
    : m_yes(a), m_no(b) {}
struct Rva0025ED50Entry {
  Object *object;
  unsigned int unknown04;
};
struct Rva0025ED50Entries {
  Rva0025ED50Entry *m_begin, *m_end, *m_capacity;
  Rva0025ED50Entry *end() { return m_end; }
};
struct Rva0025ED50ResultData {
  Rva0025ED50Entries entries;
  Rva0025ED50Entry *current;
  int references;
};
struct Rva0025ED50WideResult {
  Rva0025ED50ResultData *value;
  Rva0025ED50WideResult();
  Rva0025ED50WideResult(const Rva0025ED50WideResult &);
  ~Rva0025ED50WideResult() { ((BfmeThingCAD *)this)->bfmeGoCAD(); }
  Rva0025ED50WideResult &operator=(const Rva0025ED50WideResult &r) {
    return *(Rva0025ED50WideResult *)((BfmeRefCF *)this)
                ->bfmeAssignCF(*(const BfmeRefCF *)&r);
  }
  Object *next() {
    if (value->current == value->entries.end())
      return 0;
    return (value->current++)->object;
  }
  Object *rva000C44D0Next() {
    return (Object *)((BfmeThingEOF *)this)->bfmeGoEOF();
  }
};
class PartitionManager {
public:
  Rva0025ED50WideResult iterate(const Coord3D *, float, IterOrderType,
                                PartitionFilter *, bool);
  Object *getClosestObject(const Coord3D *, float, DistanceCalculationType,
                           PartitionFilter *);
  CellShroudStatus getShroudStatusForPlayer(int, const Coord3D *) const;
};
extern PartitionManager *ThePartitionManager;
extern "C" PartitionManager *__identifier("?TheShroudManager@@3PAVShroudManager@@A");
#define TheShroudManager __identifier("?TheShroudManager@@3PAVShroudManager@@A")
struct LocCoord : Coord3D {
  LocCoord(const Coord3D &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
class Rva000B6CA0Coord {
public:
  float length() const throw();
};
// ?GetLengthEstimate2D@Rva000C3D10Coord@@QBEMXZ present-unmatched
// The body is Coord3D::GetLengthEstimate2D (0x000C3D10). It is visible here
// because the compiler shares stack slots only when it sees that the callee
// does not keep the pointer.
class Rva000C3D10Coord {
public:
  inline __declspec(noinline) float GetLengthEstimate2D() const {
    float ax = fabsf(c.x);
    float ay = fabsf(c.y);
    if (ax > ay)
      return ax + 0.25f * ay;
    return ay + 0.25f * ax;
  }
  Coord3D c;
};
class ActionManager {
public:
  bool canDoSpecialPowerAtLocation(const Object *, const Coord3D *,
                                   CommandSourceType,
                                   const SpecialPowerTemplate *, const Object *,
                                   unsigned int, bool);
};
static __forceinline const Coord3D *objPos(const Object *o) {
  return &o->m_cachedPos;
}
bool ActionManager::canDoSpecialPowerAtLocation(
    const Object *obj, const Coord3D *loc, CommandSourceType commandSource,
    const SpecialPowerTemplate *spTemplate, const Object *objectInWay,
    unsigned int commandOptions, bool checkSourceRequirements) {
  if (!spTemplate)
    return false;
  {
    if (checkSourceRequirements &&
        !obj->hasSpecialPower(spTemplate->getSpecialPowerType()))
      return false;
    if (obj && obj->m_ai && obj->m_ai->bfmeGoEGFa()) {
      Coord3D pos;
      pos.x = obj->m_cachedPos.x;
      pos.y = obj->m_cachedPos.y;
      pos.z = obj->m_cachedPos.z + 500.0f;
      if (TheAI && TheAI->pathfinder()->getLayer(&pos) >= 17)
        return false;
    }
    static NameKeyType castleKey =
        TheNameKeyGenerator->nameToKey("CastleBehavior");
    SpecialPowerModuleInterface *mod = obj->getSpecialPowerModule(spTemplate);
    if (mod) {
      if (checkSourceRequirements) {
        if (mod->getPercentReady() < 1.0f)
          return false;
        if (!mod->rva000C6930Slot58(0))
          return false;
      }
      switch (spTemplate->getSpecialPowerType()) {
      case 2:
      case 17:
      case 66:
      case 114:
        if (TheTerrainLogic->isUnderwater(loc->x, loc->y, 0, 0))
          return false;
        if (TheTerrainLogic->rva000C6930Slot50(loc->x, loc->y))
          return false;
      }
      switch (spTemplate->getSpecialPowerType()) {
      case 78:
      case 94:
      case 97:
      case 100: {
        float radius = ((BfmeThingEOG *)spTemplate)->bfmeGoEOG();
        Rva0025ED50RootFilter root;
        PartitionFilterAcceptByKindOf filter(
            KINDOFMASK_NONE,
            KindOfMask192(KindOfMask192::kInit, 88, 30, 47, 135));
        Rva0025ED50WideResult iter = ThePartitionManager->iterate(
            loc, radius, ITER_NEAR_TO_FAR, root.link(&filter), false);
        KW16_(loc)
        Object *other;
        while ((other = iter.next()) != 0) {
          KU_(loc)
          KindOfMask reject(KindOfMask192::kInit, 2, 7);
          if (other->isAnyKindOf(
                  reinterpret_cast<const BitFlags<116> &>(reject)) &&
              !other->isKindOf((KindOfType)119))
            return false;
          const Overridable *t = other->getTemplate();
          if (*(const bool *)((const char *)t + 0x4b0))
            return false;
        }
        iter = ThePartitionManager->iterate(
            loc, 575.0f, ITER_FASTEST,
            &PartitionFilterAcceptByKindOf(
                KindOfMaskTypeAltThunk(KindOfMask192::kInit, 119), KINDOFMASK_NONE),
            false);
        while ((other = iter.next()) != 0) {
          Rva0036CD30Owner *castle =
              (Rva0036CD30Owner *)other->findModule(castleKey);
          if (castle && castle->m_9c) {
            float radius = castle->value();
            Coord3D otherPos;
            otherPos.set(&other->m_cachedPos);
            Coord3D diff;
            diff.set(loc);
            diff.sub(&otherPos);
            float distance = ((Rva000B6CA0Coord *)&diff)->length();
            if (radius + 75.0f > distance)
              return false;
          }
        }
        break;
      }
      case 66: {
        KW4_(loc)
        if (!mod->rva000C6930Slot58(loc))
          return false;
        PartitionFilterAcceptByKindOf filter(
            KindOfMaskTypeAltThunk(KindOfMask192::kInit, 7), KINDOFMASK_NONE);
        if (ThePartitionManager->getClosestObject(loc, 1.0f, FROM_CENTER_2D,
                                                  &filter))
          return false;
        if (TheTerrainLogic->getLayerForDestination(0, loc) != 1)
          return false;
        BfmeSub1CC_EC3 *speed = (BfmeSub1CC_EC3 *)((Rva001BDFF0 *)obj)->get();
        if (speed && speed->effectiveMaxSpeed((void *)obj) == 0.0f)
          return false;
        break;
      }
      case 114: {
        PartitionFilterAcceptByKindOf filter(
            KindOfMaskTypeAltThunk(KindOfMask192::kInit, 7), KINDOFMASK_NONE);
        if (ThePartitionManager->getClosestObject(loc, 1.0f, FROM_CENTER_2D,
                                                  &filter))
          return false;
        if (!TheAI->pathfinder()->slowDoesPathExistRva003EDF90(
                (Object *)obj, objPos(obj), loc, INVALID_ID))
          return false;
        if (TheAI->m_pathfinder->isCellTypeFiveOrOutsideRva003D95A0(
                loc, TheTerrainLogic->getLayerForDestination(0, loc)))
          return false;
        BfmeSub1CC_EC3 *speed = (BfmeSub1CC_EC3 *)((Rva001BDFF0 *)obj)->get();
        if (speed && speed->effectiveMaxSpeed((void *)obj) == 0.0f)
          return false;
        break;
      }
      }
      switch (spTemplate->getSpecialPowerType()) {
      case 85: {
        Object *closest = ThePartitionManager->getClosestObject(
            loc, 200.0f, FROM_CENTER_2D,
            Rva0025ED50RootFilter().link(&PartitionFilterAcceptByKindOf(
                KindOfMaskTypeAltThunk(KindOfMask192::kInit, 165), KINDOFMASK_NONE)));
        if (!closest)
          return false;
      }
      case 1:
      case 2:
      case 3:
      case 4:
      case 8:
      case 11:
      case 12:
      case 13:
      case 14:
      case 15:
      case 16:
      case 17:
      case 18:
      case 20:
      case 28:
      case 33:
      case 34:
      case 35:
      case 38:
      case 43:
      case 48:
      case 51:
      case 64:
      case 66:
      case 68:
      case 81:
      case 89:
      case 93:
      case 99:
      case 114: {
        int index = obj->getControllingPlayer()->m_playerIndex;
        CellShroudStatus st =
            TheShroudManager->getShroudStatusForPlayer(index, loc);
        return st == CELLSHROUD_CLEAR;
      }
      case 78:
      case 94:
      case 97:
      case 100: {
        Coord3D pos;
        pos.x = loc->x;
        pos.y = loc->y;
        pos.z = loc->z;
        int xmin = (int)(pos.x - 75.0f), xmax = (int)(pos.x + 75.0f),
            ymax = (int)(pos.y + 75.0f), ymin = (int)(pos.y - 75.0f);
        for (int y = ymin; y <= ymax; y += 15)
          for (int x = xmin; x <= xmax; x += 15) {
            if (TheTerrainLogic->rva000C6930Slot54((float)x, (float)y))
              return false;
            if (TheTerrainLogic->rva000C6930Slot50((float)x, (float)y))
              return false;
            if (TheTerrainLogic->isUnderwater((float)x, (float)y, 0, 0))
              return false;
          }
        {
          int index = obj->getControllingPlayer()->m_playerIndex;
          return (TheShroudManager->getShroudStatusForPlayer(index, loc) ==
                  CELLSHROUD_CLEAR)
                     ? true
                     : false;
        }
      }
      case 88:
      case 96: {
        KU4_(loc)
        Rva0025ED50WideResult iter = ThePartitionManager->iterate(
            loc, 675.0f, ITER_FASTEST,
            &PartitionFilterAcceptByKindOf(
                KindOfMaskTypeAltThunk(KindOfMask192::kInit, 119), KINDOFMASK_NONE),
            false);
        Object *other = iter.rva000C44D0Next();
        KW16_(loc)
        for (; other; other = iter.rva000C44D0Next()) {
          Rva0036CD30Owner *castle =
              (Rva0036CD30Owner *)other->findModule(castleKey);
          if (castle && castle->m_9c) {
            float radius = castle->value();
            LocCoord otherPos = other->m_cachedPos;
            LocCoord diff = *loc;
            diff.x -= otherPos.x;
            diff.y -= otherPos.y;
            diff.z -= otherPos.z;
            float distance = ((Rva000B6CA0Coord *)&diff)->length();
            if (radius + 175.0f > distance)
              return false;
          }
        }
        Coord3D pos;
        pos.x = loc->x;
        pos.y = loc->y;
        pos.z = loc->z;
        int xmin = (int)(pos.x - 175.0f), xmax = (int)(pos.x + 175.0f),
            ymin = (int)(pos.y - 175.0f), ymax = (int)(pos.y + 175.0f);
        for (int y = ymin; y <= ymax; y += 35)
          for (int x = xmin; x <= xmax; x += 35)
            if (TheTerrainLogic->rva000C6930Slot54((float)x, (float)y))
              return false;
        {
          int index = obj->getControllingPlayer()->m_playerIndex;
          return TheShroudManager->getShroudStatusForPlayer(index, loc) !=
                 CELLSHROUD_SHROUDED;
        }
      }
      case 91: {
        Object *closest = ThePartitionManager->getClosestObject(
            loc, 200.0f, FROM_CENTER_2D,
            &PartitionFilterAcceptByKindOf(
                KindOfMaskTypeAltThunk(KindOfMask192::kInit, 59), KINDOFMASK_NONE));
        if (closest)
          return false;
        Coord3D pos;
        pos.x = loc->x;
        pos.y = loc->y;
        pos.z = loc->z;
        int xmin = (int)(pos.x - 200.0f), xmax = (int)(pos.x + 200.0f),
            ymax = (int)(pos.y + 200.0f), ymin = (int)(pos.y - 200.0f);
        for (int y = ymin; y <= ymax; y += 40)
          for (int x = xmin; x <= xmax; x += 40)
            if (TheTerrainLogic->rva000C6930Slot54((float)x, (float)y))
              return false;
        {
          int index = obj->getControllingPlayer()->m_playerIndex;
          return (TheShroudManager->getShroudStatusForPlayer(index, loc) ==
                  CELLSHROUD_CLEAR)
                     ? true
                     : false;
        }
      }
      case 72: {
        if (obj) {
          Coord3D diff;
          diff.x = obj->m_cachedPos.x;
          diff.y = obj->m_cachedPos.y;
          diff.z = obj->m_cachedPos.z;
          diff.sub(loc);
          if (((Rva000C3D10Coord *)&diff)->GetLengthEstimate2D() > 200.0f)
            return false;
        }
        Coord3D pos;
        pos.x = loc->x;
        pos.y = loc->y;
        pos.z = loc->z;
        int xmin = (int)(pos.x - 125.0f), xmax = (int)(pos.x + 125.0f),
            ymin = (int)(pos.y - 125.0f), ymax = (int)(pos.y + 125.0f);
        for (int y = ymin; y <= ymax; y += 25)
          for (int x = xmin; x <= xmax; x += 25)
            if (TheTerrainLogic->rva000C6930Slot54((float)x, (float)y))
              return false;
        Object *closest = ThePartitionManager->getClosestObject(
            loc, 125.0f, FROM_CENTER_2D,
            &PartitionFilterAcceptByKindOf(
                KindOfMaskTypeAltThunk(KindOfMask192::kInit, 59), KINDOFMASK_NONE));
        if (closest)
          return false;
        {
          int index = obj->getControllingPlayer()->m_playerIndex;
          return (TheShroudManager->getShroudStatusForPlayer(index, loc) ==
                  CELLSHROUD_CLEAR)
                     ? true
                     : false;
        }
      }
      case 30:
      case 31:
      case 53:
      case 54:
      case 55:
      case 61:
      case 62:
      case 63:
      case 67:
      case 70:
      case 73:
      case 75:
      case 77:
      case 79:
      case 80:
      case 82:
      case 83:
      case 84:
      case 86:
      case 87:
      case 90:
      case 92:
      case 95:
      case 98:
      case 101:
      case 102:
      case 107:
        return true;
      case 74:
      case 108: {
        Player *player = obj->getControllingPlayer();
        return TheShroudManager->getShroudStatusForPlayer(
                   player->m_playerIndex, loc) != CELLSHROUD_SHROUDED;
      }
      case 10:
      case 19:
      case 21:
      case 22:
      case 23:
      case 25:
      case 26:
      case 29:
      case 32:
      case 36:
      case 50:
      case 52:
      case 58:
      case 60:
      case 65:
      case 69:
      case 71:
      case 76:
      case 103:
      case 104:
      case 106:
      case 109:
      case 110:
      case 111:
      case 112:
      case 115:
        return false;
      case 39:
        return TheTerrainLogic->rva001A62D0(loc, 5.0f, true, true) != 0;
      }
    }
  }
  return false;
}

// Typed views of two bodies the ledger names otherwise, through the thunks retail calls.
#pragma comment(linker, "/alternatename:?isCellTypeFiveOrOutsideRva003D95A0@Pathfinder@@QAE_NPBUCoord3D@@W4PathfindLayerEnum@@@Z=?bfmeCellTypeFiveOrOutside@Pathfinder@@QAEHPBUCoord3D@@W4PathfindLayerEnum@@@Z")
#pragma comment(linker, "/alternatename:?length@Rva000B6CA0Coord@@QBEMXZ=?length@Coord3D@@QBEMXZ")
