// ?finish@Rva0025CAA0Primary@@QAEXPAVRva0025CAA0Subject@@@Z
// The Elven Wood power at a location: destroys the other players' objects of one
// kind in the wide circle, taints what stands in the wider one, then marks the
// ground and creates the grove. Same frame as TaintSpecialPower::after.
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#include <vector>
#include <bitset>
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>

#include "../../../../Include/Common/ScalarTypes.h"
#include "ascii_string.h"

#include "../../../../../Libraries/Include/Lib/Coord3D.h"

class Player;
class Matrix3D;
class Object;

#include "../../../../Include/Common/BitFlags/BitFlags.h"
typedef BitFlags<192> KindOfMaskType;
typedef BitFlags<86> StatusMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	__declspec(noinline) PartitionFilterAcceptByKindOf(const KindOfMaskType &mustBeSet, const KindOfMaskType &mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual bool Allow(const Object &) const;
private:
	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

struct Rva0025C220Entry
{
	Object *object;
	UnsignedInt unknown04;
};

struct Rva0025C220ResultData
{
	std::vector<Rva0025C220Entry> entries;
	Rva0025C220Entry *current;
	Int references;
};

struct BfmeWideResult
{
	Rva0025C220ResultData *value;

	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &);
	BfmeWideResult &operator=(const BfmeWideResult &other)
	{
		if (this != &other)
		{
			if (--value->references == 0)
				delete value;
			value = other.value;
			++value->references;
		}
		return *this;
	}
	~BfmeWideResult()
	{
		if (--value->references == 0)
			delete value;
	}
	Object *next(Object *&object)
	{
		if (value->current == value->entries.end())
			return 0;
		object = (value->current++)->object;
		return object;
	}
};

class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(Int, Real, Int, Int, Int);
};
class PartitionManager;
extern PartitionManager *ThePartitionManager;

struct Rva0025BD30Target;
typedef Rva0025BD30Target *Rva0025BD30Key;
typedef std::set<Rva0025BD30Key> PointerIdentityTree0025BD30;

class Object
{
public:
	Player *getControllingPlayer() const;
	void setStatus(const StatusMaskType &status, Bool on);
	const Coord3D *getPosition() const { return &m_position; }

	unsigned char m_pad00[0x38];
	Coord3D m_position;
	unsigned char m_pad44[0x54];
	UnsignedInt m_status98;
};

class GameLogic
{
public:
	void destroyObject(Object *object);
};
extern GameLogic *TheGameLogic;

struct BfmePointFC;

class BfmeTaintManager
{
public:
	void bfmeApplyCircleWorld(const BfmePointFC *point, Real radius, Int amount, Bool absolute);
};
class TaintManager;
extern TaintManager *TheTaintManager;

class FXList
{
public:
	Bool bfmeIsBlocked() const;
	void doFXPos(const Coord3D *primary, const Matrix3D *primaryMtx, Real primarySpeed, const Coord3D *secondary) const;
};

class BfmeThingFB
{
public:
	void bfmeTellFB(void *, void *, void *, void *);
};

extern void j_00042cd0(void);
extern void j_00037330(void);

class TerrainArea001ACCC0
{
public:
	void clearOne001AC3D0(const void *, Int);
};

struct Rva003FD060TerrainLogic
{
	void rva001AC3D0(const Coord3D *, Real);
	void clearArea001A64F0(const Coord3D *pos, Real radius, Int flag)
	{
		union { void *raw; void (Rva003FD060TerrainLogic::*fn)(const Coord3D *, Real, Int); } u;
		u.raw = (void *)j_00042cd0;
		(this->*u.fn)(pos, radius, flag);
	}
	void refresh001A3190(const Coord3D *pos, Real radius, Int flag)
	{
		union { void *raw; void (Rva003FD060TerrainLogic::*fn)(const Coord3D *, Real, Int); } u;
		u.raw = (void *)j_00037330;
		(this->*u.fn)(pos, radius, flag);
	}
};
// retail singleton: TerrainLogic *TheTerrainLogic (mangled ?TheTerrainLogic@@3PAVTerrainLogic@@A),
// defined in GameLogic/Map/TerrainLogic.cpp. Uses go through this TU's Rva003FD060TerrainLogic view.
class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;

