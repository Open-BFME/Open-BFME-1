// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x00173B90: the BFME move-away-from-repulsors entry body.  This
// variant receives the repulsor through the state-machine helper directly;
// unlike the adjacent 0x00173D50 body it does not evaluate a vision range.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/ObjectID.h"




#include "../../../Include/Common/Enums/StateReturnType.h"






class ModelConditionFlags
{
public:
	// No test()/set() members here: this one-word view's inline copies
	// would be emitted as ?test/?set@ModelConditionFlags COMDATs ahead of
	// the bitset copy every other TU emits; set goes through a file-static
	// helper instead.

	UnsignedInt m_bits;
};

static inline void setModelConditionBit(ModelConditionFlags &flags, int condition)
{
	flags.m_bits |= 1u << condition;
}

#define BFME_VTABLE_SLOT(offset) virtual void slot##offset();
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterfaceVTable
{
public:
	BFME_VTABLE_SLOT(000) BFME_VTABLE_SLOT(004) BFME_VTABLE_SLOT(008) BFME_VTABLE_SLOT(00C)
	BFME_VTABLE_SLOT(010) BFME_VTABLE_SLOT(014) BFME_VTABLE_SLOT(018) BFME_VTABLE_SLOT(01C)
	BFME_VTABLE_SLOT(020) BFME_VTABLE_SLOT(024) BFME_VTABLE_SLOT(028) BFME_VTABLE_SLOT(02C)
	BFME_VTABLE_SLOT(030) BFME_VTABLE_SLOT(034) BFME_VTABLE_SLOT(038) BFME_VTABLE_SLOT(03C)
	BFME_VTABLE_SLOT(040) BFME_VTABLE_SLOT(044) BFME_VTABLE_SLOT(048) BFME_VTABLE_SLOT(04C)
	BFME_VTABLE_SLOT(050) BFME_VTABLE_SLOT(054) BFME_VTABLE_SLOT(058) BFME_VTABLE_SLOT(05C)
	BFME_VTABLE_SLOT(060) BFME_VTABLE_SLOT(064) BFME_VTABLE_SLOT(068) BFME_VTABLE_SLOT(06C)
	BFME_VTABLE_SLOT(070) BFME_VTABLE_SLOT(074) BFME_VTABLE_SLOT(078) BFME_VTABLE_SLOT(07C)
	BFME_VTABLE_SLOT(080) BFME_VTABLE_SLOT(084) BFME_VTABLE_SLOT(088) BFME_VTABLE_SLOT(08C)
	BFME_VTABLE_SLOT(090) BFME_VTABLE_SLOT(094) BFME_VTABLE_SLOT(098) BFME_VTABLE_SLOT(09C)
	BFME_VTABLE_SLOT(0A0) BFME_VTABLE_SLOT(0A4) BFME_VTABLE_SLOT(0A8) BFME_VTABLE_SLOT(0AC)
	BFME_VTABLE_SLOT(0B0) BFME_VTABLE_SLOT(0B4) BFME_VTABLE_SLOT(0B8) BFME_VTABLE_SLOT(0BC)
	BFME_VTABLE_SLOT(0C0) BFME_VTABLE_SLOT(0C4) BFME_VTABLE_SLOT(0C8) BFME_VTABLE_SLOT(0CC)
	BFME_VTABLE_SLOT(0D0) BFME_VTABLE_SLOT(0D4) BFME_VTABLE_SLOT(0D8) BFME_VTABLE_SLOT(0DC)
	BFME_VTABLE_SLOT(0E0) BFME_VTABLE_SLOT(0E4) BFME_VTABLE_SLOT(0E8) BFME_VTABLE_SLOT(0EC)
	BFME_VTABLE_SLOT(0F0) BFME_VTABLE_SLOT(0F4) BFME_VTABLE_SLOT(0F8) BFME_VTABLE_SLOT(0FC)
	BFME_VTABLE_SLOT(100) BFME_VTABLE_SLOT(104) BFME_VTABLE_SLOT(108) BFME_VTABLE_SLOT(10C)
	BFME_VTABLE_SLOT(110) BFME_VTABLE_SLOT(114) BFME_VTABLE_SLOT(118) BFME_VTABLE_SLOT(11C)
	BFME_VTABLE_SLOT(120) BFME_VTABLE_SLOT(124) BFME_VTABLE_SLOT(128) BFME_VTABLE_SLOT(12C)
	BFME_VTABLE_SLOT(130) BFME_VTABLE_SLOT(134) BFME_VTABLE_SLOT(138) BFME_VTABLE_SLOT(13C)
	BFME_VTABLE_SLOT(140) BFME_VTABLE_SLOT(144) BFME_VTABLE_SLOT(148) BFME_VTABLE_SLOT(14C)
	BFME_VTABLE_SLOT(150) BFME_VTABLE_SLOT(154) BFME_VTABLE_SLOT(158) BFME_VTABLE_SLOT(15C)
	BFME_VTABLE_SLOT(160) BFME_VTABLE_SLOT(164) BFME_VTABLE_SLOT(168) BFME_VTABLE_SLOT(16C)
	BFME_VTABLE_SLOT(170) BFME_VTABLE_SLOT(174) BFME_VTABLE_SLOT(178) BFME_VTABLE_SLOT(17C)
	BFME_VTABLE_SLOT(180) BFME_VTABLE_SLOT(184) BFME_VTABLE_SLOT(188) BFME_VTABLE_SLOT(18C)
	BFME_VTABLE_SLOT(190) BFME_VTABLE_SLOT(194) BFME_VTABLE_SLOT(198) BFME_VTABLE_SLOT(19C)
	BFME_VTABLE_SLOT(1A0) BFME_VTABLE_SLOT(1A4) BFME_VTABLE_SLOT(1A8) BFME_VTABLE_SLOT(1AC)
	BFME_VTABLE_SLOT(1B0) BFME_VTABLE_SLOT(1B4) BFME_VTABLE_SLOT(1B8) BFME_VTABLE_SLOT(1BC)
	BFME_VTABLE_SLOT(1C0) BFME_VTABLE_SLOT(1C4) BFME_VTABLE_SLOT(1C8) BFME_VTABLE_SLOT(1CC)
	BFME_VTABLE_SLOT(1D0) BFME_VTABLE_SLOT(1D4) BFME_VTABLE_SLOT(1D8) BFME_VTABLE_SLOT(1DC)
	BFME_VTABLE_SLOT(1E0) BFME_VTABLE_SLOT(1E4) BFME_VTABLE_SLOT(1E8) BFME_VTABLE_SLOT(1EC)
	BFME_VTABLE_SLOT(1F0) BFME_VTABLE_SLOT(1F4) BFME_VTABLE_SLOT(1F8)
};
#undef BFME_VTABLE_SLOT

