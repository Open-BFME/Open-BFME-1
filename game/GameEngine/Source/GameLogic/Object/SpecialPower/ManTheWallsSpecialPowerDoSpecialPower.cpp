// cl: /DNDEBUG /MD /EHsc
// stlport
//
// Two members of the "man the walls" special power.
//
// Retail 0x00262570 (630 bytes, RET 4 at +0x273): doSpecialPower.  It collects
// the wall groups, hands every matching object to a group, and orders each
// group that got any.  The matched constructor 0x00260600 installs the table
// 0x010B5D30 at +0x10, whose slot 11 reaches this body through ILT 0x000197EA;
// the thunk table confirms this decorated name.  Control flow follows
// ManTheWallsSpecialPower::doSpecialPower in open-bfme-2.
//
// Retail 0x00260E80 (123 bytes): apply, the order for one group.  It makes a
// temporary AIGroup, adds the group's objects, applies a zero-command packet at
// object+0x38 and destroys the group.  Its owner keeps a neutral name.  The
// four thunks are called through typed member pointers, so that no alias or
// pin is needed.
//
// They share a file because retail keeps the entry's vector start in EDI up to
// the apply call and reads it again after it: the compiler has to see apply's
// body.  For the same reason _Vector_base's constructor must not be declared
// here without its body.
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#include <vector>

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;

class Object;
class Rva002622D0Subject;


