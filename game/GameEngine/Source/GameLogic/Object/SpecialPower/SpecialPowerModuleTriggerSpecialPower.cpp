// cl: /DNDEBUG /MD /EHsc
// stlport
//
// SpecialPowerModule::triggerSpecialPower at retail 0x00269C50 (1073 bytes, ret 4),
// a longer version of Zero Hour's: starts the recharge, charges
// the player, sets the model condition and the disabled time, plays the effects, then
// either changes the weather or scans the area and hands the units found to 0x00269780.
//
// The ILT order confirms the name exactly and contradicts the older caller-side pin
// finishSpecialPower(unsigned int) at 0x000251AD.
//
// Two spellings set the scratch registers: the cost is read through one inline getter,
// and the disabled time is added to a local after it was read.
#define _STLP_USE_STATIC_LIB 1
#define BFME_STLP_NODE_ALLOC 1
#include <vector>
#include <list>

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef float Real;

// class-gate: allow Coord3D retail's ILT slot spells triggerSpecialPower's parameter PBVCoord3D@@ (class key); the canonical header's struct key is contradicted by tools/ilt_oracle.py
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

class Object;
class Player;
class Matrix3D;
class AsciiString;

enum DisabledType
{
	DISABLED_HELD = 3
};

enum KindOfType
{
	KINDOF_0x6C = 0x6c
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

class Rva0025ED50ObjectFilter : public PartitionFilter
{
public:
	explicit Rva0025ED50ObjectFilter(Object *object)
		: m_object(object) {}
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
		: m_obj(object), m_flags(flags), m_match(match) {}
	virtual ~PartitionFilterRelationship() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;

	Object *m_obj;
	Int m_flags;
	Bool m_match;
};

class Rva00265150RJFilter : public PartitionFilter
{
public:
	Rva00265150RJFilter(void *subobject, void *extra, Bool match)
		: m_subobject(subobject), m_extra(extra), m_match(match) {}
	virtual ~Rva00265150RJFilter() {}
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;

	void *m_subobject;
	void *m_extra;
	Bool m_match;
};

struct BfmeWideResultItem
{
	Object *m_object;
	UnsignedInt m_distance;
};

struct BfmeWideResultPayload
{
	std::vector<BfmeWideResultItem> m_items;
	BfmeWideResultItem *m_cursor;
	Int m_refCount;
};

struct Rva009F3C70Result
{
	BfmeWideResultPayload *m_value;
	void append(Int, Int);
};

struct BfmeWideResult : public Rva009F3C70Result
{
	~BfmeWideResult()
	{
		BfmeWideResultPayload *&payload = m_value;
		--payload->m_refCount;
		if (payload->m_refCount == 0)
			delete payload;
	}
};

class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(Int, Int, Int, Int, Int);
};

class PartitionManager : public BfmeWideForwardC
{
};

extern PartitionManager *ThePartitionManager;

class Overridable
{
public:
	virtual ~Overridable();
	Overridable *getFinalOverride();
	Overridable *friend_getFinalOverride()
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	const Overridable *friend_getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_unmodelled[0xd4 - 8];
	UnsignedInt m_fieldD4;
};

class SpecialPowerTemplate : public Overridable
{
public:
	const SpecialPowerTemplate *getFO() const
	{
		return (const SpecialPowerTemplate *)friend_getFinalOverride();
	}

	unsigned char m_unmodelled[0x20 - 8];
	Int getCost() const { return getFO()->m_field20; }
	Int m_field20;
};

class FXList
{
public:
	Bool isEmpty() const;
	void doFXPos(const Coord3D *primary, const Matrix3D *primaryMtx = 0,
		Real primarySpeed = 0.0f, const Coord3D *secondary = 0) const;
	void doFXObj(const Object *primary, const Object *secondary = 0) const;

	static void doFXPos(const FXList *fx, const Coord3D *primary)
	{
		if (fx && !fx->isEmpty())
			fx->doFXPos(primary);
	}
	static void doFXObj(const FXList *fx, const Object *primary)
	{
		if (fx && !fx->isEmpty())
			fx->doFXObj(primary);
	}
};

