// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"
#include "Common/GameType.h"
#include "GameLogic/ObjectIter.h"

class Object;

// Two names in this unit had no body. Retail's own bytes settle both
// (tools/callees.py on this file's row): the call reaches 0x009F2960, whose
// rowed name is the HHHHH spelling of the wide forwarder (57 B, matched,
// BfmeWideResultForward.cpp), so retail's second slot is an Int and not the
// Float this view declared; and the relationship filter's getPlayerMask is
// vtable ??_7PartitionFilterRelationship@@6B@ slot [2] = 0x004034DB =
// ?j_000034db, the thunk onto the rowed non-virtual
// ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (78 B, 0x001DC910).
#pragma comment(linker, "/alternatename:?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HMHHH@Z=?bfmeForwardWideC@BfmeWideForwardC@@QAE?AUBfmeWideResult@@HHHHH@Z")

void j_000034db();	// ILT onto ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (0x001DC910)

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *link(PartitionFilter *next);
	PartitionFilter *m_next;
};

class Rva0025ED50ObjectFilter : public PartitionFilter
{
public:
	explicit Rva0025ED50ObjectFilter(Object *object)
		: m_object(object) {}
	virtual ~Rva0025ED50ObjectFilter() {}
	virtual bool Allow(const Object &) const;

	Object *m_object;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(Object *object, Int mode, Bool match)
		: m_obj(object), m_flags(mode), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	  // vtable ??_7PartitionFilterRelationship@@6B@ slot [2] = 0x004034DB =
	  // ?j_000034db, the thunk onto the rowed non-virtual
	  // ?AllowPlayer@PartitionFilterRelationship@@UBEIXZ (0x001DC910). The virtual
	  // spelling has no ledger row, so an /alternatename is unjudgeable here;
	  // forward into the pinned thunk instead of inventing a body.
	  virtual unsigned int AllowPlayer() const;

	Object *m_obj;
	Int m_flags;
	Bool m_match;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual ~Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

struct Rva0028C050Entry
{
	Object *object;
	UnsignedInt unknown04;
};

struct Rva0028C050ResultData
{
	std::vector<Rva0028C050Entry> entries;
	Rva0028C050Entry *current;
	Int references;
};

struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { std::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct BfmeWideResult
{
	Rva0028C050ResultData *value;

	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &);
	~BfmeWideResult()
	{
		if (--value->references == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(value);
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
	BfmeWideResult bfmeForwardWideC(int, int, int, int, int);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;


class GameLogic
{
public:
	void destroyObject(Object *object);
};

extern GameLogic *TheGameLogic;

class DelayedLuaEventList
{
	public:
	unsigned char m_data[0x4c];
};

class BfmeOwnerBR
{
public:
	void bfmeGo939B(int, Object *, DelayedLuaEventList *);
};

// VA 0x012F060C is TheLuaScriptEngine (data_rows.csv, defined in
// Team_updateState.cpp); BfmeOwnerBR is the address-derived view.
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;

class Object
{
public:
	unsigned char m_pad00[0x38];
	Coord3D m_position;
};

#include "../../../Include/GameLogic/Module/UpdateSleepTime.h"




// The vtable at the interface subobject (+0x10) points at the body below.
// Keeping this TU's receiver as that interface view reproduces the retail
// adjusted-this ABI; the concrete update fields are consequently at +0x10,
// +0x60, +0x64, and +0x65 from this receiver.
class DelayedLuaEventUpdate
{
public:
	virtual UpdateSleepTime update();

private:
	unsigned char m_pad04[0x0c];
	Int m_eventIndex;
	DelayedLuaEventList m_events;
	Int m_radius;
	Bool m_relationshipMode;
	Bool m_relationshipMatch;
};

// ?update@DelayedLuaEventUpdate@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime DelayedLuaEventUpdate::update()
{
	Object *object = *(Object **)((char *)this - 8);
	Int relationshipFlags = 2;
	if (m_relationshipMode)
		relationshipFlags = 6;
	if (m_relationshipMatch)
		relationshipFlags |= 1;

	BfmeWideResult iterator =
		(*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
			(int)&object->m_position, m_radius, 0,
			(int)PartitionFilterRelationship(object, relationshipFlags, false).link(
				Rva0025ED50RootFilter().link(
					&Rva0025ED50ObjectFilter(object))), 1);

	Object *other;
	while (iterator.next(other))
	{
		if (other == object)
			continue;
		((BfmeOwnerBR *)TheLuaScriptEngine)->bfmeGo939B(
			m_eventIndex, other, &m_events);
	}

	Object *destroyedObject = *(Object **)((char *)this - 8);
	TheGameLogic->destroyObject(destroyedObject);
	return UPDATE_SLEEP_NONE;
}
