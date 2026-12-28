// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// ShareExperienceBehavior's one interface method, retail 0x00205AC0, 630 bytes.
// It hands a scaled share of the experience it is given to every object in range
// that passes the filters and accepts experience points.
//
// The repository had this body as the class's destructor. It is slot 0 of the
// interface table 0x010A5FC0 that the constructor at 0x00205740 installs at +0x20
// (through ILT 0x000477E9), it takes one float, and it reads the module data and
// the object at this-0x1C and this-0x18. Its real name is not known: giveExperience
// fits the retail thunk table, but it was found by guessing. The BFME 2
// reference has the same method in ShareExperienceBehavior.cpp (rva00480093).
#define _STLP_NO_EXCEPTIONS 1
#include <vector>

#include "../../../../../Libraries/Include/Lib/Coord3D.h"

typedef bool Bool;
typedef float Real;
typedef int Int;
typedef unsigned int UnsignedInt;
#define NULL 0

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	void *_vptr;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	UnsignedInt getKindOfWord2() const { return m_kindof[2]; }
private:
	unsigned char m_pad[0xc0];
	UnsignedInt m_kindof[3];
};

enum KindOfType { KINDOF_59 = 0x59 };
enum { KINDOF_WORD2_BIT25_MASK = 0x02000000 };

template <class T> class OVERRIDE
{
public:
	const T *operator->() const
	{
		if (!m_overridable) return 0;
		return (const T *)m_overridable->getFinalOverride();
	}
	const T *operator*() const
	{
		if (!m_overridable) return 0;
		return (const T *)m_overridable->getFinalOverride();
	}
	operator const T *() const { return operator*(); }

	const T *m_overridable;
};

class Player;
class ExperienceTracker
{
public:
	Bool isAcceptingExperiencePoints() const;
	void addExperiencePoints(Real experienceGain, Bool a, Bool b, Bool c, Bool d);
};

class Thing
{
public:
	Bool isKindOf(KindOfType t) const;
	const ThingTemplate *getTemplate() const { return m_template; }
private:
	void *_vptr;
	OVERRIDE<ThingTemplate> m_template;
};

class Object : public Thing
{
public:
	Player *getControllingPlayer() const;
	const Coord3D *getPosition() const { return &m_position; }
	UnsignedInt getStatus98() const { return m_status98; }
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; }
private:
	unsigned char m_pad08[0x30];
	Coord3D m_position;
	unsigned char m_pad44[0x54];
	UnsignedInt m_status98;
	unsigned char m_pad9c[0x174];
	ExperienceTracker *m_experienceTracker;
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
class Rva002DC6D0Filter;
class Rva00265150RJFilter : public PartitionFilter
{
public:
	Rva00265150RJFilter(const Rva002DC6D0Filter *filter, Player *p, Bool match)
		: m_subobject(filter), m_player(p), m_match(match) {}
	virtual ~Rva00265150RJFilter() {}
	virtual bool Allow(const Object &) const;
	const Rva002DC6D0Filter *m_subobject;
	Player *m_player;
	Bool m_match;
};
class PartitionFilterSameMapStatus : public PartitionFilter
{
public:
	PartitionFilterSameMapStatus(Object *object) : m_object(object) {}
	virtual ~PartitionFilterSameMapStatus() {}
	
	protected: virtual bool Allow(const Object &) const;
	public:
	Object *m_object;
};
class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(Object *p, Int flags, Bool match)
		: m_object(p), m_flags(flags), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;
	Object *m_object;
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
class Rva00260180SelfFilter : public PartitionFilter
{
public:
	Rva00260180SelfFilter(Object *p) : m_object(p) {}
	virtual ~Rva00260180SelfFilter() {}
	virtual bool Allow(const Object &) const;
	Object *m_object;
};

struct SimpleObjectIteratorClump
{
	Object *m_object;
	Real m_distance;
};
struct BfmeObjectIterator
{
	_STL::vector<SimpleObjectIteratorClump> m_entries;
	SimpleObjectIteratorClump *m_cursor;
	Int m_refCount;
};
struct BfmeWideResult
{
	BfmeObjectIterator *m_mpo;
	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--m_mpo->m_refCount == 0)
			delete m_mpo;
	}
	Object *next()
	{
		if (m_mpo->m_cursor == m_mpo->m_entries.end())
			return NULL;
		return (m_mpo->m_cursor++)->m_object;
	}
};

