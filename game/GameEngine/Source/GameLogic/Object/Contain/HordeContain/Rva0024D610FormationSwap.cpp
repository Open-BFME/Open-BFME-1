// ?rva0024D610@Rva0024D610Owner@@UAEXXZ
//
// Retail 0x0024D610 (902 bytes, ret 0): swaps the formation slots of horde members of the same
// template. It does so when the other member is nearer to this member's slot and this member is
// nearer to the other slot, with 0.3 of the distance gained counted in favour of the swap. The object layout is HordeContain's:
// module data +0x04, object +0x08, contain interface +0x20 (slot 65 returns the member list),
// member slot map +0x120, 16-byte slot records +0x12C. The body sits between HorseHordeContain's
// methods in retail, but nothing proves the owner or the name, so both keep the address. ECX
// arrives pointing at the +0xE4 interface, so it is written as an override of that interface.
//
// With fewer than two entries in the module data vector at +0x224 the members form pairs: only
// an odd slot and the even slot after it are compared. 0x002350C0 returns a slot's offset from
// the horde's centre, turned to the horde's facing.
// stlport
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <map>
#include <vector>
#include <math.h>
#define BFME_HAVE_COORD3D 1
#include "../../../../../../Libraries/Include/Lib/Coord3D.h"

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
	void *m_vtable;
	const Overridable *m_override;
};

#define OBJECT_TU_MEMBERS \
	int bfmeGetID() const { return m_id; } \
	__forceinline const Overridable *finalTemplate() const \
	{ \
		const Overridable *t = (const Overridable *)m_template; \
		if( !t ) \
			return 0; \
		if( t->m_override ) \
			return t->m_override->getFinalOverride(); \
		return t; \
	}
#include "../../object.h"

struct BfmeRva44E60Record
{
	BfmeRva44E60Record( const BfmeRva44E60Record &other );
	int m_dword00;
	float m_x04;
	float m_y08;
	float m_float0C;
};

class Rva00233F30
{
public:
	BfmeRva44E60Record rva002350c0( int index );
};

struct Rva00226FA0Less
{
	bool operator()( const int &left, const int &right ) const { return left < right; }
};

typedef _STL::list<Object *> ObjectList;

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
	virtual void unused( char (*)[ N ] ) = 0;
};
template <> class SlotRun<0>
{
};

struct Rva0024D610ModuleData
{
	unsigned char m_unmodelled_000[ 0x224 ];
	_STL::vector<void *> m_ranks;
};

class Rva0024D610Head
{
public:
	virtual void slot00();
	Rva0024D610ModuleData *m_moduleData;
	Object *m_object;
	unsigned char m_unmodelled_0C[ 0x20 - 0x0C ];
};

class Rva0024D610Contain : public SlotRun<65>
{
public:
	virtual const ObjectList *getContainedItemsList() const = 0;
	unsigned char m_unmodelled_24[ 0xE4 - 0x24 ];
};

class Rva0024D610Interface
{
public:
	virtual void rva0024D610() = 0;			// slot number not checked
	unsigned char m_unmodelled_E8[ 0x120 - 0xE8 ];
};

class Rva0024D610Owner : public Rva0024D610Head, public Rva0024D610Contain, public Rva0024D610Interface
{
public:
	virtual void rva0024D610();
	// The slot recorded for a member, or slot 0 when it has none.
	int slotOf( const Object *member )
	{
		int id = member->m_id;
		_STL::map<int, int, Rva00226FA0Less>::iterator it = m_slotOfMember.find( id );
		if( it != m_slotOfMember.end() )
			return (*it).second;
		return 0;
	}
	BfmeRva44E60Record slotRecord( int index ) { return ((Rva00233F30 *)this)->rva002350c0( index ); }

	_STL::map<int, int, Rva00226FA0Less> m_slotOfMember;
	_STL::vector<BfmeRva44E60Record> m_slots;
};

static inline float length2D( const Coord3D &v )
{
	return (float)sqrt( v.x * v.x + v.y * v.y );
}

void Rva0024D610Owner::rva0024D610()
{
	bool paired = false;
	if( m_moduleData->m_ranks.size() < 2 )
		paired = true;
	const ObjectList *members = getContainedItemsList();
	const Coord3D *center = &m_object->m_cachedPos;
	for( ObjectList::const_iterator it = members->begin(); it != members->end(); ++it )
	{
		Object *member = *it;
		int slot = slotOf( member );
		if( slot > m_slots.size() )
			return;
		if( paired && !( slot & 1 ) )
			continue;
		BfmeRva44E60Record record = slotRecord( slot );
		Coord3D slotPos;
		slotPos.x = record.m_x04 + center->x;
		slotPos.y = record.m_y08 + center->y;

		ObjectList::const_iterator other;
		if( paired )
			other = members->begin();
		else
		{
			other = it;
			++other;
		}
		for( ; other != members->end(); ++other )
		{
			Object *candidate = *other;
			if( candidate->finalTemplate() != member->finalTemplate() )
				continue;
			int otherSlot = slotOf( candidate );
			if( paired && ( ( otherSlot & 1 ) || otherSlot != slot + 1 ) )
				continue;
			if( otherSlot > m_slots.size() )
				continue;
			BfmeRva44E60Record otherRecord = slotRecord( otherSlot );
			Coord3D otherPos;
			otherPos.x = otherRecord.m_x04 + center->x;
			otherPos.y = otherRecord.m_y08 + center->y;

			Coord3D delta;
			delta.x = member->m_cachedPos.x;
			delta.y = member->m_cachedPos.y;
			delta.x -= slotPos.x;
			delta.y -= slotPos.y;
			float memberToSlot = length2D( delta );
			delta = candidate->m_cachedPos;
			delta.x -= slotPos.x;
			delta.y -= slotPos.y;
			float otherToSlot = length2D( delta );
			if( otherToSlot < memberToSlot )
			{
				delta = candidate->m_cachedPos;
				delta.x -= otherPos.x;
				delta.y -= otherPos.y;
				float otherToOther = length2D( delta );
				delta = member->m_cachedPos;
				delta.x -= otherPos.x;
				delta.y -= otherPos.y;
				float memberToOther = length2D( delta );
				if( memberToOther < otherToOther + ( memberToSlot - otherToSlot ) * 0.3f )
				{
					m_slotOfMember[ candidate->bfmeGetID() ] = slot;
					m_slotOfMember[ member->bfmeGetID() ] = otherSlot;
					slot = otherSlot;
				}
			}
		}
	}
}
