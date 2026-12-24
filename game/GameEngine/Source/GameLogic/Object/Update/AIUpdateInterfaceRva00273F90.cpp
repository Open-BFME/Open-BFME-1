// cl: /DNDEBUG /MD /EHsc
//
// Main update of AIUpdateInterface, retail 0x00273F90, 917 bytes. The matched
// AIUpdateInterface::update (0x0027E5A0, AIUpdateInterfaceUpdate.cpp) calls it
// when the quick update does not apply, so that name is taken and this body
// keeps an address name. The flow is Zero Hour's AIUpdateInterface::update
// (AIUpdate.cpp); the part before the state machine tick follows Open BFME 2,
// Rva0026A05DUpdate.cpp. Offsets, bits and callees are BFME 1's own.
//
// Two details decide the code:
//  * The turret helper 0x00273000 is defined below as a call-only copy of
//    AIUpdateTurretUpdate00273000.cpp. The compiler then sees that it does not
//    keep the address of the sleep time, and keeps that value in EBX as well.
//  * In the +0x5C block the dead branch falls through to the common return and
//    the live branch returns by itself. That keeps the dead branch's copy of
//    the shared tail, with the live branch placed after the return.
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../../../Include/Common/Enums/KindOfType.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

enum ObjectID
{
	INVALID_ID = 0
};

enum ObjectStatusTypes
{
	OBJECT_STATUS_BIT_70 = 70					///< retail Object+0x98 & 0x40
};

// Bits whose names are not proven for BFME 1.
enum
{
	MODELCONDITION_BIT_60 = 60,					///< retail Object+0x114 & 0x10000000
	MODELCONDITION_BIT_146 = 146,				///< retail Object+0x120 & 0x40000
	AI_STATE_13 = 13							///< state a dead unit is locked into
};
static const KindOfType KINDOF_BIT_108 = (KindOfType)108;
static const KindOfType KINDOF_BIT_164 = (KindOfType)164;

#define PATHFIND_CELL_SIZE_SQR 100.0f

#define BFME_HAVE_OBJECTID
#define BFME_HAVE_COORD3D
#define THING_TU_MEMBERS \
	Bool isKindOf( KindOfType type ) const; \
	const Coord3D *getPosition() const { return &m_cachedPos; }
#define OBJECT_TU_MEMBERS \
	void bfmeTriggerEatSpecialPower( const Object *target ); \
	void clearStatus( ObjectStatusTypes bit ); \
	void notifyModelConditionChanged(); \
	Int getLayer() const; \
	Bool isEffectivelyDead() const { return (m_privateStatus & 1) != 0; } \
	UnsignedInt testStatus( ObjectStatusTypes bit ) const { return m_status[bit >> 5] & (1U << (bit & 31)); } \
	__forceinline void clearModelConditionState( Int bit ) \
	{ \
		if ( m_modelConditionFlags[bit >> 5] & (1U << (bit & 31)) ) \
		{ \
			m_modelConditionFlags[bit >> 5] &= ~(1U << (bit & 31)); \
			notifyModelConditionChanged(); \
		} \
	}
#include "../object.h"

class PhysicsBehavior
{
public:
	unsigned char pad00[0x5C];
	Bool m_flag5C;								///< retail this+0x5C
};

class GameLogic
{
public:
	Object *findObjectByID( ObjectID id );
	UnsignedInt getFrame() const { return m_frame; }

private:
	unsigned char pad00[0x3C];
	UnsignedInt m_frame;						///< retail this+0x3C
};
extern GameLogic *TheGameLogic;

class Pathfinder
{
public:
	void removeGoal003E3D20( Object *obj );
	Bool goalPosition( Object *obj, Coord3D *pos );
	void snapPosition( Object *obj, Coord3D *pos );
	Bool queueForPath( ObjectID id );
};

// The pinned spelling of Pathfinder's five-argument updateGoal (0x003E9720).
class BfmeIdlePathfinder
{
public:
	void updateGoal( Object *obj, const Coord3D *pos, int layer, const char *file, int line );
};

class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }

private:
	unsigned char pad00[0x0C];
	Pathfinder *m_pathfinder;					///< retail this+0x0C
};
extern AI *TheAI;

// Matched predicate 0x000A0060, called here on the state machine.
class Gen_000A0060
{
public:
	Bool bfmeQuery();
};

// Matched 0x00272CD0, called on the whole AIUpdateInterface.
class Rva00272CD0Updater
{
public:
	void refreshCachedFlags();
};

class State
{
public:
	void *m_vfptr;
	Int m_ID;									///< retail this+0x04
};

