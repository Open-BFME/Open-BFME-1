

// ?rva00263CA0@PlayerHealSpecialPower@@UAEXPAXI@Z
// partial score=0.996 date=2026-09-25
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// PlayerHealSpecialPower::rva00263CA0, retail RVA 0x00263CA0: slot 13 of the
// SpecialPowerModuleInterface table 0x010B6390 (registered constructor 0x002639D0).
// It is not doSpecialPowerAtObject: Object::doSpecialPowerAtObject (0x001C37F0)
// calls slot 12, and PlayerHeal's slot 12 (0x00263B80) forwards the target's
// +0x38 position here. The body treats its first argument as a location (OCL
// dispatch point and heal-radius centre). The slot's name is unproven, so the
// method keeps its address. Its first parameter is spelled as an untyped
// location pointer; the casts below keep the callees' existing spellings.
// Evidence: targets/game/reverse/identity_evidence/specialpower-slot11-12-dospecialpower.md
// stlport

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"

#include "../../../../Include/Common/ScalarTypes.h"





extern const Real g_rva01075350;

class Player;

class Thing;

// The BFME module mask occupies six words. Zero Hour's KindOfMaskType is
// smaller, but its by-reference Thing predicate reads the same leading words.
struct Rva00263CA0KindOfMask
{
	UnsignedInt words[6];
};

class BodyModuleInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual Real getMaxHealth() const = 0;
};

class Object
{
public:
	Player *getControllingPlayer() const;
	Relationship getRelationship(const Object *that) const;

	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1c() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28() = 0;
	virtual void slot2c() = 0;
	virtual void slot30() = 0;
	virtual void slot34() = 0;
	virtual void slot38() = 0;
	virtual void slot3c() = 0;
	virtual void attemptHealing(Real amount, const Object *source) = 0;

	unsigned char m_pad00[0x1a0];
	UnsignedInt m_disabledMask;
	unsigned char m_pad1a8[0x58];
	BodyModuleInterface *m_body;
	unsigned char m_pad204[0x1c];
	Real m_constructionPercent;
};

class FXList
{
public:
	static void doFXObj(const FXList *fx, const Object *primary,
		const Object *secondary);
};

// BFME's OCL dispatch calls every nugget in its vector with four arguments;
// the individual nugget implementations are not recovered here.
class ObjectCreationList
{
public:
	void dispatch(const Object *primary, const Object *secondary,
		Int first, Int second);
};

class PartitionFilter
{
public:
	PartitionFilter *link(PartitionFilter *next);
	UnsignedInt m_vtable;
	PartitionFilter *m_next;
};

extern "C" void *bfmeVftRva0025ED50RootFilter[];
extern "C" void *bfmeVftPartitionFilter[];
#pragma comment(linker, "/alternatename:_bfmeVftRva0025ED50RootFilter=??_7Rva0025ED50RootFilter@@6B@")
#pragma comment(linker, "/alternatename:_bfmeVftPartitionFilter=??_7PartitionFilter@@6B@")

struct Rva00263CA0RootFilter
{
	Rva00263CA0RootFilter()
	{
		m_next = 0;
		m_vtable = (UnsignedInt)bfmeVftRva0025ED50RootFilter;
	}
	~Rva00263CA0RootFilter()
	{
		m_vtable = (UnsignedInt)bfmeVftPartitionFilter;
	}
	Rva00263CA0RootFilter *link()
	{
		return this;
	}

	volatile UnsignedInt m_vtable;
	PartitionFilter * volatile m_next;
};

struct BfmeIterEntry
{
	Object *object;
	UnsignedInt unknown04;
};

struct BfmeObjectIterator
{
	std::vector<BfmeIterEntry> entries;
	BfmeIterEntry *current;
	Int references;
};

struct BfmeWideResult
{
	BfmeObjectIterator *value;

	BfmeWideResult(const BfmeWideResult &other)
		: value(other.value)
	{
		++value->references;
	}
	~BfmeWideResult()
	{
		if (--value->references == 0)
			delete value;
	}

	Object *next(Object *&object)
	{
		if (value->current == value->entries.end())
			return 0;
		object = value->current->object;
		++value->current;
		return object;
	}
};