template <int N> class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };
	BitFlags(BogusInitType, Int bit)
	{
		for (Int i = 0; i < (N + 31) / 32; ++i)
			m_bits[i] = 0;
		m_bits[bit >> 5] |= 1u << (bit & 31);
	}
	UnsignedInt m_bits[(N + 31) / 32];
};
typedef BitFlags<192> KindOfMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;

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

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	__declspec(noinline) PartitionFilterAcceptByKindOf(const KindOfMaskType &mustBeSet, const KindOfMaskType &mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual ~PartitionFilterAcceptByKindOf() {}
	virtual bool Allow(const Object &) const;
	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

class Rva0025ED50ObjectFilter : public PartitionFilter
{
public:
	explicit Rva0025ED50ObjectFilter(Object *object) : m_object(object) {}
	virtual ~Rva0025ED50ObjectFilter() {}
	virtual bool Allow(const Object &) const;
	Object *m_object;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual ~Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(Object *object, Int flags, Bool match)
		: m_object(object), m_flags(flags), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;
	Object *m_object;
	Int m_flags;
	Bool m_match;
};

struct BfmeResultEntry
{
	Object *m_object;
	UnsignedInt word04;
};

struct BfmeResultData
{
	std::vector<BfmeResultEntry> m_entries;
	BfmeResultEntry *m_current;
	Int m_references;
};

struct BfmeResultA
{
	BfmeResultData *value;
	BfmeResultA();
	BfmeResultA(const BfmeResultA &that);
	~BfmeResultA()
	{
		if (--value->m_references == 0)
			delete value;
	}
};

class BfmeResultForwardB
{
public:
	BfmeResultA bfmeForwardResultB(Int filter);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;

struct Gen00261FC0Elem
{
	Object *m_object;
	std::vector<Rva002622D0Subject *> m_members;
};

namespace _STL
{
	template <>
	vector<Gen00261FC0Elem, allocator<Gen00261FC0Elem> >::~vector();
}

struct Rva002622D0Entry;
class Rva002622D0Owner
{
public:
	Bool collectAt002622D0(std::vector<Rva002622D0Entry> *groups);
};

struct Rva00261F40Iterator;
class Rva00261F40Owner
{
public:
	void distribute(void *groups, Rva00261F40Iterator *iterator);
};

class AIGroup
{
};

class AI
{
};

struct Rva00260E80Packet
{
	void *first;
	unsigned char flag;
	void *objectA;
	void *objectB;
};

struct Rva00260E80Input
{
	void *object;
	void **begin;
	void **end;
};

extern AI *TheAI;
extern void j_0003b570( void );
extern void j_0002b7e2( void );
extern void j_00048c43( void );
extern void j_00015f69( void );

typedef AIGroup *(AI::*Rva00260E80CreateCall)( void );
typedef void (AIGroup::*Rva00260E80AddCall)( void * );
typedef void (AIGroup::*Rva00260E80ApplyCall)(
	Rva00260E80Packet *, Int );
typedef void (AI::*Rva00260E80DestroyCall)( AIGroup * );

class Rva00260E80Owner
{
public:
	void apply( Rva00260E80Input &input );
};

void Rva00260E80Owner::apply( Rva00260E80Input &input )
{
	union
	{
		void *asVoid;
		Rva00260E80CreateCall asMember;
	} createCast;
	createCast.asVoid = (void *)j_0003b570;
	AIGroup *group = (TheAI->*createCast.asMember)();
	if ( group == 0 )
		return;

	Rva00260E80Input *group_entry = &input;
	void **current = group_entry->begin;
	union
	{
		void *asVoid;
		Rva00260E80AddCall asMember;
	} addCast;
	addCast.asVoid = (void *)j_0002b7e2;
	while ( current != input.end )
	{
		(group->*addCast.asMember)( *current );
		++current;
	}

	Rva00260E80Packet packet;
	packet.first = (char *)input.object + 0x38;
	packet.flag = 0;
	packet.objectA = 0;
	packet.objectB = 0;
	union
	{
		void *asVoid;
		Rva00260E80ApplyCall asMember;
	} applyCast;
	applyCast.asVoid = (void *)j_00048c43;
	(group->*applyCast.asMember)( &packet, 0 );

	union
	{
		void *asVoid;
		Rva00260E80DestroyCall asMember;
	} destroyCast;
	destroyCast.asVoid = (void *)j_00015f69;
	(TheAI->*destroyCast.asMember)( group );
}

template <int N> class ManTheWallsSlots : public ManTheWallsSlots<N - 1>
{
public:
	virtual void slot(char (*)[N]) = 0;
};
template <> class ManTheWallsSlots<0> {};

class SpecialPowerModuleInterface : public ManTheWallsSlots<11>
{
private:
	virtual void doSpecialPower(UnsignedInt commandOptions) = 0;	// slot 11
};

class ManTheWallsSpecialPowerPrimary
{
public:
	virtual void primarySlot0();
	void *m_moduleData;
	Object *m_object;
	UnsignedInt m_word0C;
};

class ManTheWallsSpecialPower : public ManTheWallsSpecialPowerPrimary, public SpecialPowerModuleInterface
{
private:
	virtual void doSpecialPower(UnsignedInt commandOptions);
};

void ManTheWallsSpecialPower::doSpecialPower(UnsignedInt commandOptions)
{
	std::vector<Gen00261FC0Elem> entries;
	if (((Rva002622D0Owner *)this)->collectAt002622D0((std::vector<Rva002622D0Entry> *)&entries))
	{
		Object *object = m_object;
		BfmeResultA hits = ((BfmeResultForwardB *)ThePartitionManager)->bfmeForwardResultB((Int)
			PartitionFilterRelationship(object, 4, false).link(&Rva0025ED50RootFilter())->link(
				Rva0025ED50ObjectFilter(object).link(&PartitionFilterAcceptByKindOf(
					KindOfMaskType(KindOfMaskType::kInit, 108), KINDOFMASK_NONE))));
		((Rva00261F40Owner *)this)->distribute(&entries, (Rva00261F40Iterator *)&hits);
		for (Gen00261FC0Elem *it = entries.begin(); it != entries.end(); ++it)
		{
			Gen00261FC0Elem entry(*it);
			if (entry.m_members.size() > 0)
				((Rva00260E80Owner *)this)->apply(*(Rva00260E80Input *)&entry);
		}
	}
}
