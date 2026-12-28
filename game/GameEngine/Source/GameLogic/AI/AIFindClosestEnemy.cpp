// ?findClosestEnemy@AI@@QAEPAVObject@@PBV2@MIPBVAttackPriorityInfo@@PAVPartitionFilter@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// AI::findClosestEnemy, retail 0x0014D120, 1,951 bytes. ZH's search (ai.cpp)
// with BFME's linked filter chain, the garrison shortcut and the float
// distance-weighted priority. Loop shape from Open-BFME-2 AIClosestEnemySearch.cpp;
// filter views shared in kind with AIRva0014DAB0AreaEnemy.cpp, where a filter
// without a witnessed class name is named by its vtable address.
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include <math.h>
#include "PreRTS.h"
#include "Common/BitFlags.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?AllowPlayer@PartitionFilter@@UBEIXZ")() throw(...);
extern "C" void __identifier("?allow@Rva001DCC20Filter@@QAE_NPAVObject@@@Z")() throw(...);

// KindOf.cpp defines this mask as BitFlags<192>; bind to that object.
extern "C" KindOfMaskType __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B");
#define KINDOFMASK_NONE __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B")


class Object;
class ThingTemplate;
class Player;
class PlayerView;
class Weapon;
class Module;

class AttackPriorityInfo
{
public:
	Int getPriority(const ThingTemplate *thingTemplate) const;
};

// The template chain walk is retail's own Overridable::getFinalOverride (ILT
// 0x000022BB), spelled on the real upstream class. Its body is a recursive
// inline, so a direct call makes MSVC expand the first level; retail expands no
// level. Taking the member's ADDRESS forces the body out of line, leaving the
// single rel32 call the ledger records at 0x000022BB.
struct BfmeTemplateNextOverride
{
	void *m_vptr;
	const Overridable *m_nextOverride;
};

static __forceinline const Overridable *bfmeGetFinalOverride(const Overridable *o)
{
	typedef const Overridable *(Overridable::*FinalOverrideCall)(void) const;
	FinalOverrideCall walk = &Overridable::getFinalOverride;
	return (o->*walk)();
}

struct Rva0014B880Candidate;
struct Rva0014B880Context
{
	Int m_priority;
	const AttackPriorityInfo *m_info;
};
void __cdecl rva0014b880PriorityMaximum(Rva0014B880Candidate *candidate,
	Rva0014B880Context *context);
typedef void (__cdecl *ContainIterateFunc)(Rva0014B880Candidate *, Rva0014B880Context *);
#define RAISE_PRIORITY rva0014b880PriorityMaximum

class ContainModuleInterface
{
public:
#define SLOT(N) virtual void slot##N();
	SLOT(00) SLOT(01) SLOT(02) SLOT(03) SLOT(04) SLOT(05) SLOT(06) SLOT(07)
	SLOT(08) SLOT(09) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15)
	SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23)
	SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
	SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
	SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47)
	SLOT(48) SLOT(49)
	virtual Bool querySlot50(Object *source, Object **result);
	SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58)
	SLOT(59) SLOT(60) SLOT(61) SLOT(62)
	virtual void iterateContained(ContainIterateFunc func, Rva0014B880Context *context, Bool reverse);
#undef SLOT
};

// ILT 0x0000FAA6 keeps an opaque ledger name.
class BfmeObjAS { public: BfmeObjAS *bfmeParentAS(int mode); };

struct SpecialOwner0014D120
{
	unsigned char m_pad[0x1fc];
	ContainModuleInterface *m_module;
};

extern "C" void __identifier("?find@AssistedTargetingObjectShim@@QAEPAXH@Z")() throw(...);
class Object
{
public:
	Bool isAbleToAttack() const;
	Object *bfmePostClosest(const Object *other, Bool flag);
	Player *getControllingPlayer() const;
	Object *getParent(Int mode) { return (Object *)((BfmeObjAS *)this)->bfmeParentAS(mode); }
	__forceinline void *find(int slot)
	{
		union { void (*symbol)(); void * (Object::*member)(int); } call;
		call.symbol = &__identifier("?find@AssistedTargetingObjectShim@@QAEPAXH@Z");
		return (this->*call.member)(slot);
	} // ILT 0x00009C41
	Weapon *getCurrentWeapon(Int slot) const { return (Weapon *)const_cast<Object *>(this)->find(slot); }
	Module *findModule(NameKeyType key) const;
	Real getDistanceSquared(const Object *other) const;
	const ThingTemplate *getTemplate() const
	{
		const Overridable *t = m_template;
		if (t == 0)
			return 0;
		const Overridable *next =
			reinterpret_cast<const BfmeTemplateNextOverride *>(t)->m_nextOverride;
		return (const ThingTemplate *)(next ? bfmeGetFinalOverride(next) : t);
	}