class AIStateMachine
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual Int updateStateMachine();			///< vtable +0x10
	virtual void reset();						///< vtable +0x14
	virtual void slot06();
	virtual void slot07();
	virtual void setState( Int newStateID );	///< vtable +0x20
	Int getCurrentStateID() const { return m_currentState ? m_currentState->m_ID : 999999; }

	unsigned char pad04[0x1C - 0x04];
	State *m_currentState;						///< retail this+0x1C
	unsigned char pad20[0x40 - 0x20];
	Bool m_locked;								///< retail this+0x40
};

class TurretAI
{
public:
	UpdateSleepTime updateTurretAI();
};

// Matched getter 0x001BF040: the ObjectID the object is tied to.
class BfmeThingCO
{
public:
	int bfmeAskCO();
};

// Matched 0x00170460: clears the temporary state; retail calls it directly.
class Rva00170460AIStateMachine
{
public:
	virtual void clear();
};

template <int N> class AIUpdateVSlots : public AIUpdateVSlots<N - 1>
{
public:
	virtual void gap( char (*)[N] ) = 0;
};
template <> class AIUpdateVSlots<0>
{
};

class UpdateModuleBase : public AIUpdateVSlots<96>
{
public:
	virtual Bool isIdle();						///< vtable +0x180
	virtual void slot97();
	virtual void slot98();
	virtual Bool slot99();						///< vtable +0x18C
	virtual void slot100();
	virtual void slot101();
	virtual void slot102();
	virtual void slot103();
	virtual void slot104();
	virtual void slot105();
	virtual void slot106();
	virtual void slot107();
	virtual void slot108();
	virtual void slot109();
	virtual void slot110();
	virtual void slot111();
	virtual void slot112();
	virtual void slot113();
	virtual void slot114();
	virtual void slot115();
	virtual void slot116();
	virtual void slot117();
	virtual void slot118();
	virtual void slot119();
	virtual void slot120();
	virtual void slot121();
	virtual void setLocomotorGoalNone();			///< vtable +0x1E8
	virtual void slot123();
	virtual void slot124();
	virtual void slot125();
	virtual void slot126();
	virtual void slot127();
	virtual void slot128();
	virtual void slot129();
	virtual void slot130();
	virtual void slot131();
	virtual void slot132();
	virtual Int doLocomotor();					///< vtable +0x214

protected:
	const void *m_moduleData;					///< +0x04
	Object *m_object;							///< +0x08
	void *m_field0C;
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
	UnsignedInt m_field14, m_field18, m_field1C;
};

class AICommandInterface
{
public:
	virtual void aiDoCommand( const void *parms ) = 0;
};

class AIUpdateInterface : public UpdateModuleBase, public UpdateModuleInterface, public AICommandInterface
{
public:
	void destroyPath();
	void ignoreObstacle( const Object *obj );

	// Call-only copy of the matched 0x00273000, see the note at the top.
	__declspec(noinline) void rva00273000( Object *obj, UpdateSleepTime *sleep )
	{
		AIUpdateInterface *ai = obj->m_ai;
		if ( ai != 0 && ai->slot99() )
			return;
		if ( obj->m_privateStatus & 1 )
			return;
		if ( (obj->m_disabledMask & 0x04) || (obj->m_disabledMask & 0x10) )
			return;

		for ( int i = 0; i < 2; i++ )
		{
			TurretAI *turret = m_turretAI[i];
			if ( turret != 0 )
			{
				UpdateSleepTime tmp = turret->updateTurretAI();
				if ( tmp < *sleep )
					*sleep = tmp;
			}
		}
	}

	Object *getObject() { return m_object; }
	const Object *getObject() const { return m_object; }

	UpdateSleepTime rva00273F90();

private:
	unsigned char pad024[0x30 - 0x24];
	AIStateMachine *m_stateMachine;	///< +0x30
	unsigned char pad034[0x13C - 0x34];
	const void *m_completedWaypoint;			///< +0x13C
	unsigned char pad140[0x17C - 0x140];
	UnsignedInt m_queueForPathFrame;			///< +0x17C
	Coord3D m_finalPosition;					///< +0x180
	unsigned char pad18c[0x1D8 - 0x18C];
	Int m_mode1D8;								///< +0x1D8
	unsigned char pad1dc[0x1E8 - 0x1DC];
	TurretAI *m_turretAI[2];					///< +0x1E8
	unsigned char pad1f0[0x31D - 0x1F0];
	Bool m_flag31D;								///< +0x31D
	unsigned char pad31e[0x323 - 0x31E];
	Bool m_movementComplete;					///< +0x323
	unsigned char pad324[0x32B - 0x324];
	Bool m_isAiDead;							///< +0x32B
	unsigned char pad32c[0x330 - 0x32C];
	Bool m_isInUpdate;							///< +0x330
	unsigned char pad331[0x336 - 0x331];
	Bool m_flag336;								///< +0x336
};

