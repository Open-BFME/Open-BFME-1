// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Include
// stlport
//
// ?rva002850A0@BannerCarrierUpdate@@QAEXXZ @ 0x002850A0
//
// The banner carrier's replenish scan: of the hordes its player owns within
// ScanHordeDistance, one that has room gets a new member at its own transform,
// with the UnitSpawnFX. The scan stops after the first unless
// ReplenishAllNearbyHordes is set.
//
// Donor: BFME 2's BannerCarrierUpdate::rva004973CF (open-bfme-2,
// BannerCarrierUpdate.cpp).

#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#include <bitset>
#include <vector>

#include "Lib/Coord3D.h"

class FXList;
class Object;
class Player;

class Matrix3D
{
	float m_rows[12];
};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit };
	BitFlags(BogusInitType, int bit) { m_bits.set(bit); }

private:
	_STL::bitset<NUMBITS> m_bits;
};

extern const BitFlags<192> KINDOFMASK_NONE;

class FXList
{
public:
	static void doFXObj(const FXList *fx, const Object *primary, const Object *secondary);
};

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	// The body has to be in sight (0x009F2AE0): it tells the compiler that the
	// call leaves this object's members alone.
	__declspec(noinline) PartitionFilter *link(PartitionFilter *next)
	{
		m_next = next;
		return this;
	}

private:
	PartitionFilter *m_next;
};

class PartitionFilterPlayerAffiliation : public PartitionFilter
{
public:
	PartitionFilterPlayerAffiliation(const Player *player, unsigned int affiliation, bool match)
		: m_player(player), m_affiliation(affiliation), m_match(match) {}
	virtual ~PartitionFilterPlayerAffiliation() {}
	
	protected: virtual bool Allow(const Object &) const;
	
	protected: virtual unsigned int AllowPlayer() const;
	public:

private:
	const Player *m_player;
	bool m_match;
	unsigned int m_affiliation;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	PartitionFilterAcceptByKindOf(const BitFlags<192> &mustBeSet,
		const BitFlags<192> &mustBeClear);
	virtual ~PartitionFilterAcceptByKindOf() {}
	virtual bool Allow(const Object &) const;

private:
	BitFlags<192> m_mustBeSet;
	BitFlags<192> m_mustBeClear;
};

struct Rva002850A0Entry
{
	Object *m_object;
	float m_distance;
};

struct Rva002850A0Hits
{
	_STL::vector<Rva002850A0Entry> m_entries;
	Rva002850A0Entry *m_cursor;
	int m_refCount;
};

struct BfmeWideResult
{
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--m_hits->m_refCount == 0)
			delete m_hits;
	}
	Object *next()
	{
		if (m_hits->m_cursor == m_hits->m_entries.end())
			return 0;
		return (m_hits->m_cursor++)->m_object;
	}

private:
	Rva002850A0Hits *m_hits;
};

enum IterOrderType
{
	ITER_FASTEST = 0
};

class PartitionManager
{
public:
	BfmeWideResult iterate(const Coord3D *position, float range, IterOrderType order,
		PartitionFilter *filters, bool flag);
};

extern PartitionManager *ThePartitionManager;

class Object
{
public:
	Player *getControllingPlayer() const;
	void *unidentified_001BFE20() const;
	void updateShroudNow();
	const Coord3D *getPosition() const { return &m_cachedPos; }
	const Matrix3D *getTransform() const { return &m_transform; }
	bool isMarkedByStatus2() const { return (m_status & 4) != 0; }

private:
	unsigned char m_pad00[8];
	Matrix3D m_transform;
	Coord3D m_cachedPos;
	unsigned char m_pad44[0x90 - 0x44];
	unsigned char m_status;
};

