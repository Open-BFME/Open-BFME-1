// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x00240B10, 247 bytes: HordeContain::removeMemberFromHorde, slot of
// the horde interface that HordeContain carries at +0xE4. The thunk table
// confirms the name; the BFME 2 body is ?removeMemberFromHorde@HordeContain@@
// (retail 0x00470717 there).
// A member that is neither of the two tracked ids and not of kind 11 gives its
// formation slot back to the free list. Its id then leaves the slot map and the
// id set, it is taken out of the container, and the remaining members move up
// until no slot can be filled. An empty horde destroys its own object.
#define _STLP_NO_EXCEPTIONS 1
#include <functional>
#include <list>
#include <map>

#define BFME_HAVE_OBJECTID 1
enum ObjectID { INVALID_OBJECT_ID = 0 };
enum KindOfType { KINDOF_11 = 11 };
#define THING_TU_MEMBERS \
	bool isKindOf(KindOfType type) const;
#define OBJECT_TU_MEMBERS \
	const ObjectID getID() const { return m_id; } \
	void setProducer(const Object *producer);
#include "GameLogic/Object/object.h"

class GameLogic
{
public:
	void destroyObject(Object *object);
};
extern GameLogic *TheGameLogic;

// ILT 0x0001F91F -> 0x00226FA0, the shared map<int, int> subscript.
struct Rva00226FA0Less : std::less<int> {};
typedef std::map<int, int, Rva00226FA0Less> Rva00240B10SlotMap;
namespace _STL
{
template<> int &map<int, int, Rva00226FA0Less>::operator[](const int &key);
}

// ILT 0x0000D517 -> 0x00224870, erase by key on the same tree. The call names the
// thunk because the map type of that body is not settled.
extern void j_0000d517();
class Rva00240B10SlotTree
{
public:
	unsigned int erase(const int &key)
	{
		typedef unsigned int (Rva00240B10SlotTree::*Erase)(const int &);
		union { void (*raw)(); Erase call; } u = { j_0000d517 };
		return (this->*u.call)(key);
	}
};

// ILT 0x0001EB1E -> 0x0023DC00, erase by key on the id set.
extern void j_0001eb1e();
class Rva00240B10IDSet
{
public:
	bool empty() const { return m_size == 0; }
	void erase(const int &key)
	{
		typedef unsigned int (Rva00240B10IDSet::*Erase)(const int &);
		union { void (*raw)(); Erase call; } u = { j_0001eb1e };
		(this->*u.call)(key);
	}

private:
	void *m_header;
	int m_size;
	int m_compare;
};

template <int N> class Slots00240B10 : public Slots00240B10<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};
template <> class Slots00240B10<0> {};

// +0x000
class Primary00240B10 : public Slots00240B10<34>
{
public:
	virtual bool fillFormationSlot();	// slot 34, 0x00240C50
	void *m_moduleData;	// +0x04
	Object *m_object;	// +0x08
	char m_pad0C[0x1C - 0x0C];
};

// +0x020
class Secondary00240B10 : public Slots00240B10<36>
{
public:
	virtual void onMemberRemoved(Object *member, bool flag);	// slot 36
	char m_pad024[0x38 - 0x24];
	_STL::list<Object *> m_members;	// +0x038
	char m_pad03C[0xE4 - 0x3C];
};

// +0x0E4
class Rva00240B10HordeInterface
{
public:
	virtual void removeMemberFromHorde(Object *member);
};

class HordeContain : public Primary00240B10, public Secondary00240B10,
	public Rva00240B10HordeInterface
{
public:
	virtual bool fillFormationSlot();
	virtual void onMemberRemoved(Object *member, bool flag);
	virtual void removeMemberFromHorde(Object *member);

private:
	bool isTracked(ObjectID id) const { return m_trackedID1B4 == id || m_trackedID1BC == id; }
	void eraseSlot(const Object *member) { ((Rva00240B10SlotTree *)&m_memberSlots)->erase(member->getID()); }

	// The at### names count from the horde interface at +0xE4.
	char at000[0x114 - 0xE8];
	Rva00240B10IDSet m_ids;	// +0x114
	Rva00240B10SlotMap m_memberSlots;	// +0x120
	char at048[0x138 - 0x12C];
	_STL::list<int> m_freeSlots;	// +0x138
	char at058[0x1B4 - 0x13C];
	ObjectID m_trackedID1B4;
	int m_pad1B8;
	ObjectID m_trackedID1BC;
};

// ?removeMemberFromHorde@HordeContain@@UAEXPAVObject@@@Z
void HordeContain::removeMemberFromHorde(Object *member)
{
	ObjectID id = member->getID();
	if (!isTracked(id))
	{
		if (!member->isKindOf(KINDOF_11))
		{
			int key = id;
			m_freeSlots.push_front(m_memberSlots[key]);
		}
	}
	eraseSlot(member);
	m_ids.erase(member->getID());
	onMemberRemoved(member, false);
	member->setProducer(0);

	bool filled;
	do
	{
		filled = fillFormationSlot();
	} while (filled);

	if (m_members.empty() && m_ids.empty())
		TheGameLogic->destroyObject(m_object);
}
