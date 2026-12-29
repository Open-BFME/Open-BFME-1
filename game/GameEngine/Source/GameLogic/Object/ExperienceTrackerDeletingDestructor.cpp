// cl: /DNDEBUG /MD /EHsc

// Open-BFME: ExperienceTracker scalar-deleting destructor at retail
// 0x001B2660 (30 bytes). The matched ExperienceTracker constructor at
// 0x001B2570, complete BFME destructor at 0x001B22F0, and named progression
// methods/member layout establish the authentic class identity.

class Xfer;

#include "../../../Include/Common/bfme_table_slot.h"
// Retail table 0x0109C990: deleting destructor, 0x001B2090, 0x001B2370, xfer 0x001B2130.
extern "C" void __identifier("?bfmeForward@Gen_001B2090@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001b2370@@QAEIXZ")() throw(...);

// Same virtual layout as ExperienceTrackerBFMEDtor.cpp so both TUs emit the
// same 16-byte ??_7ExperienceTracker@@6B@ COMDAT instead of a competing
// 4-byte copy that is not retail's body.
class Snapshot
{
public:
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void xfer(Xfer *xfer) = 0;
};

class ExperienceTracker : public Snapshot
{
public:
	__declspec(noinline) virtual ~ExperienceTracker();
	BFME_TABLE_SLOT( tableSlot01, Snapshot, "?bfmeForward@Gen_001B2090@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Snapshot, "?m@Gen_001b2370@@QAEIXZ" )
	virtual void xfer(Xfer *xfer);
};

// ~ExperienceTracker is matched out of line (ExperienceTrackerBFMEDtor.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceExperienceTrackerDeletingDestructorCopy(const ExperienceTracker &that)
{
	ExperienceTracker value(that);
}

void Force_ExperienceTracker_Deleting_Destructor(ExperienceTracker *value)
{
	delete value;
}
