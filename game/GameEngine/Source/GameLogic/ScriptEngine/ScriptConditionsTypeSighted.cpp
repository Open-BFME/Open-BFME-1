// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x0032CFC0 (659 B): ScriptConditions::evaluateTypeSighted. For each
// player in the parameter's mask it asks the partition manager for that player's
// objects inside the named unit's vision range and returns true when one of them
// is of the given type or type list. Zero Hour's condition with BFME's player
// masks and filter chain; BFME 2 has the same body at 0x003EA3AB.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/DistanceCalculationType.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "ascii_string.h"

class Object;
class Player;
class Parameter;

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *_vptr;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	const AsciiString &getName() const { return m_name; }

private:
	UnsignedByte m_unmodelled08[0x18];
	AsciiString m_name;
};

class Thing
{
public:
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl == 0)
			return 0;
		if (tmpl->m_nextOverride)
			tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}
	const Coord3D *getPosition() const { return &m_cachedPos; }

private:
	void *_vptr;
	const ThingTemplate *m_template;
	UnsignedByte m_transform[0x30];
	Coord3D m_cachedPos;
};

class Object : public Thing
{
public:
	Real getVisionRange() const;
};

class PlayerList
{
public:
	Player *getEachPlayerFromMask(UnsignedShort &mask);
};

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
	Rva0025ED50ObjectFilter(Object *object) : m_object(object) {}
	virtual bool Allow(const Object &) const;

	Object *m_object;
};

class Rva001DCBB0Filter : public PartitionFilter
{
public:
	Rva001DCBB0Filter(Object *object, unsigned char match);
	virtual bool Allow(const Object &) const;

	Player *m_player;
	unsigned char m_match;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

class PartitionFilterPlayer : public PartitionFilter
{
public:
	PartitionFilterPlayer(const Player *player, Bool match)
		: m_player(player), m_match(match) {}

protected:
	
	protected: virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;
	public:

public:
	const Player *m_player;
	Bool m_match;
};

struct SimpleObjectIteratorClump
{
	Object *m_object;
	Int m_distanceBits;
};

struct SimpleObjectIterator
{
	_STL::vector<SimpleObjectIteratorClump> m_entries;
	SimpleObjectIteratorClump *m_cursor;
	Int m_refCount;
};

// The owning result of a range query: a pointer to the counted iterator.
struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { _STL::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct SimpleObjectIteratorHandle
{
	SimpleObjectIterator *m_mpo;
	SimpleObjectIteratorHandle();
	SimpleObjectIteratorHandle(const SimpleObjectIteratorHandle &that);
	~SimpleObjectIteratorHandle()
	{
		if (--m_mpo->m_refCount == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(m_mpo);
	}

	Object *next() const
	{
		if (m_mpo->m_cursor == m_mpo->m_entries.end())
			return 0;
		SimpleObjectIteratorClump *cursor = m_mpo->m_cursor;
		Object *object = cursor->m_object;
		++cursor;
		m_mpo->m_cursor = cursor;
		return object;
	}
};

struct BfmeWideResult
{
	SimpleObjectIterator *m_mpo;
	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--m_mpo->m_refCount == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(m_mpo);
	}

	Object *next() const
	{
		if (m_mpo->m_cursor == m_mpo->m_entries.end())
			return 0;
		SimpleObjectIteratorClump *cursor = m_mpo->m_cursor;
		Object *object = cursor->m_object;
		++cursor;
		m_mpo->m_cursor = cursor;
		return object;
	}
};

class PartitionManager;
class BfmeWideForwardC
{
private:
	UnsignedByte m_pad[0x0c];
	void *m_source;

public:
	BfmeWideResult bfmeForwardWideC(Int a, Real b, Int c, Int d, Int e);
};

extern PartitionManager *ThePartitionManager;

class ScriptEngine
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual Object *getUnitNamed(Parameter *parameter) = 0;	// slot 26, vtable+0x68

	/// address-derived name -- forwards to TheScriptEngine's virtual at +0x4C
	UnsignedShort unidentified_0034DB40(Parameter *parameter);
};

class ObjectTypes
{
public:
	ObjectTypes();
	virtual ~ObjectTypes();
	Bool isInSet(const AsciiString &name) const;

private:
	void *m_listName;
	void *m_objTypesBegin;
	void *m_objTypesEnd;
	void *m_objTypesCap;
};

class ObjectTypesTemp
{
public:
	ObjectTypes *m_types;
	ObjectTypesTemp();
	~ObjectTypesTemp()
	{
		if (m_types)
			delete m_types;
	}
};

// The 106-byte constructor at retail 0x002ED6C0, visible so the caller keeps
// retail's registers (as in ScriptConditionsCastleObjectTypes.cpp).
inline __declspec(noinline) ObjectTypesTemp::ObjectTypesTemp() : m_types(0)
{
	m_types = new ObjectTypes;
}

extern ScriptEngine *TheScriptEngine;
extern PlayerList *ThePlayerList;

class ScriptConditions
{
protected:
	Bool evaluateTypeSighted(Parameter *pItemParm, Parameter *pTypeParm, Parameter *pPlayerParm);
	static void objectTypesFromParam(Parameter *, ObjectTypes *);
};

Bool ScriptConditions::evaluateTypeSighted(Parameter *pItemParm,
	Parameter *pTypeParm, Parameter *pPlayerParm)
{
	Object *theObj = TheScriptEngine->getUnitNamed(pItemParm);
	if (!theObj)
		return false;

	UnsignedShort mask = TheScriptEngine->unidentified_0034DB40(pPlayerParm);
	while (mask)
	{
		Player *player = ThePlayerList->getEachPlayerFromMask(mask);
		ObjectTypesTemp types;
		objectTypesFromParam(pTypeParm, types.m_types);
		BfmeWideResult hits = ((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
			(Int)theObj->getPosition(), theObj->getVisionRange(), FROM_CENTER_2D,
			(Int)PartitionFilterPlayer(player, true).link(
				Rva0025ED50RootFilter().link(
				Rva001DCBB0Filter(theObj, 0).link(
				&Rva0025ED50ObjectFilter(theObj)))),
			0);
		Object *them;
		while ((them = hits.next()) != 0)
		{
			if (types.m_types->isInSet(them->getTemplate()->getName()))
				return true;
		}
	}
	return false;
}
