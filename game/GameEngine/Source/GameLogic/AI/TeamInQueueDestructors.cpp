// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift TeamInQueue dtor MASM dump to clean C++.
// Retail @0x00160ED0: public virtual SEH dtor walking the m_workOrders
// linked list (+0x14) and deleting each node (m_next at +0x0C) via its
// scalar deleting destructor, then inlining m_team->setActive() (flag bytes
// at +0x31/+0x32) and nulling the list head. Unlike ZH, BFME's TeamInQueue
// has a single base (no Snapshot subobject) and uses plain delete.

// The emitted scalar wrapper routes via ILT 0x0002C1B5 to 0x00160ED0.
// Vtable 0x00C96940 names TeamInQueue and routes slot zero via 0x000475AA.
// WorkOrder+4: matched AIPlayer::dozerInQueue loads [edx+4] at 0x001657A0
// and tests the ThingTemplate kind flags at +0xC8; AIPlayer.h names it m_thing.
class ThingTemplate;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@TeamInQueue@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?GetSnapshotName@TeamInQueue@@MAEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@TeamInQueue@@MAEXPAVXfer@@@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPlayer.h
class WorkOrder
{
public:
	virtual ~WorkOrder();
	const ThingTemplate *m_thing;
	int m_08;
	WorkOrder *m_next;	// +0x0c
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Team.h
class Team
{
	unsigned char m_pad[0x31];
public:
	unsigned char m_active;	// +0x31
	unsigned char m_created;	// +0x32
	void setActive() { if (!m_active) { m_created = 1; m_active = 1; } }
};

class TeamInQueueBase
{
public:
	virtual ~TeamInQueueBase() {}
	void *m_dlink1a;	// +0x04
	void *m_dlink1b;	// +0x08
	void *m_dlink2a;	// +0x0c
	void *m_dlink2b;	// +0x10
public:
	BFME_TABLE_BASE
	virtual void teamInQueueBaseSlot01() = 0;
	virtual void teamInQueueBaseSlot02() = 0;
	virtual void teamInQueueBaseSlot03() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPlayer.h
class TeamInQueue : public TeamInQueueBase
{
public:
	virtual ~TeamInQueue();

public:
	WorkOrder *m_workOrders;	// +0x14
	unsigned char m_priorityBuild;	// +0x18
	Team *m_team;	// +0x1c
public:
	BFME_TABLE_SLOT( teamInQueueBaseSlot01, TeamInQueueBase, "?loadPostProcess@TeamInQueue@@MAEXXZ" )
	BFME_TABLE_SLOT( teamInQueueBaseSlot02, TeamInQueueBase, "?GetSnapshotName@TeamInQueue@@MAEPBDXZ" )
	BFME_TABLE_SLOT( teamInQueueBaseSlot03, TeamInQueueBase, "?xfer@TeamInQueue@@MAEXPAVXfer@@@Z" )
};

// ??1TeamInQueue@@UAE@XZ
TeamInQueue::~TeamInQueue()
{
	WorkOrder *order, *next;

	for (order = m_workOrders; order; order = next)
	{
		next = order->m_next;
		delete order;
	}
	// If we have a team, activate it.  If it is empty, Team.cpp will remove empty active teams.
	if (m_team) m_team->setActive();
	m_workOrders = 0;
}
