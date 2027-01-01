// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/Enums/StateReturnType.h"


#include "../../../Include/Common/ScalarTypes.h"

#include "../../../../Libraries/Source/math/MathCoord3D.h"

class StateMachine;
class Object;
class AIUpdateInterface
{
public:
	void setDesiredSpeed(float speed);
};
class AIGroup;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
// Declared only to spell the callee ?onEnter@AIInternalMoveToState@@UAE?AW4StateReturnType@@XZ
// (0x00021E27, its retail thunk, defined in AIInternalMoveToStateThunks.cpp).
class AIInternalMoveToState
{
public:
	virtual StateReturnType onEnter();
};

struct BfmeMoveStateFields
{
	UnsignedByte m_padding00[0x1c];
	StateMachine *m_machine;
	UnsignedByte m_padding20[4];
	Coord3D m_goalPosition;
	UnsignedByte m_padding30[0x1c];
	UnsignedByte m_adjustDestinations;
};

// Retail 0x012F0239 is ?Glo012F0239@@3_NA (data_rows.csv,
// S3CritterDesyncCountdown.cpp); g_012F0239 was only a pin nothing defines.
extern bool Glo012F0239;
#define g_012F0239 ( *(UnsignedByte *)&Glo012F0239 )
// Retail 0x012ED4FC is ?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A
// (data_rows.csv); g_012ED4FC was only a pin nothing defines.
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
#define g_012ED4FC ( (void *)TheCRCParameterCheck )
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);
extern void j_00012f17();
extern void j_000300bc();
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);

typedef void (__cdecl *CritterDesyncLog)(void *, const char *);
typedef Object *(__fastcall *GetGoalObject)(StateMachine *);
typedef AIGroup *(__fastcall *GetGroup)(AIUpdateInterface *);
typedef float (__fastcall *GetSpeed)(AIGroup *);
typedef const Coord3D *(__fastcall *GetContainedObjectPosition)(void *);

class AIMoveToPositionAndEnterState
{
public:
	virtual StateReturnType onEnter();
};

// ?onEnter@AIMoveToPositionAndEnterState@@UAE?AW4StateReturnType@@XZ
StateReturnType AIMoveToPositionAndEnterState::onEnter()
{
	BfmeMoveStateFields *self = (BfmeMoveStateFields *)this;
	if (g_012F0239 && g_012ED4FC)
	{
		((CritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: setAdjustDestination(FALSE) 61");
	}

	self->m_adjustDestinations = 0;
	Object *goal = ((GetGoalObject)__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"))(self->m_machine);
	void *contain = *(void **)((UnsignedByte *)goal + 0x1fc);
	const Coord3D *position = ((GetContainedObjectPosition)
		(*(void ***)contain)[0x148 / sizeof(void *)])(contain);
	self->m_goalPosition = *position;
	StateReturnType ret = ((AIInternalMoveToState *)self)->AIInternalMoveToState::onEnter();

	Object *owner = *(Object **)((UnsignedByte *)self->m_machine + 0x10);
	if (*(void **)((UnsignedByte *)owner + 0x31c))
	{
		AIUpdateInterface *ai = *(AIUpdateInterface **)((UnsignedByte *)owner + 0x204);
		AIGroup *group = ((GetGroup)j_00012f17)(ai);
		if (group)
		{
			ai->setDesiredSpeed(((GetSpeed)j_000300bc)(group));
		}
	}
	return ret;
}
