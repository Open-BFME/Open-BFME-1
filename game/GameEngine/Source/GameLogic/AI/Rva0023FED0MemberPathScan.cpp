// ?scan@Rva0023FED0MemberScanBase@@QAEXPAV?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@00@Z
// Sorts the members of a list by the state of their paths. A member with no
// path, or one that already stands at the end point, is fine; one whose next
// waypoint is gone from the map goes into a second list, and one whose path
// has lost a waypoint into a third.
//
// The list of Object pointers sits at this-0xAC, a secondary base whose class
// is not known, so the names stay address-derived. Object+0x74 and +0x204 are
// layout-witnessed, AIUpdateInterface+0x140 is m_path.
// cl: /DNDEBUG /MD /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source/GameLogic/Object
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <list>

enum ObjectID { INVALID_OBJECT_ID = 0 };

#include "../../../Include/Common/ScalarTypes.h"

typedef UnsignedInt WaypointID;
static const WaypointID INVALID_WAYPOINT_ID = 0x7fffffff;

class TerrainLogic
{
public:
	virtual void bfmeSlot00();
	virtual void bfmeSlot01();
	virtual void bfmeSlot02();
	virtual void bfmeSlot03();
	virtual void bfmeSlot04();
	virtual void bfmeSlot05();
	virtual void bfmeSlot06();
	virtual void bfmeSlot07();
	virtual void bfmeSlot08();
	virtual void bfmeSlot09();
	virtual void bfmeSlot10();
	virtual void bfmeSlot11();
	virtual void bfmeSlot12();
	virtual void bfmeSlot13();
	virtual void bfmeSlot14();
	virtual void bfmeSlot15();
	virtual void bfmeSlot16();
	virtual void bfmeSlot17();
	virtual void bfmeSlot18();
	virtual void bfmeSlot19();
	virtual void bfmeSlot20();
	virtual void bfmeSlot21();
	virtual void bfmeSlot22();
	virtual void bfmeSlot23();
	virtual void bfmeSlot24();
	virtual void bfmeSlot25();
	virtual void bfmeSlot26();
	virtual void bfmeSlot27();
	virtual void bfmeSlot28();
	virtual void bfmeSlot29();
	virtual void bfmeSlot30();
	virtual void bfmeSlot31();
	virtual void *getWaypointByID(WaypointID waypointID);
};

extern TerrainLogic *TheTerrainLogic;

class Object;
class Rva001B7200Locomotor;

// The record Path::computePointOnPath fills (Locomotor_rva001B7200.cpp).
struct Rva001B7200PathPoint
{
	Real m_real00;
	Real m_coord04[3];
	Real m_real10[3];
	Int m_layer;
	WaypointID m_waypointId;

	Bool isAtPoint() const
	{
		return m_coord04[0] == m_real10[0] && m_coord04[1] == m_real10[1]
			&& m_coord04[2] == m_real10[2];
	}
};

class Path
{
public:
	Bool bfmeHasMissingWaypoint(void) const;
	void computePointOnPath(Object *object, Rva001B7200Locomotor *locomotor,
		Rva001B7200PathPoint *out, Bool flag);
};

#define BFME_HAVE_OBJECTID 1
#define OBJECT_TU_MEMBERS ObjectID getID() const { return m_id; }
#include "object.h"

class AIUpdateInterface
{
public:
	char m_pad000[0x140];
	Path *m_path;
	char m_pad144[0x1cc - 0x144];
	Rva001B7200Locomotor *m_curLocomotor;
};

typedef _STL::vector<ObjectID> ObjectIDVector;
typedef _STL::list<Object *> MemberList;

// Retail expands push_back in place for the third list and calls 0x00152780 for
// the other two.
extern "C" void __identifier("?push_back@?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAEXABW4ObjectID@@@Z")() throw(...);

struct ObjectIDAppender
{
	void append(const ObjectID &id)
	{
		union { void (*symbol)(); void (ObjectIDAppender::*member)(const ObjectID &); } call;
		call.symbol = &__identifier("?push_back@?$vector@W4ObjectID@@V?$allocator@W4ObjectID@@@_STL@@@_STL@@QAEXABW4ObjectID@@@Z");
		(this->*call.member)(id);
	}
};

static void append(ObjectIDVector *ids, const ObjectID &id)
{
	((ObjectIDAppender *)ids)->append(id);
}

class Rva0023FED0MemberScanBase
{
public:
	void scan(ObjectIDVector *missingWaypoint, ObjectIDVector *lookupFailed,
		ObjectIDVector *ok);

private:
	MemberList *getMembers() { return (MemberList *)((char *)this - 0xac); }
};

void Rva0023FED0MemberScanBase::scan(ObjectIDVector *missingWaypoint,
	ObjectIDVector *lookupFailed, ObjectIDVector *ok)
{
	for (MemberList::iterator it = getMembers()->begin();
		it != getMembers()->end(); ++it)
	{
		Object *member = *it;
		if (!member)
			continue;

		AIUpdateInterface *ai = member->m_ai;
		if (!ai)
			continue;

		Path *path = ai->m_path;
		Rva001B7200PathPoint point;
		if (!path)
		{
			ok->push_back(member->getID());
			continue;
		}

		path->computePointOnPath(member, ai->m_curLocomotor, &point, false);
		if (point.isAtPoint())
		{
			ok->push_back(member->getID());
			continue;
		}

		WaypointID id = point.m_waypointId;
		if (id != INVALID_WAYPOINT_ID && !TheTerrainLogic->getWaypointByID(id))
			append(lookupFailed, member->getID());
		else if (path->bfmeHasMissingWaypoint())
			append(missingWaypoint, member->getID());
		else
			append(ok, member->getID());
	}
}
