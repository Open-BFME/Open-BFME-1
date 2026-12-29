// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// The base table these destructors restore last is 0x01073744, Snapshot's
// (??0Snapshot at 0x0006B180 installs it); SubsystemInterface's is 0x01141640.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?sync@Rva004095F0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00409540Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_004095A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva00409840Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0040aea0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?transfer@BuffTransfer0040A260@@QAEXPAVXfer@@@Z")() throw(...);

// The slot order after the destructor is load, name, transfer: 0x00409540
// returns a name and 0x004095A0 takes one argument.
class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void loadPostProcess() = 0;
	virtual void getSnapshotName() = 0;
	virtual void xfer() = 0;
};

class BuffOwned
{
public:
	virtual ~BuffOwned();
};

class Rva0040AD80ReferenceState
{
public:
	void releaseReferences();
};

class BuffEntryTail : public Snapshot
{
public:
	virtual ~BuffEntryTail() { cleanup(); }
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( loadPostProcess, BuffEntryTail, "?sync@Rva004095F0@@QAEXXZ" )
	BFME_TABLE_SLOT( getSnapshotName, BuffEntryTail, "?name@Rva00409540Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( xfer, BuffEntryTail, "?bfmeSeed@Gen_004095A0@@QAEXPAVBfmeSeedTarget@@@Z" )
	void cleanup();
	char m_retailTail[0x10];
};

class BuffEntry : public Snapshot
{
public:
	virtual ~BuffEntry();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( loadPostProcess, BuffEntry, "?Rva00409840Noop@@YAXXZ" )
	BFME_TABLE_SLOT( getSnapshotName, BuffEntry, "?m@Gen_0040aea0@@QAEIXZ" )
	BFME_TABLE_SLOT( xfer, BuffEntry, "?transfer@BuffTransfer0040A260@@QAEXPAVXfer@@@Z" )

private:
	char m_head[0x14];
	BuffOwned *m_owned;
	int m_link;
	char m_middle[0x10];
	BuffEntryTail m_tail;
};

// ?Rva00015479Cleanup@BuffEntryTail@@QAEXXZ
void BuffEntryTail::cleanup()
{
	reinterpret_cast<Rva0040AD80ReferenceState *>(this)->releaseReferences();
}

BuffEntry::~BuffEntry()
{
	if (m_owned != 0)
	{
		delete m_owned;
		m_owned = 0;
	}
	m_link = 0;
}
