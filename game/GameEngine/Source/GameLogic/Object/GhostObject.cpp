// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001B3A90Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?assignSecond@ConditionalPointerStoreThunk@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@GhostObjectManager@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001B3AE0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@GhostObjectManager@@MAEXPAVXfer@@@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GhostObject.h
// Slot zero of the dedicated table 0x00C9CE28 is this class's scalar deleting
// destructor (ILT 0x0003837F -> 0x001B3B40): the manager's virtual destructor,
// as in BFME2-Rebuild's Snapshot-derived GhostObjectManager declaration.
class GhostObjectManager
{
	unsigned int m_localPlayer;
	unsigned char m_active;
	unsigned char m_saveLockGhostObjects;

public:
	GhostObjectManager( void );
	virtual ~GhostObjectManager();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GhostObjectManager, "?loadPostProcess@GhostObjectManager@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, GhostObjectManager, "?name@Rva001B3AE0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, GhostObjectManager, "?xfer@GhostObjectManager@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, GhostObjectManager, "?Rva001B3A90Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, GhostObjectManager, "?assignSecond@ConditionalPointerStoreThunk@@QAEXPAX@Z" )
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
};

GhostObjectManager::GhostObjectManager( void )
{
	m_active = 0;
	m_saveLockGhostObjects = 0;
	m_localPlayer = 0;
}

// PUBLIC DATA ////////////////////////////////////////////////////////////////////////////////////
// The ghost manager singleton.  Zero Hour GameLogic/Object/GhostObject.cpp:37
// defines `GhostObjectManager *TheGhostObjectManager = NULL;` next to this
// class; retail holds four loader-zero bytes at VA 0x012EF4FC, and the matched
// GameLogic::init body (RVA 0x0038A1F0) stores the createGhostObjectManager()
// result through that exact address at RVA 0x0038A3FD.
GhostObjectManager *TheGhostObjectManager = 0;
