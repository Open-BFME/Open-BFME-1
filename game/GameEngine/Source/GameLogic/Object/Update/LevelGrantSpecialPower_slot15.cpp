// Retail RVA 0x00260180..0x00260502 is the 898-byte slot-15 primary action
// installed by the matched LevelGrantSpecialPower constructor at 0x0025FD20.
// The original method name is not independently known, so the slot keeps its
// address-derived name. The complete boundary ends in a plain ret at 0x260501.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/bfmekindof /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"
#include "Common/BitFlags.h"
#include "Common/KindOf.h"
#include "GameLogic/ObjectIter.h"

class Object;
class Player;
typedef BitFlags<192> Rva00260180KindOfMask;
typedef BitFlags<86> Rva00260180ObjectStatusMask;
typedef char Rva00260180StatusMaskSizeCheck[
	(sizeof(Rva00260180ObjectStatusMask) == 12) ? 1 : -1];

// Retail sets bit 5 of the second 32-bit word: BitFlags' absolute index 37.
const Int Rva00260180RejectedStatusBit = 32 + 5;

extern "C" const int __identifier("??_7PartitionFilter@@6B@")[];
extern "C" const int __identifier("??_7PartitionFilterAcceptByKindOf@@6B@")[];
extern "C" const int __identifier("??_7PartitionFilterRejectByObjectStatus@@6B@")[];
extern "C" const int __identifier("??_7Rva00260180SelfFilter@@6B@")[];
extern "C" const int __identifier("??_7Rva0025ED50ObjectFilter@@6B@")[];
extern "C" const int __identifier("??_7Rva0025ED50RootFilter@@6B@")[];
extern "C" const int __identifier("??_7PartitionFilterRelationship@@6B@")[];
extern "C" const int __identifier("??_7Rva00265150RJFilter@@6B@")[];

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

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(Object *object, Int flags, Bool match)
		: PartitionFilter(const_cast<int *>(__identifier("??_7PartitionFilterRelationship@@6B@"))),
		  m_object(object), m_flags(flags), m_match(match) {}
	~PartitionFilterRelationship() {}

	Object *m_object;
	Int m_flags;
	Bool m_match;
};

class Rva00265150RJFilter : public PartitionFilter
{
public:
	Rva00265150RJFilter(void *subobject, Player *player, Bool match)
		: PartitionFilter(const_cast<int *>(__identifier("??_7Rva00265150RJFilter@@6B@"))),
		  m_subobject(subobject), m_player(player), m_match(match) {}
	~Rva00265150RJFilter() {}

	void *m_subobject;
	Player *m_player;
	Bool m_match;
};

struct Rva00260180IterEntry
{
	Object *object;
	UnsignedInt word04;
};

struct Rva00260180IterData
{
	std::vector<Rva00260180IterEntry> entries;
	Rva00260180IterEntry *current;
	Int references;
};

struct BfmeWideResult
{
	Rva00260180IterData *value;

	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &);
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
	BfmeWideResult bfmeForwardWideC(Int, Int, Int, Int, Int);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;


class Object
{
public:
	Player *getControllingPlayer() const;
};

class Rva00260060Owner
{
public:
	void update(Object *);
};

struct LevelGrantData
{
	unsigned char m_00_to_25c[0x25c];
	Real m_radius;
	unsigned char m_rjData[8];
	Rva00260180KindOfMask m_kindOf;
	Bool m_useKindOf;
};

class LevelGrantSpecialPower
{
public:
	virtual void actionAt00260180();
	void prepareAt002A9850();

	LevelGrantData *m_data;
	Object *m_object;
	unsigned char m_0c_to_b0[0xa4];
	Coord3D m_queryPosition;
};

void LevelGrantSpecialPower::actionAt00260180()
{
	prepareAt002A9850();
	Object *object = m_object;
	LevelGrantData *data = m_data;

	if (data->m_useKindOf)
	{
		BfmeWideResult iterator =
			(*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
				(Int)&m_queryPosition, *(Int *)&data->m_radius, ITER_FASTEST,
				(Int)(Rva00260180SelfFilter(object)
					.link(&PartitionFilterRelationship(object, 4, false))
					->link(&Rva0025ED50RootFilter())
					->link(&Rva0025ED50ObjectFilter(object))
					->link(&PartitionFilterAcceptByKindOf(
						data->m_kindOf,
						*reinterpret_cast<const Rva00260180KindOfMask *>(
							&KINDOFMASK_NONE)))
					->link(&PartitionFilterRejectByObjectStatus(
						Rva00260180ObjectStatusMask(
							Rva00260180ObjectStatusMask::kInit,
							Rva00260180RejectedStatusBit),
						Rva00260180ObjectStatusMask()))),
				1);

		Object *other;
		while (iterator.next(other))
		{
			if (other)
				reinterpret_cast<Rva00260060Owner *>(this)->update(other);
		}
	}
	else
	{
		BfmeWideResult iterator =
			(*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
				(Int)&m_queryPosition, *(Int *)&data->m_radius, ITER_FASTEST,
				(Int)(Rva00260180SelfFilter(object)
					.link(&PartitionFilterRelationship(object, 4, false))
					->link(&Rva0025ED50RootFilter())
					->link(&Rva0025ED50ObjectFilter(object))
					->link(&Rva00265150RJFilter(
						&data->m_rjData,
						object->getControllingPlayer(), true))
					->link(&PartitionFilterRejectByObjectStatus(
						Rva00260180ObjectStatusMask(
							Rva00260180ObjectStatusMask::kInit,
							Rva00260180RejectedStatusBit),
						Rva00260180ObjectStatusMask()))),
				1);

		Object *other;
		while (iterator.next(other))
		{
			if (other)
				reinterpret_cast<Rva00260060Owner *>(this)->update(other);
		}
	}
}
