// cl: /DNDEBUG /MD /EHsc

// Five members destroyed in reverse declaration order -- the strings at +0x18
// and +0x14, then the three references at +0x10, +0x0C and +0x08 -- with the
// unwind state counting down 4 to 0, which is a single class's member list. The
// class installs its own vptr at entry so it is not novtable, and the store of
// 0x01073744 at the end is Snapshot's, from the base destructor inlined last.
//
// The reference release is `delete this` inside Release_Ref. That is what keeps
// the second null test in each of the three copies: the caller has already
// tested the pointer, but once Release_Ref is inlined its `this` is a value the
// optimiser does not connect to what the caller tested, so the delete keeps its
// own check.
//
// InterlockedDecrement is dllimport, so the call goes through the import table.
// With three uses the compiler loads the table entry into ebx once rather than
// spelling out call dword ptr [...] at each site.
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *lpAddend);

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class RefCountedThing
{
public:
	virtual ~RefCountedThing();

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0) {
			delete this;
		}
	}

	long m_refCount;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

#include "../../../../Include/Common/bfme_module_data_slots.h"
#include "../../../../../Libraries/Source/templates/templates_referenceptr.h"

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/HordeUpdate.h
class HordeUpdateModuleData : public Snapshot
{
public:
	virtual ~HordeUpdateModuleData();

private:
	unsigned char m_gap0[0x04];
	ReferencePtr<RefCountedThing> m_ref0;
	ReferencePtr<RefCountedThing> m_ref1;
	ReferencePtr<RefCountedThing> m_ref2;
	AsciiString m_name0;
	AsciiString m_name1;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_OWN_SLOTS( HordeUpdateModuleData )
};

// ??1HordeUpdateModuleData@@UAE@XZ
HordeUpdateModuleData::~HordeUpdateModuleData()
{
}