class Rva000C98C0
{
public:
	void subtract(Int);
};

class BfmeItemRY
{
public:
	void bfmeDoRY(void *, void *);
};

template <int N>
class BfmeVirtualSlots : public BfmeVirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class BfmeVirtualSlots<0>
{
};

class Rva001BFE20Interface : public BfmeVirtualSlots<60>
{
public:
	virtual void collectObjects(std::list<Object *> *out) = 0;
};

class Thing
{
public:
	virtual ~Thing();
	Bool isKindOf(KindOfType kind) const;

protected:
	ThingTemplate *m_template;
};

class GameLogic
{
public:
	unsigned char m_unmodelled[0x3c];
	UnsignedInt m_frame;
	UnsignedInt getFrame() const { return m_frame; }
};

extern GameLogic *TheGameLogic;

class Object : public Thing
{
public:
	Player *getControllingPlayer() const;
	void setDisabledUntil(DisabledType type, UnsignedInt frame);
	void *unidentified_001BFE20() const;
	ThingTemplate *getTemplate() const
	{
		ThingTemplate *thingTemplate = m_template;
		if (thingTemplate && thingTemplate->m_nextOverride)
			thingTemplate = (ThingTemplate *)thingTemplate->m_nextOverride->getFinalOverride();
		return thingTemplate;
	}
	const Coord3D *getPosition() const
	{
		return (const Coord3D *)((const unsigned char *)this + 0x38);
	}

};



class BfmeObjectReferenceStore
{
public:
	void clearObjectEntries();
	// Retail pushes the address of the second argument (add esi,0x1dc; push esi).
	void configure(Int kind, const Int &key, const Object *owner,
		const AsciiString &name, Int value);
};

class Gen00049FDA;
extern "C" Gen00049FDA *__identifier("?TheGlobalWeatherSystem@@3PAURetailGlobalWeatherSystem@@A");
#define R2Ptr012F0FE0 __identifier("?TheGlobalWeatherSystem@@3PAURetailGlobalWeatherSystem@@A")
inline BfmeObjectReferenceStore *TheBfmeObjectReferenceStore()
{
	return (BfmeObjectReferenceStore *)R2Ptr012F0FE0;
}


struct SpecialPowerModuleData
{
	unsigned char m_unmodelled00[8];
	SpecialPowerTemplate *m_specialPowerTemplate;
	// The first byte is UpdateModuleStartsAttack (parse table 0x012B0A40). The
	// layout witness mixes that table with a second one and reports InitiateSound.
	unsigned char m_unmodelled0c[0x1d0 - 0x0c];
	unsigned char m_attributeModifier[4];
	Int m_attributeModifierRange;
	Bool m_attributeModifierAffectsSelf;
	unsigned char m_pad1d9[3];
	Int m_attributeModifierAffects;
	unsigned char m_pad1e0[4];
	Bool m_attributeModifierWeatherBased;
	unsigned char m_pad1e5[3];
	Int m_antiCategory;
	Bool m_targetEnemy;
	Bool m_targetAllSides;
	Bool m_reEnableAntiCategory;
	unsigned char m_pad1ef[0x1f4 - 0x1ef];
	const FXList *m_triggerFX;
	unsigned char m_pad1f8[4];
	Int m_setModelCondition;
	Real m_setModelConditionTime;
	unsigned char m_pad204[4];
	Bool m_disableDuringAnimDuration;
	unsigned char m_pad209;
	Bool m_affectGood;
	Bool m_affectEvil;
};

class BehaviorModuleBase
{
public:
	virtual ~BehaviorModuleBase();

protected:
	const SpecialPowerModuleData *m_moduleData;
	Object *m_object;
	unsigned char m_unmodelled0c[4];
};

class SpecialPowerModuleInterface : public BfmeVirtualSlots<16>
{
public:
	virtual void startPowerRecharge() = 0;
};

class SpecialPowerModule : public BehaviorModuleBase, public SpecialPowerModuleInterface
{
public:
	void applyRva00269780(class ObjectIterator *iter);

protected:
	void triggerSpecialPower(const Coord3D *location);
	void aboutToDoSpecialPower(const Coord3D *location);
	void createViewObject(const Coord3D *location);

