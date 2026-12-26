// cl: /DNDEBUG /DWIN32 /MD /EHsc /I.
// RVA 0x00329E00: script condition on one named unit. True when the unit is
// idle, was damaged within the last 25 frames, and cannot answer the attacker:
// the attack filter refuses it, or there is no quick path to it and it is out
// of weapon range. The condition's own name is unproven.
#include "game/GameEngine/Include/Common/ScalarTypes.h"
#include "game/Libraries/Include/Lib/Coord3D.h"

class BfmeOutOfWeaponRangeObject;
class Object;
class Parameter;

struct DamageInfo
{
	UnsignedByte m_unmodelled00[8];
	Int m_sourceID;
};

class BodyModuleInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual const DamageInfo *getLastDamageInfo() const;		// vtable+0x3C
	virtual UnsignedInt getLastDamageTimestamp() const;			// vtable+0x40
};

class AIUpdateInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual void slot45();
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55();
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60();
	virtual void slot61();
	virtual void slot62();
	virtual void slot63();
	virtual void slot64();
	virtual void slot65();
	virtual void slot66();
	virtual void slot67();
	virtual void slot68();
	virtual void slot69();
	virtual void slot70();
	virtual void slot71();
	virtual void slot72();
	virtual void slot73();
	virtual void slot74();
	virtual void slot75();
	virtual void slot76();
	virtual void slot77();
	virtual void slot78();
	virtual void slot79();
	virtual void slot80();
	virtual void slot81();
	virtual void slot82();
	virtual void slot83();
	virtual void slot84();
	virtual void slot85();
	virtual void slot86();
	virtual void slot87();
	virtual void slot88();
	virtual void slot89();
	virtual void slot90();
	virtual void slot91();
	virtual void slot92();
	virtual void slot93();
	virtual void slot94();
	virtual void slot95();
	virtual Bool isIdle() const;								// vtable+0x180

	Bool isQuickPathAvailable(const Coord3D *destination) const;
};

class Object
{
public:
	const Coord3D *getPosition() const { return &m_position; }
	BodyModuleInterface *getBodyModule() const { return m_body; }
	AIUpdateInterface *getAIUpdateInterface() const { return m_ai; }
	Bool isEffectivelyDead() const { return (m_privateStatus & 1) != 0; }

private:
	UnsignedByte m_unmodelled00[0x38];
	Coord3D m_position;
	UnsignedByte m_unmodelled44[0x200 - 0x44];
	BodyModuleInterface *m_body;
	AIUpdateInterface *m_ai;
	UnsignedByte m_unmodelled208[0x344 - 0x208];
	UnsignedByte m_privateStatus;
};

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *m_next;
};

// Runs a filter and everything linked behind it.
class BfmeThingEQ
{
public:
	unsigned char bfmeAskEQ(void *object);
};

// The attack filter; its table 0x010956C4 is owned as data, so the constructor
// stores that address, as in AIUpdateInterfacePrivateAttackPosition.cpp.
extern const void *g_010956C4[];
class __declspec(novtable) RelationshipFilter : public PartitionFilter
{
public:
	RelationshipFilter(const Object *obj, Int attackType, Int source)
	{
		*(volatile unsigned int *)this = (unsigned int)g_010956C4;
		m_obj = obj;
		m_attackType = attackType;
		m_source = source;
	}
	virtual bool Allow(const Object &) const;

	Bool allows(Object *obj) { return ((BfmeThingEQ *)this)->bfmeAskEQ(obj); }

private:
	const Object *m_obj;
	Int m_attackType;
	Int m_source;
};

class GameLogic
{
public:
	Object *findObjectByID(Int id);
	UnsignedInt getFrame() const { return m_frame; }

private:
	UnsignedByte m_unmodelled00[0x3c];
	UnsignedInt m_frame;
};

class ScriptEngine
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual Object *getUnitNamed(Parameter *parameter);		// vtable+0x68
};

extern GameLogic *TheGameLogic;
extern ScriptEngine *TheScriptEngine;

class ScriptConditions
{
protected:
	Bool evaluateRva00329E00(Parameter *pUnitParm);
};

extern Bool rva0014ca60(BfmeOutOfWeaponRangeObject *source, BfmeOutOfWeaponRangeObject *target);
// The range test takes its own view of Object.
inline Bool isOutOfWeaponRange(Object *source, Object *target)
{
	typedef BfmeOutOfWeaponRangeObject View;
	return rva0014ca60((View *)source, (View *)target);
}

// Never called and never defined. Naming &ai in a dead branch keeps the
// interface pointer in memory, which is where retail holds it.
void rva00329E00AddressTaken(AIUpdateInterface **ai);

Bool ScriptConditions::evaluateRva00329E00(Parameter *pUnitParm)
{
	Object *unit = TheScriptEngine->getUnitNamed(pUnitParm);
	if (unit)
	{
		AIUpdateInterface *ai = unit->getAIUpdateInterface();
		if (0)
			rva00329E00AddressTaken(&ai);
		if (ai && ai->isIdle())
		{
			BodyModuleInterface *body = unit->getBodyModule();
			if (!body)
				return false;
			UnsignedInt frame = TheGameLogic->getFrame();
			if (body->getLastDamageTimestamp() + 25 < frame)
				return false;
			const DamageInfo *info = body->getLastDamageInfo();
			if (!info)
				return false;
			Int sourceID = info->m_sourceID;
			Object *attacker = TheGameLogic->findObjectByID(sourceID);
			if (!attacker || attacker->isEffectivelyDead())
				return false;
			RelationshipFilter filter(unit, 2, 0);
			if (!filter.allows(attacker))
				return true;
			if (ai->isQuickPathAvailable(attacker->getPosition()))
				return false;
			return !isOutOfWeaponRange(unit, attacker);
		}
	}
	return false;
}
