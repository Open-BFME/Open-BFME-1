// cl: /DNDEBUG /MD
// BFME AIPickUpCrateState::computePath at retail 0x0016B380.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"

class AIUpdateInterface
{
public:
	void requestPath(Coord3D *goal, Bool adjustsDestination);

	char m_pad00[0x31e];
	Bool m_waitingForPath;
	char m_pad31f[7];
	Bool m_isBlockedAndStuck;
};

struct Object
{
	char m_pad00[0x204];
	AIUpdateInterface *m_ai;
};

struct StateMachine
{
	char m_pad00[0x10];
	Object *m_owner;
};

class AIPickUpCrateState
{
protected:
	virtual Bool computePath();

	char m_pad00[0x18];
	StateMachine *m_machine;
	char m_pad20[4];
	Coord3D m_goalPosition;
	char m_pad30[0x1d];
	Bool m_waitingForPath;
	Bool m_tryOneMoreRepath;
	char m_pad4f[1];
	int m_delayCounter;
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

typedef void (__cdecl *CritterDesyncLog)(void *, const char *);

Bool AIPickUpCrateState::computePath()
{
	if (g_012F0239 && g_012ED4FC)
	{
		((CritterDesyncLog)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: ComputePath4");
	}

	AIUpdateInterface *ai = m_machine->m_owner->m_ai;
	if (ai->m_isBlockedAndStuck)
	{
		int delay = m_delayCounter;
		if (delay > 0)
		{
			m_delayCounter = --delay;
			ai->requestPath(&m_goalPosition, true);
			m_waitingForPath = ai->m_waitingForPath;
			return true;
		}
		return false;
	}
	return true;
}