class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(int, int, int, int, int);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;
// The dispatch call target is ILT 0x00002A59 (body 0x001D67C0).
#pragma comment(linker, "/alternatename:?dispatch@ObjectCreationList@@QAEXPBVObject@@0HH@Z=?j_00002a59@@YAXXZ")


struct PlayerHealSpecialPowerModuleData
{
	unsigned char m_pad00[0x210];
	Real m_healAmount;
	Real m_healRadius;
	Rva00263CA0KindOfMask m_healAffects;
	FXList *m_healFX;
	ObjectCreationList *m_dispatchList;
};

class Module
{
public:
	virtual ~Module();
	const PlayerHealSpecialPowerModuleData *getModuleData() const
	{
		return m_moduleData;
	}

private:
	const PlayerHealSpecialPowerModuleData *m_moduleData;
};

class ObjectModule : public Module
{
public:
	Object *getObject() const
	{
		return m_object;
	}

private:
	Object * volatile m_object;
};

class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor() = 0;
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
};

class SpecialPowerModuleInterface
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
	virtual void rva00263CA0(void *where, UnsignedInt commandOptions) = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void startPowerRecharge() = 0;
};

class SpecialPowerModule : public BehaviorModule, public SpecialPowerModuleInterface
{
};

class Rva00268CB0
{
public:
	void invoke(Object *target);
	// The call target is ILT 0x00046C13 (body 0x00268CB0, aboutToDoSpecialPower).
	#pragma comment(linker, "/alternatename:?invoke@Rva00268CB0@@QAEXPAVObject@@@Z=?j_00046c13@@YAXXZ")
};

#pragma comment(linker, "/alternatename:?getControllingPlayer@Object@@QBEPAVPlayer@@XZ=?j_00020824@@YAXXZ")

class PlayerHealSpecialPower : public SpecialPowerModule
{
public:
	virtual void rva00263CA0(void *where, UnsignedInt commandOptions);
};

void PlayerHealSpecialPower::rva00263CA0(void *where,
	UnsignedInt commandOptions)
{
	Object *owner = getObject();
	UnsignedInt disabledMask = owner->m_disabledMask;
	Object *volatile savedOwner;
	savedOwner = owner;
	if (disabledMask != 0)
		return;
	if (owner->getControllingPlayer() == 0)
		return;

	((Rva00268CB0 *)this)->invoke((Object *)where);
	startPowerRecharge();

	Object *healOwner = getObject();
	ObjectCreationList *dispatchList = getModuleData()->m_dispatchList;
	if (dispatchList != 0)
		dispatchList->dispatch(healOwner, (const Object *)where, 0, 0);

	BfmeWideResult iterator =
		(*reinterpret_cast<BfmeWideForwardC **>(&ThePartitionManager))->bfmeForwardWideC(
			(int)where,
			*(Int *)&getModuleData()->m_healRadius, 0,
			(int)Rva00263CA0RootFilter().link(), 1);

	Object *other;
		while (iterator.next(other))
		{
		if (other->getRelationship(savedOwner) != (Relationship)2)
			continue;
		if ((*(UnsignedByte *)((char *)other + 0x344) & 1) != 0)
			continue;
		if (!reinterpret_cast<const Thing *>(other)->isAnyKindOf(
			*reinterpret_cast<const KindOfMaskType *>(&getModuleData()->m_healAffects)))
			continue;
		if (reinterpret_cast<const Thing *>(other)->isKindOf((KindOfType)0x9a))
			continue;
		if (reinterpret_cast<const Thing *>(other)->isKindOf((KindOfType)7))
		{
			if (other->m_constructionPercent >= g_rva01075350)
			{
				if (other->m_constructionPercent < 99.0f)
					continue;
			}
		}

		BodyModuleInterface *body = other->m_body;
		if (body == 0)
			continue;

		Real amount = body->getMaxHealth() *
			getModuleData()->m_healAmount;
		if (!(amount > g_rva01075350))
			continue;
		other->attemptHealing(amount, 0);
		if (getModuleData()->m_healFX != 0)
			FXList::doFXObj(
				getModuleData()->m_healFX,
				other, 0);
	}
}