	void *m_vptr;
	const Overridable *m_template;
	unsigned char m_pad08[0x38 - 8];
	Coord3D m_pos;
	unsigned char m_pad44[0x90 - 0x44];
	unsigned int m_status[3];
	unsigned char m_pad9c[0x1fc - 0x9c];
	ContainModuleInterface *m_contain;
	unsigned char m_pad200[0x214 - 0x200];
	SpecialOwner0014D120 *m_special;
};

// ScriptEngine::getDefaultAttackInfo, an address-of-field getter at 0x00336C20
// (ILT 0x0000B59B) whose ledger row keeps an opaque name.
class Rva00336C20FieldAddress
{
public:
	char *get();
};
// Retire ?TheScriptEngine@@3PAVRva00336C20FieldAddress@@A
extern "C" Rva00336C20FieldAddress *__identifier("?TheScriptEngine@@3PAVScriptEngine@@A");
#define TheScriptEngine __identifier("?TheScriptEngine@@3PAVScriptEngine@@A")
static inline const AttackPriorityInfo *getDefaultAttackInfo()
{
	return (const AttackPriorityInfo *)TheScriptEngine->get();
}

// The filter-chain test at 0x009F2A70: this filter and every linked one.
class BfmeThingEQ
{
public:
	unsigned char bfmeAskEQ(void *object);
};

struct TAiData0014D120
{
	unsigned char m_pad[0x54];
	Real m_attackPriorityDistanceModifier;
};

class PartitionFilter;
class Pathfinder
{
public:
	bool rva003F5E20(Object *me, const Coord3D *target, Weapon *weapon, bool flag);
};
class AI
{
public:
	Object *findClosestEnemy(const Object *me, Real range, UnsignedInt qualifiers, const AttackPriorityInfo *info, PartitionFilter *optionalFilter);

	unsigned char m_pad[0xc];
	Pathfinder *m_pathfinder;
	unsigned char m_pad10[4];
	TAiData0014D120 *m_aiData;
};
extern AI *TheAI;

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *link(PartitionFilter *next);
	Bool allowChain(Object *other)
	{
		return reinterpret_cast<BfmeThingEQ *>(this)->bfmeAskEQ(other) != 0;
	}
	PartitionFilter *m_next;
};

// The two private filter views below emitted unrecorded vftables: retail
// 0x01095734 is the table the record owns as ??_7Rva0014A580FunctorValueWrapper@@6B@
// and 0x010956C4 is the 12-byte three-slot table data_rows.csv owns as
// ?g_010956C4@@3PAPBXA (dtor, allow, third slot this view does not declare).
// novtable suppresses the private tables; the inline ctors store the recorded
// ones, so every body keeps its bytes.
// retired debt: ??_7PartitionFilter01095734@@6B@ replaced with ??_7Rva0014A580FunctorValueWrapper@@6B@
// retired debt: ??_7PartitionFilter010956C4@@6B@ replaced with ?g_010956C4@@3PAPBXA
extern "C" void *__identifier("??_7Rva0014A580FunctorValueWrapper@@6B@")[];
extern "C" void *__identifier("?g_010956C4@@3PAPBXA")[];
class __declspec(novtable) PartitionFilter01095734 : public PartitionFilter
{
public:
	PartitionFilter01095734(const Object *obj)
	{
		*(volatile void **)this = (void *)__identifier("??_7Rva0014A580FunctorValueWrapper@@6B@");
		m_obj = obj;
	}
	virtual ~PartitionFilter01095734() {}
	virtual bool Allow(const Object &) const;
	const Object *m_obj;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual ~Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

class PartitionFilterRejectBuildings : public PartitionFilter
{
public:
	PartitionFilterRejectBuildings(const Object *obj);
	virtual ~PartitionFilterRejectBuildings() {}
	