// ?rva00273F90@AIUpdateInterface@@QAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime AIUpdateInterface::rva00273F90()
{
	Object *obj = getObject();
	if ( obj->isEffectivelyDead() && obj->testStatus( OBJECT_STATUS_BIT_70 ) )
	{
		Object *rider = TheGameLogic->findObjectByID( (ObjectID)((BfmeThingCO *)obj)->bfmeAskCO() );
		if ( rider && rider->isKindOf( KINDOF_BIT_164 ) )
		{
			rider->bfmeTriggerEatSpecialPower( obj );
			obj->clearStatus( OBJECT_STATUS_BIT_70 );
		}
	}
	((Rva00272CD0Updater *)this)->refreshCachedFlags();
	if ( obj->m_physics && obj->m_physics->m_flag5C )
	{
		if ( obj->isEffectivelyDead() )
		{
			if ( m_stateMachine->getCurrentStateID() == AI_STATE_13 || ((Gen_000A0060 *)m_stateMachine)->bfmeQuery() )
				return UPDATE_SLEEP_NONE;
			m_stateMachine->setState( AI_STATE_13 );
			getObject()->clearModelConditionState( MODELCONDITION_BIT_60 );
			getObject()->clearModelConditionState( MODELCONDITION_BIT_146 );
		}
		else
		{
			if ( m_stateMachine->getCurrentStateID() != 0 )
			{
				destroyPath();
				setLocomotorGoalNone();
			}
			TheAI->pathfinder()->removeGoal003E3D20( obj );
			getObject()->clearModelConditionState( MODELCONDITION_BIT_60 );
			getObject()->clearModelConditionState( MODELCONDITION_BIT_146 );
			return UPDATE_SLEEP_NONE;
		}
		return UPDATE_SLEEP_NONE;
	}

	if ( !isIdle() )
		m_flag336 = true;
	m_isInUpdate = true;
	m_completedWaypoint = 0;
	UpdateSleepTime subMachineSleep = UPDATE_SLEEP_FOREVER;
	int stateSleep = m_stateMachine->updateStateMachine();
	if ( stateSleep > 0 )
	{
		if ( stateSleep < subMachineSleep )
			subMachineSleep = (UpdateSleepTime)stateSleep;
	}
	else
		subMachineSleep = UPDATE_SLEEP_NONE;
	if ( slot99() )
		return subMachineSleep;

	if ( m_movementComplete )
	{
		m_queueForPathFrame = 0;
		destroyPath();
		if ( m_mode1D8 != 3 )
			setLocomotorGoalNone();
		getObject()->clearModelConditionState( MODELCONDITION_BIT_60 );
		getObject()->clearModelConditionState( MODELCONDITION_BIT_146 );
		Coord3D goalPos;
		if ( TheAI->pathfinder()->goalPosition( getObject(), &goalPos ) )
		{
			Real dx = goalPos.x - getObject()->getPosition()->x;
			Real dy = goalPos.y - getObject()->getPosition()->y;
			if ( dx * dx + dy * dy >= PATHFIND_CELL_SIZE_SQR )
			{
				goalPos = *getObject()->getPosition();
				TheAI->pathfinder()->snapPosition( getObject(), &goalPos );
			}
			m_finalPosition = goalPos;
			m_flag31D = false;
			if ( !obj->isKindOf( KINDOF_BIT_108 ) )
				((BfmeIdlePathfinder *)TheAI->pathfinder())->updateGoal( obj, &goalPos, getObject()->getLayer(),
					"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate.cpp", 0x75f );
		}
		m_movementComplete = false;
		ignoreObstacle( 0 );
	}

	UnsignedInt now = TheGameLogic->getFrame();
	if ( m_queueForPathFrame != 0 )
	{
		if ( now >= m_queueForPathFrame )
		{
			TheAI->pathfinder()->queueForPath( getObject()->m_id );
			m_queueForPathFrame = 0;
		}
		else
		{
			UnsignedInt sleepForPathDelta = m_queueForPathFrame - now;
			if ( sleepForPathDelta < (UnsignedInt)subMachineSleep )
				subMachineSleep = (UpdateSleepTime)sleepForPathDelta;
		}
	}
	rva00273000( obj, &subMachineSleep );

	int sleep;
	if ( m_isAiDead && m_stateMachine->getCurrentStateID() != AI_STATE_13 )
	{
		((Rva00170460AIStateMachine *)m_stateMachine)->Rva00170460AIStateMachine::clear();
		m_stateMachine->reset();
		m_stateMachine->setState( AI_STATE_13 );
		m_stateMachine->m_locked = true;
		sleep = UPDATE_SLEEP_NONE;
	}
	else
		sleep = subMachineSleep;

	int locomotorSleep = doLocomotor();
	if ( locomotorSleep < sleep )
		sleep = locomotorSleep;

	m_isInUpdate = false;
	if ( m_completedWaypoint != 0 )
		return UPDATE_SLEEP_NONE;
	return (UpdateSleepTime)sleep;
}
