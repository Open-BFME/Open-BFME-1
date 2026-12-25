// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x00240C50, 562 bytes: fills the lowest vacant formation slot of a
// horde. Counterpart of the BFME 2 body ?rva00470B21@HordeContain@@UAE_NXZ
// (retail 0x00470B21 there): takes the lowest free slot, finds the rank limit in
// the module data's sorted rank list, picks the closest member that stands in a
// later slot of an allowed rank, moves it to the free slot and puts the slot it
// left on the free list. Returns false when nothing could be moved.
// The method's name is not known, so it stays address-derived.
// Offsets seen here: +0x04 module data (rank list +0x24C), +0x38 members,
// +0xE8 formation changed, +0x120 object id to slot, +0x12C slot positions,
// +0x138 free slots, +0x1D8 slot records (0x1C bytes, occupied flag at +0x10).
#define _STLP_NO_EXCEPTIONS 1
#include <functional>
#include <list>
#include <map>
#include <vector>

class Object
{
public:
	int getID() const { return m_id; }

private:
	char m_pad000[0x74];
	int m_id;	// +0x74
};

// ILT 0x0001F91F -> 0x00226FA0, the shared map<int, int> subscript.
struct Rva00226FA0Less : std::less<int> {};
typedef std::map<int, int, Rva00226FA0Less> Rva00240C50SlotMap;
namespace _STL
{
template<> int &map<int, int, Rva00226FA0Less>::operator[](const int &key);
}

// ILT 0x0000D517 -> 0x00224870, erase by key on the same tree. The call names the
// thunk because the map type of that body is not settled.
extern void j_0000d517();
class Rva00240C50SlotTree
{
public:
	unsigned int erase(const int &key)
	{
		typedef unsigned int (Rva00240C50SlotTree::*Erase)(const int &);
		union { void (*raw)(); Erase call; } u = { j_0000d517 };
		return (this->*u.call)(key);
	}
};

struct Rva00240C50Point
{
	float x, y;

	Rva00240C50Point(const Rva00240C50Point &other) : x(other.x), y(other.y) {}
	void sub(const Rva00240C50Point &other)
	{
		x -= other.x;
		y -= other.y;
	}
};

struct Rva00240C50Slot
{
	int m_rank;
	Rva00240C50Point m_position;
	int m_pad0C;
};

struct Rva00240C50Record
{
	char m_body[0x10];
	bool m_occupied;	// +0x10
	char m_pad11[0x1C - 0x11];
};

struct Rva00240C50ModuleData
{
	char m_pad000[0x24C];
	_STL::list<int> m_ranks;	// +0x24C, ascending
};

class Rva00240C50Horde
{
public:
	bool rva00240C50();

private:
	const Rva00240C50Point &getSlotPosition(int slot) const { return m_slots[slot].m_position; }
	void eraseMember(const Object *member) { ((Rva00240C50SlotTree *)&m_memberSlots)->erase(member->getID()); }

	void *m_vtable;
	const Rva00240C50ModuleData *m_moduleData;	// +0x004
	char m_pad008[0x38 - 0x08];
	_STL::list<Object *> m_members;	// +0x038
	char m_pad03C[0xE8 - 0x3C];
	bool m_formationChanged;	// +0x0E8
	char m_pad0E9[0x120 - 0xE9];
	Rva00240C50SlotMap m_memberSlots;	// +0x120
	_STL::vector<Rva00240C50Slot> m_slots;	// +0x12C
	_STL::list<int> m_freeSlots;	// +0x138
	char m_pad13C[0x1D8 - 0x13C];
	Rva00240C50Record *m_records;	// +0x1D8
};

static inline bool isWithinRank(const int &rank, const int &limit)
{
	return rank <= limit;
}

// ?rva00240C50@Rva00240C50Horde@@QAE_NXZ
bool Rva00240C50Horde::rva00240C50()
{
	if (m_freeSlots.empty())
		return false;

	int freeSlot = m_slots.size();
	_STL::list<int>::iterator freeEntry;
	for (_STL::list<int>::iterator it = m_freeSlots.begin(); it != m_freeSlots.end(); ++it)
	{
		if (*it < freeSlot)
		{
			freeSlot = *it;
			freeEntry = it;
		}
	}
	if ((unsigned)freeSlot >= m_slots.size())
		return false;

	int freeRank = m_slots[freeSlot].m_rank;
	int limit = 99;
	const _STL::list<int> *ranks = &m_moduleData->m_ranks;
	for (_STL::list<int>::const_iterator r = ranks->begin(); r != ranks->end(); ++r)
	{
		if (*r >= freeRank)
		{
			limit = *r;
			break;
		}
	}

	Object *best = 0;
	int bestRank = limit;
	float bestDistance = 99999.0f;
	for (_STL::list<Object *>::const_iterator m = m_members.begin(); m != m_members.end(); ++m)
	{
		Object *member = *m;
		const int &entry = m_memberSlots[member->getID()];
		int slot = entry;
		if (slot <= freeSlot)
			continue;

		int rank = m_slots[slot].m_rank;
		if (isWithinRank(rank, bestRank) && rank > freeRank)
		{
			Rva00240C50Point delta(getSlotPosition(freeSlot));
			delta.sub(Rva00240C50Point(getSlotPosition(slot)));
			float distance = delta.x * delta.x + delta.y * delta.y;
			if (distance < bestDistance)
			{
				best = member;
				bestRank = rank;
				bestDistance = distance;
			}
		}
	}

	if (best)
	{
		const int oldSlot = m_memberSlots[best->getID()];
		m_records[oldSlot].m_occupied = false;
		eraseMember(best);
		m_memberSlots[best->getID()] = freeSlot;
		m_records[freeSlot].m_occupied = true;
		m_freeSlots.erase(freeEntry);
		m_freeSlots.push_back(oldSlot);
		m_formationChanged = true;
		return true;
	}
	return false;
}
