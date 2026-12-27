// cl: /DNDEBUG /MD
// Retail 0x00178E30: the BFME move-state ComputePath31 body.

#include "../../../Include/Common/ScalarTypes.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"

class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface
{
public:
	void requestPath(Coord3D *goal, Bool adjustsDestination);
	void friend_startingMove();

private:
	unsigned char m_pad00[0x31e];

public:
	Bool m_waitingForPath;
};

#include "../Object/object.h"

struct Rva00178E30StateMachine
{
	unsigned char m_pad00[0x10];
	Object *m_owner;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIInternalMoveToState
{
public:
	virtual void baseSlot();

protected:
	unsigned char m_pad00[0x18];
	Rva00178E30StateMachine *m_machine;
	unsigned char m_pad20[4];
	Coord3D m_goalPosition;
	unsigned char m_pad30[0x1d];
	Bool m_waitingForPath;

	Bool getAdjustsDestination() const;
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
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);

typedef void (__cdecl *Rva00178E30CritterDesyncLog)(void *, const char *);

class Rva00178E30State : public AIInternalMoveToState
{
public:
	Bool computePath();
};

Bool Rva00178E30State::computePath()
{
	if (g_012F0239 && g_012ED4FC)
	{
		((Rva00178E30CritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: ComputePath31");
	}

	AIUpdateInterface *ai = m_machine->m_owner->m_ai;
	ai->requestPath(&m_goalPosition, getAdjustsDestination());
	m_waitingForPath = ai->m_waitingForPath;
	ai->friend_startingMove();
	return true;
}
