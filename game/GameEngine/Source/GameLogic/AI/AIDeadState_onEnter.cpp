// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include <bitset>

#include "../../../Include/Common/ScalarTypes.h"



// BFME's ModelState additions put the complete weapon-state block at bits
// 39..56 and the per-slot weapon-use conditions at 116..118.  The later
// ENGAGED condition is bit 147.  The values are also recovered independently
// by WeaponSet::getModelConditionForWeaponSlot and the retail model-state name
// table.
enum ModelConditionFlagType
{
	MODELCONDITION_PREATTACK_A = 39,
	MODELCONDITION_FIRING_A = 40,
	MODELCONDITION_FIRING_OR_PREATTACK_A = 41,
	MODELCONDITION_FIRING_OR_RELOADING_A = 42,
	MODELCONDITION_BETWEEN_FIRING_SHOTS_A = 43,
	MODELCONDITION_RELOADING_A = 44,
	MODELCONDITION_PREATTACK_B = 45,
	MODELCONDITION_FIRING_B = 46,
	MODELCONDITION_FIRING_OR_PREATTACK_B = 47,
	MODELCONDITION_FIRING_OR_RELOADING_B = 48,
	MODELCONDITION_BETWEEN_FIRING_SHOTS_B = 49,
	MODELCONDITION_RELOADING_B = 50,
	MODELCONDITION_PREATTACK_C = 51,
	MODELCONDITION_FIRING_C = 52,
	MODELCONDITION_FIRING_OR_PREATTACK_C = 53,
	MODELCONDITION_FIRING_OR_RELOADING_C = 54,
	MODELCONDITION_BETWEEN_FIRING_SHOTS_C = 55,
	MODELCONDITION_RELOADING_C = 56,
	MODELCONDITION_MOVING = 60,
	MODELCONDITION_DYING = 61,
	MODELCONDITION_USING_WEAPON_A = 116,
	MODELCONDITION_USING_WEAPON_B = 117,
	MODELCONDITION_USING_WEAPON_C = 118,
	MODELCONDITION_ENGAGED = 147
};

template <int NUMBITS>
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	BitFlags()
	{
	}

	BitFlags(BogusInitType, Int bit)
	{
		m_bits.set(bit);
	}

	void set(Int bit)
	{
		m_bits.set(bit);
	}

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<320> ModelConditionFlags;

class Object;

// Retail reaches ScriptEngine::notifyOfObjectCreationOrDestruction through the
// ILT thunk at 0x0003B15B, so the call site names the thunk directly.
extern void j_0003b15b();

class ScriptEngine
{
};

extern ScriptEngine *TheScriptEngine;

class Pathfinder
{
public:
	void removeObjectFromPathfindMap(Object *object);
};

class AI
{
public:
	Pathfinder *pathfinder() const
	{
		return m_pathfinder;
	}

private:
	unsigned char m_unreconstructed_00[0x0C];
	Pathfinder *m_pathfinder;
};

extern AI *TheAI;

#include "../../../Include/Common/Enums/KindOfType.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	Overridable *m_nextOverride;
};

// Retail reaches Overridable::getFinalOverride through the ILT thunk at
// 0x000022BB, so the call site names the thunk directly.
extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	Bool isKindOfLocal(KindOfType kind) const
	{
		return (m_kindof[(UnsignedInt)kind >> 5] & (1 << ((UnsignedInt)kind & 31))) != 0;
	}

private:
	unsigned char m_unreconstructed_08[0xC8 - 0x08];
	UnsignedInt m_kindof[3];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	const ThingTemplate *getTemplateLocal() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl == 0)
			return 0;
		if (tmpl->m_nextOverride)
		{
			typedef const Overridable *(Overridable::*GetFinalOverride)() const;
			union
			{
				void (*fn)();
				GetFinalOverride call;
			} u = { __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ") };
			tmpl = (const ThingTemplate *)(tmpl->m_nextOverride->*u.call)();
		}
		return tmpl;
	}

	Bool isKindOfLocal(KindOfType kind) const
	{
		return getTemplateLocal()->isKindOfLocal(kind);
	}

protected:
	virtual ~Thing();

	const ThingTemplate *m_template;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public Thing
{
public:
	void clearAndSetModelConditionFlags(const ModelConditionFlags &clear,
		const ModelConditionFlags &set);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	unsigned char m_unreconstructed_00[0x10];
	Object *m_owner;
};

#include "../../../Include/Common/Enums/StateReturnType.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class State
{
public:
	virtual StateReturnType onEnter();

protected:
	unsigned char m_unreconstructed_04[0x18];
	StateMachine *m_machine;

	Object *getMachineOwner() const
	{
		return m_machine->m_owner;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIDeadState : public State
{
public:
	virtual StateReturnType onEnter();
};

// ?onEnter@AIDeadState@@UAE?AW4StateReturnType@@XZ
StateReturnType AIDeadState::onEnter()
{
	Object *obj = getMachineOwner();

	if (obj)
	{
		ModelConditionFlags nonDyingStuff;
		nonDyingStuff.set(MODELCONDITION_USING_WEAPON_A);
		nonDyingStuff.set(MODELCONDITION_USING_WEAPON_B);
		nonDyingStuff.set(MODELCONDITION_USING_WEAPON_C);
		nonDyingStuff.set(MODELCONDITION_FIRING_A);
		nonDyingStuff.set(MODELCONDITION_FIRING_B);
		nonDyingStuff.set(MODELCONDITION_FIRING_C);
		nonDyingStuff.set(MODELCONDITION_FIRING_OR_PREATTACK_A);
		nonDyingStuff.set(MODELCONDITION_FIRING_OR_PREATTACK_B);
		nonDyingStuff.set(MODELCONDITION_FIRING_OR_PREATTACK_C);
		nonDyingStuff.set(MODELCONDITION_FIRING_OR_RELOADING_A);
		nonDyingStuff.set(MODELCONDITION_FIRING_OR_RELOADING_B);
		nonDyingStuff.set(MODELCONDITION_FIRING_OR_RELOADING_C);
		nonDyingStuff.set(MODELCONDITION_BETWEEN_FIRING_SHOTS_A);
		nonDyingStuff.set(MODELCONDITION_BETWEEN_FIRING_SHOTS_B);
		nonDyingStuff.set(MODELCONDITION_BETWEEN_FIRING_SHOTS_C);
		nonDyingStuff.set(MODELCONDITION_RELOADING_A);
		nonDyingStuff.set(MODELCONDITION_RELOADING_B);
		nonDyingStuff.set(MODELCONDITION_RELOADING_C);
		nonDyingStuff.set(MODELCONDITION_PREATTACK_A);
		nonDyingStuff.set(MODELCONDITION_PREATTACK_B);
		nonDyingStuff.set(MODELCONDITION_PREATTACK_C);
		nonDyingStuff.set(MODELCONDITION_MOVING);
		nonDyingStuff.set(MODELCONDITION_ENGAGED);

		obj->clearAndSetModelConditionFlags(nonDyingStuff,
			ModelConditionFlags(ModelConditionFlags::kInit, MODELCONDITION_DYING));
		typedef void (ScriptEngine::*NotifyOfObjectCreationOrDestruction)();
		union
		{
			void (*fn)();
			NotifyOfObjectCreationOrDestruction call;
		} u = { j_0003b15b };
		(TheScriptEngine->*u.call)();

		if (obj->isKindOfLocal(KINDOF_INFANTRY))
			TheAI->pathfinder()->removeObjectFromPathfindMap(obj);
	}

	return STATE_CONTINUE;
}