	protected: virtual bool Allow(const Object &) const;
	public:
	const Object *m_obj;
	Bool m_acquireEnemies;
};

class VptrZeroHead
{
public:
	VptrZeroHead() : m_unmodelled_04(0) {}
	virtual ~VptrZeroHead() {}
	UnsignedInt m_unmodelled_04;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, VptrZeroHead, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
};

class Rva001DCBB0Filter : public VptrZeroHead
{
public:
	Rva001DCBB0Filter(Object *object, unsigned char match);
	virtual ~Rva001DCBB0Filter() {}
	void *m_player;
	unsigned char m_match;
	BFME_TABLE_SLOT( tableSlot01, VptrZeroHead, "?allow@Rva001DCC20Filter@@QAE_NPAVObject@@@Z" )
};

typedef BitFlags<86> ObjectStatusMask0014D120;

class PartitionFilterRejectByObjectStatus : public PartitionFilter
{
public:
	PartitionFilterRejectByObjectStatus(const ObjectStatusMask0014D120 &mustSet,
		const ObjectStatusMask0014D120 &mustClear)
		: m_mustSet(mustSet), m_mustClear(mustClear) {}
	virtual ~PartitionFilterRejectByObjectStatus() {}
	virtual bool Allow(const Object &) const;
	ObjectStatusMask0014D120 m_mustSet;
	ObjectStatusMask0014D120 m_mustClear;
};

class __declspec(novtable) PartitionFilter010956C4 : public PartitionFilter
{
public:
	PartitionFilter010956C4(Int kind, const Object *obj, Int source)
	{
		*(volatile void **)this = (void *)__identifier("?g_010956C4@@3PAPBXA");
		m_obj = obj;
		m_kind = kind;
		m_source = source;
	}
	virtual ~PartitionFilter010956C4() {}
	virtual bool Allow(const Object &) const;
	const Object *m_obj;
	Int m_kind;
	Int m_source;
};

extern "C" void *__identifier("??_7Rva0014A5E0FunctorValueWrapper@@6B@")[];
extern "C" void *__identifier("??_7BfmeObjEQT@@6B@")[];
extern "C" void *__identifier("??_7Rva00149F20VptrZeroObject@@6B@")[];
extern "C" void *__identifier("??_7HLodPrototypeClass@@6B@")[];
class __declspec(novtable) PartitionFilter01095744 : public PartitionFilter
{
public:
	PartitionFilter01095744(const Object *obj)
	{
		*(volatile void **)this = (void *)__identifier("??_7Rva0014A5E0FunctorValueWrapper@@6B@");
		m_obj = obj;
	}
	virtual ~PartitionFilter01095744() {}
	virtual bool Allow(const Object &) const;
	const Object *m_obj;
};

class __declspec(novtable) PartitionFilter010956B0 : public PartitionFilter
{
public:
	PartitionFilter010956B0(const Object *obj)
	{
		*(volatile void **)this = (void *)__identifier("??_7BfmeObjEQT@@6B@");
		m_obj = obj;
	}
	virtual ~PartitionFilter010956B0() {}
	virtual bool Allow(const Object &) const;
	const Object *m_obj;
};

class __declspec(novtable) PartitionFilter010956E4 : public PartitionFilter
{
public:
	PartitionFilter010956E4(Bool allowNonBuildings, Bool allowInsignificant)
	{
		*(volatile void **)this = (void *)__identifier("??_7Rva00149F20VptrZeroObject@@6B@");
		m_allowNonBuildings = allowNonBuildings;
		m_allowInsignificant = allowInsignificant;
	}
	virtual ~PartitionFilter010956E4() {}
	virtual bool Allow(const Object &) const;
	Bool m_allowNonBuildings;
	Bool m_allowInsignificant;
};

class __declspec(novtable) PartitionFilter010956F4 : public PartitionFilter
{
public:
	PartitionFilter010956F4(Int playerIndex)
	{
		*(volatile void **)this = (void *)__identifier("??_7HLodPrototypeClass@@6B@");
		m_playerIndex = playerIndex;
	}
	virtual ~PartitionFilter010956F4() {}
	virtual bool Allow(const Object &) const;
	Int m_playerIndex;
};

typedef BitFlags<192> KindOfMask0014D120;
class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	PartitionFilterAcceptByKindOf(const KindOfMask0014D120 &mustBeSet, const KindOfMask0014D120 &mustBeClear) throw();
	virtual ~PartitionFilterAcceptByKindOf() {}
	virtual bool Allow(const Object &) const;
	KindOfMask0014D120 m_mustBeSet;
	KindOfMask0014D120 m_mustBeClear;
};