class AIUpdateInterface : public AIUpdateInterfaceVTable
{
public:
	virtual void chooseLocomotorSet(unsigned int set);
	void requestSafePath(ObjectID enemyID);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	AIUpdateInterface *getAI() const { return m_ai; }
	ObjectID getID() const { return m_id; }
	void setModelConditionState(int condition)
	{
		if (!((m_modelConditionFlags.m_bits & (1u << condition)) != 0))
		{
			setModelConditionBit(m_modelConditionFlags, condition);
			notifyModelConditionChanged();
		}
	}
	void notifyModelConditionChanged();

	unsigned char m_pad00[0x74];
	ObjectID m_id;
	unsigned char m_pad78[0xa0];
	ModelConditionFlags m_modelConditionFlags;
	unsigned char m_pad11c[0xe8];
	AIUpdateInterface *m_ai;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	Object *getOwner() const { return m_owner; }

private:
	unsigned char m_pad00[0x10];
	Object *m_owner;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class State
{
protected:
	unsigned char m_pad04[0x18];
	StateMachine *m_machine;
};

class AIInternalMoveToState : public State
{
public:
	virtual StateReturnType onEnter();

	Object *getMachineOwner() const { return m_machine->getOwner(); }
	void setAdjustsDestination(Bool adjusts) { m_adjustDestinations = adjusts; }

protected:
	unsigned char m_pad20[4];
	unsigned char m_goalPosition[12];
	unsigned char m_pad30[0x1c];
	Bool m_adjustDestinations;
};

extern void j_00015d02();
class Pathfinder
{
public:
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }

private:
	unsigned char m_pad00[0x0c];
	Pathfinder *m_pathfinder;
};

// Retail 0x012F0239 is ?Glo012F0239@@3_NA (data_rows.csv,
// S3CritterDesyncCountdown.cpp); g_012F0239 was only a pin nothing defines.
extern bool Glo012F0239;
#define g_012F0239 ( *(unsigned char *)&Glo012F0239 )
// Retail 0x012ED4FC is ?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A
// (data_rows.csv); g_012ED4FC was only a pin nothing defines.
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
#define g_012ED4FC ( (void *)TheCRCParameterCheck )
extern AI *TheAI;
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);

typedef void (__cdecl *DebugLogFunction)(void *, const char *);
typedef Object *(__fastcall *GetEnemyFunction)(StateMachine *);

class Rva00173B90State : public AIInternalMoveToState
{
private:
	unsigned int m_okToRepathTimes;
	Bool m_checkForPath;

public:
	virtual StateReturnType onEnter();
};

StateReturnType Rva00173B90State::onEnter()
{
	if (g_012F0239 && g_012ED4FC)
		((DebugLogFunction)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: setAdjustDestination(FALSE) 9");

	setAdjustsDestination(false);
	Object *owner = getMachineOwner();
	Object *enemy = ((GetEnemyFunction)__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))(m_machine);
	AIUpdateInterface *ai = getMachineOwner()->getAI();
	if (!enemy || !ai)
		return STATE_FAILURE;

	ai->chooseLocomotorSet(4);
	if (owner)
		owner->setModelConditionState(12);
	m_okToRepathTimes = 1;
	m_checkForPath = true;
	// Retail calls the incremental-link thunk 0x00015D02 (-> 0x003E3D20).
	typedef void (Pathfinder::*RemoveGoalFn)(Object *);
	union { void (*fn)(); RemoveGoalFn call; } removeGoal = { j_00015d02 };
	(TheAI->pathfinder()->*removeGoal.call)(owner);
	ai->requestSafePath(enemy->getID());
	return AIInternalMoveToState::onEnter();
}