// The horde's contain interface; the slots are BFME 2's 93 to 99.
class Rva002850A0HordeContain
{
public:
	virtual void v00();	virtual void v04();	virtual void v08();	virtual void v0C();	virtual void v10();	virtual void v14();
	virtual void v18();	virtual void v1C();	virtual void v20();	virtual void v24();	virtual void v28();	virtual void v2C();
	virtual void v30();	virtual void v34();	virtual void v38();	virtual void v3C();	virtual void v40();	virtual void v44();
	virtual void v48();	virtual void v4C();	virtual void v50();	virtual void v54();	virtual void v58();	virtual void v5C();
	virtual void v60();	virtual void v64();	virtual void v68();	virtual void v6C();	virtual void v70();	virtual void v74();
	virtual void v78();	virtual void v7C();	virtual void v80();	virtual void v84();	virtual void v88();	virtual void v8C();
	virtual void v90();	virtual void v94();	virtual void v98();	virtual void v9C();	virtual void vA0();	virtual void vA4();
	virtual void vA8();	virtual void vAC();	virtual void vB0();	virtual void vB4();	virtual void vB8();	virtual void vBC();
	virtual void vC0();	virtual void vC4();	virtual void vC8();	virtual void vCC();	virtual void vD0();	virtual void vD4();
	virtual void vD8();	virtual void vDC();	virtual void vE0();	virtual void vE4();	virtual void vE8();	virtual void vEC();
	virtual void vF0();	virtual void vF4();	virtual void vF8();	virtual void vFC();	virtual void v100();	virtual void v104();
	virtual void v108();	virtual void v10C();	virtual void v110();	virtual void v114();	virtual void v118();	virtual void v11C();
	virtual void v120();	virtual void v124();	virtual void v128();	virtual void v12C();	virtual void v130();	virtual void v134();
	virtual void v138();	virtual void v13C();	virtual void v140();
	virtual void slot144(unsigned int count);
	virtual unsigned int slot148();
	virtual unsigned int slot14C();
	virtual void slot150();
	virtual void slot154();
	virtual unsigned int slot158();
	virtual Object *slot15C(const Matrix3D *transform);
};

struct BannerCarrierUpdateModuleData
{
	unsigned char m_00_to34[0x34];
	FXList *m_unitSpawnFX;
	bool m_replenishNearbyHorde;
	bool m_replenishAllNearbyHordes;
	float m_scanHordeDistance;
};

class BannerCarrierUpdate
{
public:
	void rva002850A0();

private:
	Object *getObject() const { return m_object; }

	void *m_vtable;
	const BannerCarrierUpdateModuleData *m_moduleData;
	Object *m_object;
};

void BannerCarrierUpdate::rva002850A0()
{
	Player *player = m_object->getControllingPlayer();
	if (player == 0)
		return;

	const BannerCarrierUpdateModuleData *data = m_moduleData;
	BfmeWideResult hits = ThePartitionManager->iterate(getObject()->getPosition(),
		data->m_scanHordeDistance, ITER_FASTEST,
		PartitionFilterAcceptByKindOf(BitFlags<192>(BitFlags<192>::kInit, 108), KINDOFMASK_NONE)
			.link(&PartitionFilterPlayerAffiliation(player, 2, true)),
		true);

	Object *other;
	while ((other = hits.next()) != 0)
	{
		if (other->isMarkedByStatus2())
			continue;

		Rva002850A0HordeContain *contain =
			(Rva002850A0HordeContain *)other->unidentified_001BFE20();
		if (contain == 0)
			continue;

		unsigned int maxCount = contain->slot14C();
		if (contain->slot158() < maxCount)
		{
			Object *spawned = contain->slot15C(other->getTransform());
			if (spawned)
			{
				spawned->updateShroudNow();
				if (data->m_unitSpawnFX)
					FXList::doFXObj(data->m_unitSpawnFX, spawned, 0);
			}
			if (!data->m_replenishAllNearbyHordes)
				return;
		}
		else if (contain->slot148() > 1)
			contain->slot144(1);
	}
}
