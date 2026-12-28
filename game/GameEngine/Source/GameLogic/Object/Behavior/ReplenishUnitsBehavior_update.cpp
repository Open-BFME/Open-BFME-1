// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Include
//
// ReplenishUnitsBehavior::update, retail 0x00204B50, 628 bytes.
//
// Sleeps for good unless the behavior's upgrade is active and the object is alive.
// When no living enemy stands within the block radius, the closest unit of the same
// player that has the wanted status, but not status 49, is replenished.
//
// Reference: the BFME 2 body in Open-BFME-2 ReplenishUnitsBehavior.cpp. The bodies of
// link and of the two-mask filter constructor stay visible, because retail reuses the
// stack slots of the temporaries whose addresses go to them.

#include <string.h>
#include "Lib/Coord3D.h"

typedef bool Bool;
typedef int Int;
typedef float Real;

enum UpdateSleepTime
{
	UPDATE_SLEEP_FOREVER = 0x3fffffff
};

class Player;

class ContainModuleInterface
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual void *slot26();										// +0x68
};

class Object
{
public:
	Player *getControllingPlayer() const;

	unsigned char m_pad000[0x38];
	Coord3D m_position;											// +0x38
	unsigned char m_pad044[0x1FC - 0x44];
	ContainModuleInterface *m_contain;							// +0x1FC
	unsigned char m_pad200[0x344 - 0x200];
	Bool isDead() const { return (m_privateStatus & 1) != 0; }
	const Coord3D *getPosition() const { return &m_position; }
	unsigned char m_privateStatus;								// +0x344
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

class Rva001DCBB0Filter : public PartitionFilter
{
public:
	virtual bool Allow(const Object &) const;
	Rva001DCBB0Filter(Object *object, unsigned char match);
	virtual ~Rva001DCBB0Filter() {}

	Player *m_player;
	unsigned char m_match;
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
	virtual bool Allow(const Object &) const; virtual unsigned int AllowPlayer() const;

	Object *m_object;
	Int m_flags;
	Bool m_match;
};

class Rva00204360VptrZeroObject : public PartitionFilter
{
public:
	Rva00204360VptrZeroObject(void *contain, unsigned char match)
		: m_contain(contain), m_match(match) {}
	virtual ~Rva00204360VptrZeroObject() {}
	virtual bool Allow(const Object &) const;

	void *m_contain;
	unsigned char m_match;
};

class Rva0016A9F0FunctorValueWrapper : public PartitionFilter
{
public:
	explicit Rva0016A9F0FunctorValueWrapper(void *player) : m_player(player) {}
	virtual ~Rva0016A9F0FunctorValueWrapper() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;

	void *m_player;
};

struct VptrZeroBlock12
{
	VptrZeroBlock12() {}
	VptrZeroBlock12 &set(int bit)
	{
		m_bits[bit >> 5] |= 1u << (bit & 31);
		return *this;
	}
	VptrZeroBlock12 &reset()
	{
		memset(m_bits, 0, sizeof(m_bits));
		return *this;
	}
	unsigned int m_bits[3];
};

class Rva001FC280VptrZeroBlockObject : public PartitionFilter
{
public:
	virtual bool Allow(const Object &) const;
	Rva001FC280VptrZeroBlockObject(const VptrZeroBlock12 &first, const VptrZeroBlock12 &second) throw();
	virtual ~Rva001FC280VptrZeroBlockObject() {}

	VptrZeroBlock12 m_first;
	VptrZeroBlock12 m_second;
};

inline __declspec(noinline) Rva001FC280VptrZeroBlockObject::Rva001FC280VptrZeroBlockObject(
	const VptrZeroBlock12 &first, const VptrZeroBlock12 &second) throw()
	: m_first(first), m_second(second)
{
}

inline __declspec(noinline) PartitionFilter *PartitionFilter::link(PartitionFilter *next)
{
	PartitionFilter *cur;
	for (cur = this; cur->m_next; cur = cur->m_next)
		;
	cur->m_next = next;
	return this;
}
class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *position, Real range, Int distanceType, PartitionFilter *filter);
};

extern PartitionManager *ThePartitionManager;
extern "C" Real __identifier("?g_rva01075350@@3MB");
#define g_bfmeDefaultBR __identifier("?g_rva01075350@@3MB")

class BfmeThingEQW;
class BfmeHostEQW
{
public:
	void bfmeGoEQW(BfmeThingEQW *thing);
};

struct ReplenishUnitsBehaviorModuleData
{
	unsigned char m_pad00[0x70];
	Real m_replenishRadius;										// +0x70
	Real m_blockRadius;											// +0x74
	unsigned char m_pad78[4];
	VptrZeroBlock12 m_kindOf;									// +0x7C
	unsigned int m_sleep88;										// +0x88
	unsigned char m_pad8C;
	Bool m_needsContain;										// +0x8D
};

class ReplenishUnitsBehaviorPrimary
{
public:
	virtual void slot00();

	const ReplenishUnitsBehaviorModuleData *m_moduleData;		// +0x04
	Object *m_object;											// +0x08
	void *m_unmodelled0C;
};

class ReplenishUnitsBehaviorUpdateIface
{
public:
	virtual UpdateSleepTime update() = 0;

	unsigned char m_pad04[0xC];
};

class ReplenishUnitsBehaviorSpawnIface
{
public:
	virtual Bool isActive() = 0;
};

class ReplenishUnitsBehavior : public ReplenishUnitsBehaviorPrimary,
	public ReplenishUnitsBehaviorUpdateIface,
	public ReplenishUnitsBehaviorSpawnIface
{
public:
	virtual UpdateSleepTime update();
};

// ?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime ReplenishUnitsBehavior::update()
{
	ReplenishUnitsBehaviorPrimary *self = this;
	const ReplenishUnitsBehaviorModuleData *data = m_moduleData;
	Object *object = m_object;

	if (!static_cast<ReplenishUnitsBehavior *>(self)->isActive() || object->isDead())
		return UPDATE_SLEEP_FOREVER;

	void *contain = 0;
	if (data->m_needsContain)
	{
		ContainModuleInterface *c = object->m_contain;
		if (!c || !(contain = c->slot26()))
			return UPDATE_SLEEP_FOREVER;
	}

	Bool clear = data->m_blockRadius == g_bfmeDefaultBR ||
		ThePartitionManager->getClosestObject(object->getPosition(),
			data->m_blockRadius, 0,
			PartitionFilterRelationship(object, 1, false).link(
				Rva0025ED50RootFilter().link(
					Rva0025ED50ObjectFilter(object).link(
						&Rva001DCBB0Filter(object, false))))) == 0;
	if (clear)
	{
		Object *found = ThePartitionManager->getClosestObject(object->getPosition(),
			data->m_replenishRadius, 0,
			Rva0016A9F0FunctorValueWrapper(object->getControllingPlayer()).link(
				Rva001FC280VptrZeroBlockObject(data->m_kindOf, VptrZeroBlock12().reset().set(49)).link(
					Rva0025ED50RootFilter().link(
						Rva0025ED50ObjectFilter(object).link(
							&Rva00204360VptrZeroObject(contain, true))))));
		if (found)
			((BfmeHostEQW *)self)->bfmeGoEQW((BfmeThingEQW *)found);
	}
	return (UpdateSleepTime)data->m_sleep88;
}

// Slot 1 of the retail vtable 0x010A5AAC; see the pin.
#pragma comment(linker, "/alternatename:?Allow@Rva00204360VptrZeroObject@@UBE_NABVObject@@@Z=?j_0004a7b4@@YAXXZ")