struct IterEntry0014D120 { Object *object; UnsignedInt word04; };
struct IterData0014D120
{
	std::vector<IterEntry0014D120> entries;
	IterEntry0014D120 *current;
	Int references;
};
struct BfmeWideResult
{
	IterData0014D120 *value;
	BfmeWideResult();
	__forceinline BfmeWideResult(const BfmeWideResult &that) { value = that.value; ++value->references; }
	~BfmeWideResult()
	{
		if (--value->references == 0)
			delete value;
	}
	Object *next()
	{
		if (value->current == value->entries.end())
			return 0;
		return (value->current++)->object;
	}
};

struct BfmeResultA { void *value; BfmeResultA(); BfmeResultA(const BfmeResultA &); ~BfmeResultA(); };
class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(int position, float range, int order, int filter, int flag);
};
extern "C" void __identifier("?bfmeForwardResultB@BfmeResultForwardB@@QAE?AUBfmeResultA@@H@Z")() throw(...);
class PartitionManager : public BfmeWideForwardC
{
public:
	__forceinline BfmeResultA iterateAllAt002622D0(PartitionFilter *filter)
	{
		union { void (*symbol)(); BfmeResultA (PartitionManager::*member)(PartitionFilter *); } call;
		call.symbol = &__identifier("?bfmeForwardResultB@BfmeResultForwardB@@QAE?AUBfmeResultA@@H@Z");
		return (this->*call.member)(filter);
	}
	Object *getClosestObject(const Coord3D *position, Real range, Int order, PartitionFilter *filter);
};
extern PartitionManager *ThePartitionManager;
typedef BfmeWideResult (PartitionManager::*IterateAll)(PartitionFilter *);

template <int N> class GateSlots : public GateSlots<N - 1> { public: virtual void slot(char (*)[N]); };
template <> class GateSlots<1> { public: virtual void slot(char (*)[1]); };
class GatePrimary : public GateSlots<6> { public: virtual bool isOpen() const; };
class Module { public: virtual ~Module(); };
class GateOpenAndCloseBehavior : public GatePrimary, public Module {};
class PlayerView
{
public:
	unsigned char m_pad00[0x1c];
	const AsciiString &getName() const { return m_name; }
	AsciiString m_name;
	unsigned char m_pad20[4];
	Int m_index;
};
#define PLAYER(p) ((PlayerView *)(p))
class ThingTemplateView { public: unsigned char m_pad[0xc8]; unsigned int m_kindof[6]; };

static inline const Int &maxPriority(const Int &a, const Int &b) { return a > b ? a : b; }