enum IterOrderType { ITER_FASTEST = 0 };
class PartitionManager
{
public:
	BfmeWideResult iterate(const Coord3D *, Real, IterOrderType, PartitionFilter *, Bool);
};
// PartitionManager::iterate is the wrapper at 0x009F2960, whose row carries this stand-in name.
class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(int position, int radius, int order, int filter, int farthest);
};
extern PartitionManager *ThePartitionManager;

class GameLogic
{
public:
	Bool getFlag96() const { return m_flag96; }
private:
	unsigned char m_pad[0x96];
	Bool m_flag96;
};
extern GameLogic *TheGameLogic;

struct Rva00205A20Pos { Real x, y, z; };
struct Rva00205A20Thing;
struct Rva00205A20Owner
{
	Real method(const Rva00205A20Pos *, const Rva00205A20Thing *) const;
};

class ShareExperienceBehaviorModuleData
{
public:
	void *_vptr;
	UnsignedInt m_04;
	Real m_radius;
	UnsignedInt m_0c;
	Real m_scale;
	Rva002DC6D0Filter *m_filter14[1];
};

class ShareExperienceBehaviorFront
{
public:
	virtual ~ShareExperienceBehaviorFront();
	const ShareExperienceBehaviorModuleData *getData() const { return m_data; }
	Object *getObject() const { return m_object; }
private:
	const ShareExperienceBehaviorModuleData *m_data;
	Object *m_object;
	unsigned char m_pad[0x14];
};

class ShareExperienceBehaviorInterface
{
public:
	virtual void rva00205AC0(Real experience) = 0;
};

class ShareExperienceBehavior : public ShareExperienceBehaviorFront, public ShareExperienceBehaviorInterface
{
public:
	virtual void rva00205AC0(Real experience);
};

// ?rva00205AC0@ShareExperienceBehavior@@UAEXM@Z
void ShareExperienceBehavior::rva00205AC0(Real experience)
{
	const ShareExperienceBehaviorModuleData *data = getData();
	Object *object = getObject();
	if (!(data->m_scale > 0.0f) || (object->getStatus98() & 1) != 0)
		return;

	Bool isKind = object->isKindOf(KINDOF_59);
	BfmeWideResult iter = ((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
		(int)object->getPosition(), *(const int *)&data->m_radius, ITER_FASTEST,
		(int)Rva00260180SelfFilter(object)
			.link(&Rva0025ED50RootFilter())
			->link(&PartitionFilterRelationship(object, 4, false))
			->link(&PartitionFilterSameMapStatus(object))
			->link(&Rva00265150RJFilter((const Rva002DC6D0Filter *)&data->m_filter14, object->getControllingPlayer(), true)),
		false);
	// The block keeps the position copy after the filters are gone, as in retail.
	{
		Coord3D pos = *object->getPosition();
		Object *other;
		while ((other = iter.next()) != NULL)
		{
			if (isKind && !TheGameLogic->getFlag96()
				&& (other->getTemplate()->getKindOfWord2() & KINDOF_WORD2_BIT25_MASK) != 0)
				continue;
			ExperienceTracker *tracker = other->getExperienceTracker();
			if (tracker == NULL || !tracker->isAcceptingExperiencePoints())
				continue;
			experience = reinterpret_cast<const Rva00205A20Owner *>(this)->method(
					(const Rva00205A20Pos *)&pos, (const Rva00205A20Thing *)other) * (experience * data->m_scale);
			if (experience > 0.0f)
				tracker->addExperiencePoints(experience, true, true, true, false);
		}
	}
}

// Slot 1 of the retail table 0x01095724 holds this ILT; see the pin.
#pragma comment(linker, "/alternatename:?Allow@Rva00260180SelfFilter@@UBE_NABVObject@@@Z=?j_00045f02@@YAXXZ")