struct ElvenWoodSpecialPowerModuleData
{
	unsigned char m_pad00[0x21c];
	AsciiString m_objectName;
	unsigned char m_pad220[4];
	Real m_radius;
	FXList *m_fx;
	BfmeThingFB *m_ocl;
};

class Rva0025C7C0Location;

class Rva0025C7C0Owner
{
public:
	void *applyAt0025C010(Rva0025C7C0Location *location, const AsciiString &name);
};

class Rva0025CAA0Subject;

class Rva0025CAA0Primary : public Rva0025C7C0Owner
{
public:
	void finish(Rva0025CAA0Subject *subject);

	unsigned char m_pad00[4];
	ElvenWoodSpecialPowerModuleData *m_moduleData;
	Object *m_object;
};

// FXList::doFXPos (0x004280D0) is defined struct-keyed; the call names it through a
// member pointer.
extern "C" void __identifier("?doFXPos@FXList@@QBEXPBUCoord3D@@PBVMatrix3D@@M0@Z")(void);

void Rva0025CAA0Primary::finish(Rva0025CAA0Subject *subject)
{
	const Coord3D *loc = (const Coord3D *)subject;
	ElvenWoodSpecialPowerModuleData *data = m_moduleData;
	Real radius = data->m_radius;
	Object *owner = m_object;

	BfmeWideResult iterator = (*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC((Int)loc, radius * 2.1f, 0,
		(Int)&PartitionFilterAcceptByKindOf(KindOfMaskType(KindOfMaskType::kInit, 151), KINDOFMASK_NONE), 1);

	PointerIdentityTree0025BD30 matches;

	Object *candidate;
	while (iterator.next(candidate))
	{
		if (candidate->getControllingPlayer() == owner->getControllingPlayer())
			continue;
		matches.insert(*(Rva0025BD30Key *)&candidate);
		((TerrainArea001ACCC0 *)TheTerrainLogic)->clearOne001AC3D0(candidate->getPosition(), *(Int *)&radius);
		TheGameLogic->destroyObject(candidate);
	}

	iterator = (*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC((Int)loc, radius * 4.0f, 0,
		(Int)&PartitionFilterAcceptByKindOf(KindOfMaskType(KindOfMaskType::kInit, 151), KINDOFMASK_NONE), 1);

	while (iterator.next(candidate))
	{
		if (candidate->getControllingPlayer() == owner->getControllingPlayer())
			continue;
		if (matches.find((Rva0025BD30Key)candidate) != matches.end())
			continue;
		UnsignedByte amount = (candidate->m_status98 & 0x80000) ? 0xff : 0;
		Coord3D point;
		point.x = candidate->m_position.x;
		point.y = candidate->m_position.y;
		point.z = candidate->m_position.z;
		(*reinterpret_cast<BfmeTaintManager **>(&TheTaintManager))->bfmeApplyCircleWorld((const BfmePointFC *)&point, radius, amount, true);
	}

	((Rva003FD060TerrainLogic *)TheTerrainLogic)->clearArea001A64F0(loc, radius, 2);
	((Rva003FD060TerrainLogic *)TheTerrainLogic)->refresh001A3190(loc, radius + 50.0f, 2);

	FXList *fx = data->m_fx;
	union { void (*raw)(void); void (FXList::*member)(const Coord3D *, const Matrix3D *, Real, const Coord3D *) const; } fxCall;
	fxCall.raw = __identifier("?doFXPos@FXList@@QBEXPBUCoord3D@@PBVMatrix3D@@M0@Z");
	if (fx != 0 && !fx->bfmeIsBlocked())
		(fx->*fxCall.member)(loc, 0, 0.0f, 0);

	BfmeThingFB *ocl = data->m_ocl;
	if (ocl != 0)
	{
		Coord3D oclPoint;
		oclPoint.x = loc->x;
		oclPoint.y = loc->y;
		oclPoint.z = loc->z;
		ocl->bfmeTellFB(owner, &oclPoint, 0, 0);
	}
	Object *created = (Object *)applyAt0025C010((Rva0025C7C0Location *)subject, data->m_objectName);
	if (created != 0)
		created->setStatus(StatusMaskType(StatusMaskType::kInit, 83), true);
	(*reinterpret_cast<BfmeTaintManager **>(&TheTaintManager))->bfmeApplyCircleWorld((const BfmePointFC *)loc, radius, 0xff, true);
}