	Object *getObject() const { return m_object; }
	const SpecialPowerModuleData *getSpecialPowerModuleData() const { return m_moduleData; }
};

void SpecialPowerModule::triggerSpecialPower(const Coord3D *location)
{
	aboutToDoSpecialPower(location);
	createViewObject(location);

	// UpdateModuleStartsAttack
	if (!getSpecialPowerModuleData()->m_unmodelled0c[0])
		startPowerRecharge();

	Player *player = getObject()->getControllingPlayer();
	if (player)
	{
		((Rva000C98C0 *)player)->subtract(getSpecialPowerModuleData()->m_specialPowerTemplate->getCost());
	}

	const SpecialPowerModuleData *data = getSpecialPowerModuleData();
	Int frames = data->m_setModelCondition;
	if (frames != -1 && data->m_setModelConditionTime > 0.0f)
	{
		Int delta = (Int)(data->m_setModelConditionTime * 5.0f);
		((BfmeItemRY *)getObject())->bfmeDoRY((void *)frames, (void *)delta);
		if (data->m_disableDuringAnimDuration)
			{
			UnsignedInt until = TheGameLogic->getFrame();
			until += delta;
			getObject()->setDisabledUntil(DISABLED_HELD, until);
		}
	}

	const FXList *fx = data->m_triggerFX;
	if (fx)
	{
		if (location)
			FXList::doFXPos(fx, location);
		else
			FXList::doFXObj(fx, getObject());
	}

	if (data->m_attributeModifierWeatherBased)
	{
		if (data->m_reEnableAntiCategory)
		{
			TheBfmeObjectReferenceStore()->clearObjectEntries();
			return;
		}
		Int kind = 1;
		if (data->m_affectEvil)
			kind = 2;
		else if (data->m_affectGood)
			kind = 3;
		TheBfmeObjectReferenceStore()->configure(kind, data->m_attributeModifierAffects, (const Object *)player,
			*(const AsciiString *)data->m_attributeModifier, data->m_antiCategory);
		return;
	}

	Bool hasValue = false;
	if (data->m_antiCategory)
		hasValue = true;
	const Int *name = *(const Int *const *)data->m_attributeModifier;
	if ((name == 0 || *(const unsigned short *)((const char *)name + 4) == 0) && !hasValue)
		return;

	Object *object = getObject();
	Coord3D pos;
	if (location)
		pos = *location;
	else
		pos = *object->getPosition();

	Int relationship = 4;
	if (data->m_targetEnemy)
		relationship = 1;
	if (data->m_targetAllSides)
		relationship = 7;
	else if (data->m_reEnableAntiCategory)
		relationship = 5;
	else if (hasValue)
		relationship = (relationship != 1) ? 1 : 4;

	Rva00265150RJFilter rjFilter((void *)&data->m_attributeModifierAffects,
		object->getControllingPlayer(), true);
	PartitionFilterRelationship filterTeam(object, relationship, false);
	Rva0025ED50RootFilter aliveFilter;
	Rva0025ED50ObjectFilter objectFilter(object);
	rjFilter.link(filterTeam.link(&aliveFilter));
	if (!(object->getTemplate()->m_fieldD4 & 0x4000000))
		rjFilter.link(&objectFilter);

	{
	BfmeWideResult result = ThePartitionManager->bfmeForwardWideC(
		(Int)&pos, data->m_attributeModifierRange, 0, (Int)&rjFilter, 1);
	if (data->m_attributeModifierAffectsSelf)
	{
		if (object->isKindOf(KINDOF_0x6C))
		{
			Rva001BFE20Interface *extra =
				(Rva001BFE20Interface *)object->unidentified_001BFE20();
			if (extra)
			{
				std::list<Object *> objects;
				extra->collectObjects(&objects);
				for (std::list<Object *>::iterator it = objects.begin();
					it != objects.end(); ++it)
				{
					if (*it)
						result.append((Int)*it, 0);
				}
			}
		}
		else
			result.append((Int)object, 0);
	}
	applyRva00269780((ObjectIterator *)&result);
	}
}
