// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/bfmekindof /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Rva002B26C0Owner::method, retail 0x002B26C0 (756 B, thiscall, bare RET),
// inside the WallUpgradeUpdate unit (0x002B2100..0x002B25E0) and called on
// the wall update module by the matched GeometryUpgrade body 0x002D5980
// (Rva002D5980.cpp).  It scans ThePartitionManager around the owner with a
// six-filter chain and moves every eligible object out by three times the
// owner-to-center offset, then adjusts the destination, sets the position
// and kicks the object's AI.  The method name stays address-derived.
// The destination is the scanned position itself: retail reloads its z and
// stores it back after the argument pushes, which only the volatile z store
// below keeps (a plain z = z is dropped and shifts the register choice).
// Handoff: targets/game/reverse/attempt_support/20261030-002b26c0-partition-move-out.md
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"
#include "Common/BitFlags.h"
#include "Common/KindOf.h"


class Object;

typedef BitFlags<192> Rva00260180KindOfMask;
typedef BitFlags<86> Rva00260180ObjectStatusMask;
typedef char Rva00260180StatusMaskSizeCheck[
	(sizeof(Rva00260180ObjectStatusMask) == 12) ? 1 : -1];

// Retail sets bit 5 of the second 32-bit word: BitFlags' absolute index 37.


extern "C" const int __identifier("??_7PartitionFilter@@6B@")[];
extern "C" const int __identifier("??_7PartitionFilterAcceptByKindOf@@6B@")[];
extern "C" const int __identifier("??_7PartitionFilterRejectByObjectStatus@@6B@")[];
extern "C" const int __identifier("??_7Rva00260180SelfFilter@@6B@")[];
extern "C" const int __identifier("??_7Rva0025ED50ObjectFilter@@6B@")[];
extern "C" const int __identifier("??_7Rva0025ED50RootFilter@@6B@")[];

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) { m_vptr = const_cast<int *>(__identifier("??_7PartitionFilter@@6B@")); }
	PartitionFilter(void *vptr) : m_next(0) { m_vptr = vptr; }
	~PartitionFilter() { m_vptr = const_cast<int *>(__identifier("??_7PartitionFilter@@6B@")); }
	PartitionFilter *link(PartitionFilter *next);

	void *m_vptr;
	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	__declspec(noinline) PartitionFilterAcceptByKindOf(
		const Rva00260180KindOfMask &mustSet,
		const Rva00260180KindOfMask &mustClear)
		: PartitionFilter(const_cast<int *>(__identifier("??_7PartitionFilterAcceptByKindOf@@6B@"))),
		  m_mustSet(mustSet), m_mustClear(mustClear) {}
	~PartitionFilterAcceptByKindOf() {}

	Rva00260180KindOfMask m_mustSet;
	Rva00260180KindOfMask m_mustClear;
};

class PartitionFilterRejectByObjectStatus : public PartitionFilter
{
public:
	PartitionFilterRejectByObjectStatus(
		const Rva00260180ObjectStatusMask &mustSet,
		const Rva00260180ObjectStatusMask &mustClear)
		: PartitionFilter(const_cast<int *>(__identifier("??_7PartitionFilterRejectByObjectStatus@@6B@"))),
		  m_mustSet(mustSet), m_mustClear(mustClear) {}
	~PartitionFilterRejectByObjectStatus() {}

	Rva00260180ObjectStatusMask m_mustSet;
	Rva00260180ObjectStatusMask m_mustClear;
};

class Rva00260180SelfFilter : public PartitionFilter
{
public:
	Rva00260180SelfFilter(Object *object)
		: PartitionFilter(const_cast<int *>(__identifier("??_7Rva00260180SelfFilter@@6B@"))),
		  m_object(object) {}
	~Rva00260180SelfFilter() {}

	Object *m_object;
};

class Rva0025ED50ObjectFilter : public PartitionFilter
{
public:
	Rva0025ED50ObjectFilter(Object *object)
		: PartitionFilter(const_cast<int *>(__identifier("??_7Rva0025ED50ObjectFilter@@6B@"))),
		  m_object(object) {}
	~Rva0025ED50ObjectFilter() {}

	Object *m_object;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter()
		: PartitionFilter(const_cast<int *>(__identifier("??_7Rva0025ED50RootFilter@@6B@"))) {}
	~Rva0025ED50RootFilter() {}
};