Object *AI::findClosestEnemy(const Object *constMe, Real range, UnsignedInt qualifiers, const AttackPriorityInfo *info, PartitionFilter *optionalFilter)
{
	Object *me = (Object *)constMe;
	Int canAttack = qualifiers & 2;
	if (canAttack && !me->isAbleToAttack())
		return 0;

	PartitionFilter01095734 filterObvious(me);
	Rva0025ED50RootFilter filterRoot;
	PartitionFilter01095744 filterWithin(me);
	PartitionFilterRejectBuildings filterBldgs(me);
	Rva001DCBB0Filter filterStealth(me, 0);
	PartitionFilterRejectByObjectStatus filterStatus(
		ObjectStatusMask0014D120(ObjectStatusMask0014D120::kInit, 49),
		ObjectStatusMask0014D120(ObjectStatusMask0014D120::kInit, 0));
	PartitionFilter010956B0 filterLOS(me);
	PartitionFilter010956C4 filterAttack(2, me, 0);
	PartitionFilter010956E4 filterInsignificant(true, false);
	PartitionFilter010956F4 filterFogged(PLAYER(me->getControllingPlayer())->m_index);
	PartitionFilterAcceptByKindOf filterKindOf((const KindOfMask0014D120 &)KINDOFMASK_NONE, KindOfMask0014D120(KindOfMask0014D120::kInit, 129, 135));

	filterObvious.link(&filterRoot);
	if (!(qualifiers & 8))
		filterObvious.link(&filterBldgs);
	if (qualifiers & 0x40)
		filterObvious.link(&filterKindOf);
	Int withinRange = qualifiers & 0x10;
	if (withinRange)
		filterObvious.link(&filterWithin);
	if (qualifiers & 1)
		filterObvious.link(&filterLOS);
	if (qualifiers & 0x20)
		filterObvious.link(&filterFogged);
	if (qualifiers & 4)
		filterObvious.link(&filterInsignificant);
	filterObvious.link((PartitionFilter *)&filterStealth);
	filterObvious.link(&filterStatus);
	if (qualifiers & 2)
		filterObvious.link(&filterAttack);
	if (canAttack && (me->m_status[1] & 0x10))
	{
		SpecialOwner0014D120 *container = me->m_special;
		if (container)
		{
			ContainModuleInterface *module = container->m_module;
			if (module)
			{
				Object *target;
				if (module->querySlot50(me, &target))
				{
					if (target == 0)
						return 0;
					if (!filterObvious.allowChain(target))
						return 0;
					if (target != 0 && info != 0 && info != getDefaultAttackInfo())
					{
						if (info->getPriority(reinterpret_cast<const Thing *>(target)->getTemplate()) == 0)
							return 0;
					}
					return target;
				}
			}
		}
	}

	if (info == 0 || info == getDefaultAttackInfo())
	{
		Object *closest = ThePartitionManager->getClosestObject(&me->m_pos, range, 1, &filterObvious);
		if (closest && canAttack)
			return closest->bfmePostClosest(me, true);
		return closest;
	}

	BfmeWideResult iter = range < 9000.0f
		? ThePartitionManager->bfmeForwardWideC((int)&me->m_pos, range, 1, (int)(PartitionFilter *)&filterObvious, 0)
		: (ThePartitionManager->*reinterpret_cast<IterateAll>(&PartitionManager::iterateAllAt002622D0))(&filterObvious);
	Object *best = 0;
	Real bestEffective = 0.0f;
	Int bestPriority = 0;
	bool bestApproachable = false;
	Object *enemy;
	while ((enemy = iter.next()) != 0)
	{
		Int priority = info->getPriority(enemy->getTemplate());
		if (enemy->m_status[1] & 0x20)
		{
			Object *transport = enemy->getParent(0);
			if (transport)
			{
				if (!transport->m_special)
				{
					Int transportPriority = info->getPriority(transport->getTemplate());
					priority = maxPriority(priority, transportPriority);
				}
				else
					priority = 0;
			}
		}
		if (priority == 0)
			continue;
		if (enemy->m_status[2] & 0x4000)
			continue;
		if (((const ThingTemplateView *)enemy->getTemplate())->m_kindof[4] & 0x100)
		{
			static NameKeyType gateKey = TheNameKeyGenerator->nameToKey("GateOpenAndCloseBehavior");
			GateOpenAndCloseBehavior *gate = static_cast<GateOpenAndCloseBehavior *>(enemy->findModule(gateKey));
			if (gate && gate->isOpen())
				continue;
		}
		ContainModuleInterface *contain = enemy->m_contain;
		if (contain)
		{
			Rva0014B880Context data;
			data.m_priority = priority;
			data.m_info = info;
			contain->iterateContained(RAISE_PRIORITY, &data, true);
			if (data.m_priority > priority)
				priority = data.m_priority;
		}
		const Real &raised = (Real)(priority + 100);
		Real effective = raised - (Real)sqrt(me->getDistanceSquared(enemy)) / TheAI->m_aiData->m_attackPriorityDistanceModifier;
		if ((qualifiers & 0x80) && (PLAYER(enemy->getControllingPlayer())->getName().compare("PlyrCreeps") == 0 || reinterpret_cast<const Thing *>(enemy)->isKindOf((KindOfType)0xac)))
			effective = 1.0f;
		bool improves = effective > bestEffective || (effective == bestEffective && priority > bestPriority);
		if (!improves && bestApproachable)
			continue;
		Pathfinder *pathfinder = TheAI->m_pathfinder;
		bool approachable = pathfinder->rva003F5E20(me, &enemy->m_pos, me->getCurrentWeapon(0), true);
		if (!approachable && bestApproachable)
			continue;
		if ((improves || (approachable && !bestApproachable))
			&& (!optionalFilter || optionalFilter->allowChain(enemy))
			&& (approachable || !bestApproachable || !best))
		{
			bestEffective = effective;
			bestPriority = priority;
			best = enemy;
			bestApproachable = approachable;
		}
	}
	if (best && canAttack && !withinRange)
		return best->bfmePostClosest(me, true);
	return best;
}
