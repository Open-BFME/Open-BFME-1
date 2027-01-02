// cl: /O2
// PartitionFilterRelationship::PartitionFilterRelationship(const Object*, Int, Bool)
// retail RVA 0x000EC770, 39 bytes.
//
// Identity: the body installs ??_7PartitionFilterRelationship@@6B@ (0x01085DC0,
// dir32_addresses.csv) at +0, zeroes the PartitionFilter::m_next link at +4 and
// stores its three arguments at +8, +0xC and +0x10 before returning `this`,
// which is the out-of-line form of Zero Hour's PartitionFilterRelationship
// constructor with BFME's extra Bool.  Its callers reach it through ILT
// 0x0000F4B1 to build full-expression filter temporaries (DumbProjectileBehavior
// 0x001F0960 among them).  The base-class layout is the one the matched
// ScriptConditionsTeamSighted_Rva00328020.cpp and ObjectCountNearbyEnemies.cpp
// filters use.

#include "../../../Include/Common/ScalarTypes.h"


class Object;

inline void *operator new(unsigned int, void *place) { return place; }

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *m_next;
};

class PartitionFilterRelationship : public PartitionFilter
{
public:
	PartitionFilterRelationship(const Object *obj, Int flags, Bool allowRelationship);

	virtual bool Allow(const Object &) const; virtual unsigned int AllowPlayer() const;

private:
	const Object *m_obj;
	Int m_flags;
	Bool m_allow;
};

// ??0PartitionFilterRelationship@@QAE@PBVObject@@H_N@Z
inline __declspec(noinline) PartitionFilterRelationship::PartitionFilterRelationship(const Object *obj, Int flags, Bool allowRelationship)
	: m_obj(obj), m_flags(flags), m_allow(allowRelationship)
{
}

// ?bfmeForcePartitionFilterRelationshipCtor@@YAXPAXPBVObject@@H_N@Z absent-from-retail (emits the inline constructor)
void bfmeForcePartitionFilterRelationshipCtor(void *storage, const Object *obj, Int flags, Bool allowRelationship)
{
	new (storage) PartitionFilterRelationship(obj, flags, allowRelationship);
}