// Retail 0x010860B0 is already recorded as ?g_target_000FBDC0@@3HA
// (dir32_addresses.csv); both private views of this filter (here and in
// BuildAssistant_moveObjectsForConstruction.cpp) spell it themselves, so both
// move together.
// retired debt: ??_7Rva000FBDC0Filter@@6B@ replaced with ?g_target_000FBDC0@@3HA
extern "C" int __identifier("?g_target_000FBDC0@@3HA");
class Rva000FBDC0Filter : public PartitionFilter {
public:
    Rva000FBDC0Filter() { *(volatile void **)&m_vptr = (void *)&__identifier("?g_target_000FBDC0@@3HA"); }
    ~Rva000FBDC0Filter() {}
};
struct Rva002B26C0Entry { Object *object; int value; };
struct Rva002B26C0Data {
    std::vector<Rva002B26C0Entry> entries;
    Rva002B26C0Entry *current;
    int references;
};
struct BfmeWideResult {
    Rva002B26C0Data *value;
    BfmeWideResult();
    BfmeWideResult(const BfmeWideResult &);
    ~BfmeWideResult() { if (--value->references == 0) delete value; }
    unsigned size() const { return value->entries.size(); }
    Object *next() const {
        if (value->current == value->entries.end()) return 0;
        Object *object = value->current->object;
        ++value->current;
        return object;
    }
};
class BfmeWideForwardC {
public:
    BfmeWideResult bfmeForwardWideC(int,int,int,int,int);
};
class PartitionManager;
extern PartitionManager *ThePartitionManager;
class BfmePosTP;
class BfmeHostTP { public: void bfmeSetPositionTP(const BfmePosTP *,bool); };
class BfmeA1057 { public: void bfmeGo1057A(int); };
class Gen_001BEC20 { public: int bfmeScale() const; };
class Rva00027BC9Object { public: void getPosition(Coord3D *); };
class LocomotorSet;
class Pathfinder {
public:
    int getLayer(const Coord3D *);
    bool Rva003DF250(Object *,Coord3D *);
    bool adjustDestination(Object *,const LocomotorSet &,Coord3D *,const Coord3D *);
};
class AI;
extern AI *TheAI;
struct Rva002B26C0AI { char rva00[12]; Pathfinder *rva0c; };
class Object {
public:
    virtual void slot00(); virtual void slot04(); virtual void slot08();
    virtual void slot0c(); virtual void slot10(); virtual void slot14();
    virtual void slot18(); virtual void slot1c(); virtual void slot20();
    virtual void slot24(); virtual BfmeA1057 *slot28();
    char rva00000004[0x38-4];
    Coord3D rva00000038;
    char rva00000044[0xbc-0x44];
    float rva000000bc;
    char rva000000c0[0x204-0xc0];
    char *rva00000204;
};

class Rva002B26C0Owner {
public:
    void method();
    char rva00000000[8];
    Object *rva00000008;
};
void Rva002B26C0Owner::method()
{
    Object *object = rva00000008;
    float radius = object->rva000000bc;
    Coord3D center;
    ((Rva00027BC9Object *)object)->getPosition(&center);
    center.z = object->rva00000038.z;
    BfmeWideResult result = ((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
        (int)&center, *(int *)&radius, 0,
        (int)Rva00260180SelfFilter(object)
          .link(&Rva0025ED50RootFilter())
          ->link(&Rva000FBDC0Filter())
          ->link(&PartitionFilterRejectByObjectStatus(
             Rva00260180ObjectStatusMask(Rva00260180ObjectStatusMask::kInit,58),
             Rva00260180ObjectStatusMask()))
          ->link(&Rva0025ED50ObjectFilter(object))
          ->link(&PartitionFilterAcceptByKindOf(
            *reinterpret_cast<const Rva00260180KindOfMask *>(&KINDOFMASK_NONE),
            Rva00260180KindOfMask(Rva00260180KindOfMask::kInit,2))), 2);
    if (result.size() > 0) {
        Object *other;
        while ((other = result.next()) != 0) {
            if (((Gen_001BEC20 *)other)->bfmeScale() != 1) continue;
            Pathfinder *pathfinder = ((Rva002B26C0AI *)TheAI)->rva0c;
            Coord3D position;
            position.x = other->rva00000038.x;
            position.y = other->rva00000038.y;
            position.z = other->rva00000038.z;
            if (pathfinder->getLayer(&position) == 1 &&
                pathfinder->Rva003DF250(other,&position)) continue;
            Coord3D delta;
            delta.x = center.x - object->rva00000038.x;
            delta.y = center.y - object->rva00000038.y;
            delta.z = 0;
            delta.x *= 3.0f;
            delta.y *= 3.0f;
            Real nx = position.x + delta.x;
            Real ny = position.y + delta.y;
            Real nz = position.z;
            position.x = nx; position.y = ny; *(volatile Real *)&position.z = nz;
            Coord3D &dest = position;
            pathfinder->adjustDestination(other,
              *(const LocomotorSet *)(other->rva00000204+0x1a8),&dest,0);
            ((BfmeHostTP *)other)->bfmeSetPositionTP((const BfmePosTP *)&dest,true);
            if (other->slot28()) other->slot28()->bfmeGo1057A(10);
        }
    }
}
