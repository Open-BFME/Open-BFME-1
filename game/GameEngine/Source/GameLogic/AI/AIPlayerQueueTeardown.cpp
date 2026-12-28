// cl: /DNDEBUG /MD /EHsc
// readable body of ?removeAll_TeamBuildQueue@AIPlayer@@: game/GameEngine/Source/GameLogic/AI/AIPlayer.cpp
// readable body of ?removeAll_TeamReadyQueue@AIPlayer@@: game/GameEngine/Source/GameLogic/AI/AIPlayer.cpp
// readable body of ??1AIPlayer@@UAE@XZ: game/GameEngine/Source/GameLogic/AI/AIPlayer.cpp
//
// Open-BFME: emptying AIPlayer's two team queues, and the destructor that is the
// one caller of both. AIPlayer::clearTeamsInQueue is the other.
//
//   ?removeAll_TeamBuildQueue@  0x001607C0,  82 bytes
//   ?removeAll_TeamReadyQueue@  0x00160990,  82 bytes
//   ?deleteQueue@               0x00160E50,  15 bytes
//   ?clearTeamsInQueue@         0x00160E70,  27 bytes
//   ??1AIPlayer@                0x001613C0,  87 bytes
//
// The destructor is four lines and does nothing else: drain the build queue,
// drain the ready queue, both with a callback that deletes each node. Its own file
// could only declare the two functions it calls; here it sits under them.
//
// The two removeAll bodies are the same DLINK macro expanded twice, with the
// list heads at AIPlayer+0x04 and +0x08. A team in the queues carries TWO link
// pairs, one per list, at node+0x04/+0x08 and node+0x0C/+0x10 -- which is what
// the second body's displacements say, and the reason it is not simply the first
// with a different head. Both inline the whole of dlink_removeFrom: unlink from
// the next, unlink from the previous, and ONLY when there is no previous move
// the list head on to the next. That else arm is the jump over the head store,
// and it is why the two functions differ by exactly one displacement.
//
// Zero Hour's removeAll goes through removeFrom, which first asks isInList.
// Retail asks nothing -- the node it is unlinking is the head, so the question
// has one answer.
//
// The build queue head at +0x04 is the same field AIPlayerDozer.cpp walks when
// it asks whether a dozer has already been ordered.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00160e40@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAccept@Gen_00168910@@AAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?computeSuperweaponTarget@AIPlayer@@UAE_NPBVSpecialPowerTemplate@@PAUCoord3D@@HM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCAA@BfmeThingCAA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?newMap@AIPlayer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?onStructureProduced@AIPlayer@@UAEXPAVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?buildSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?recruitSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@MPBVCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00160E00False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00160E10Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?repairStructure@AIPlayer@@UAEXW4ObjectID@@@Z" )() throw( ... );
extern "C" void __identifier( "?selectSkillset@AIPlayer@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?checkReadyTeams@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?checkQueuedTeams@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@BfmeThingDTK@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?doUpgradesAndSkills@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?findDozer@AIPlayer@@MAEPAVObject@@PBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?queueDozer@AIPlayer@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?selectTeamToBuild@AIPlayer@@MAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?selectTeamToReinforce@AIPlayer@@MAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?startTraining@AIPlayer@@MAE_NPAVWorkOrder@@_NVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?isAGoodIdeaToBuildTeam@AIPlayer@@MAE_NPAVTeamPrototype@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDTK@BfmeThingDTK@@QAEXXZ" )() throw( ... );

class PlayerController
{
protected:
	virtual ~PlayerController() {}
public:
	BFME_TABLE_BASE
	virtual void playerControllerSlot01() = 0;
	virtual void playerControllerSlot02() = 0;
	virtual void playerControllerSlot03() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPlayer.h
class TeamInQueue
{
public:
	virtual ~TeamInQueue();
	void dlink_removeFrom_TeamBuildQueue( TeamInQueue **pListHead )
	{
		if( m_dlink_next_build )
			m_dlink_next_build->m_dlink_prev_build = m_dlink_prev_build;

		if( m_dlink_prev_build )
			m_dlink_prev_build->m_dlink_next_build = m_dlink_next_build;
		else
			*pListHead = m_dlink_next_build;

		m_dlink_prev_build = 0;
		m_dlink_next_build = 0;
	}

	// The ready links here are at +0x0C/+0x10 (0x00160640), as in
	// AIPlayer_aiPreTeamDestroyThunk.cpp. The 0x000EC320 copy in
	// AIPlayer.cpp uses +0x10/+0x14 and must keep its own symbol.
	void dlink_removeFrom_TeamReadyQueue_LocalView( TeamInQueue **pListHead )
	{
		if( m_dlink_next_ready )
			m_dlink_next_ready->m_dlink_prev_ready = m_dlink_prev_ready;

		if( m_dlink_prev_ready )
			m_dlink_prev_ready->m_dlink_next_ready = m_dlink_next_ready;
		else
			*pListHead = m_dlink_next_ready;

		m_dlink_prev_ready = 0;
		m_dlink_next_ready = 0;
	}

private:
	TeamInQueue *m_dlink_prev_build;			// +0x04
	TeamInQueue *m_dlink_next_build;			// +0x08
	TeamInQueue *m_dlink_prev_ready;			// +0x0C
	TeamInQueue *m_dlink_next_ready;			// +0x10
};

// ?deleteQueue@@YAXPAVTeamInQueue@@@Z
static void deleteQueue(TeamInQueue *queueEntry) { if (queueEntry) delete queueEntry; }

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPlayer.h
class AIPlayer : public PlayerController
{
protected:
	typedef void (*RemoveAllProc)( TeamInQueue *queueEntry );

	void clearTeamsInQueue();

public:
	virtual ~AIPlayer();
	void removeAll_TeamBuildQueue( RemoveAllProc removeCallback );
public:
	void removeAll_TeamReadyQueue( RemoveAllProc removeCallback );

private:
	TeamInQueue *m_buildQueueHead;				// +0x04
	TeamInQueue *m_readyQueueHead;				// +0x08
public:
	BFME_TABLE_SLOT( playerControllerSlot01, PlayerController, "?loadPostProcess@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot02, PlayerController, "?m@Gen_00160e40@@QAEIXZ" )
	BFME_TABLE_SLOT( playerControllerSlot03, PlayerController, "?bfmeAccept@Gen_00168910@@AAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( playerControllerSlot04, PlayerController, "?computeSuperweaponTarget@AIPlayer@@UAE_NPBVSpecialPowerTemplate@@PAUCoord3D@@HM@Z" )
	BFME_TABLE_SLOT( playerControllerSlot05, PlayerController, "?bfmeGoCAA@BfmeThingCAA@@QAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot06, PlayerController, "?newMap@AIPlayer@@UAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot07, PlayerController, "?onUnitProduced@AIPlayer@@UAEXPAVObject@@0@Z" )
	BFME_TABLE_SLOT( playerControllerSlot08, PlayerController, "?onStructureProduced@AIPlayer@@UAEXPAVObject@@0@Z" )
	BFME_TABLE_SLOT( playerControllerSlot09, PlayerController, "?buildSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@_N@Z" )
	BFME_TABLE_SLOT( playerControllerSlot10, PlayerController, "?recruitSpecificAITeam@AIPlayer@@UAEXPAVTeamPrototype@@MPBVCoord3D@@@Z" )
	BFME_TABLE_SLOT( playerControllerSlot11, PlayerController, "?get@Rva00160E00False@@QBE_NXZ" )
	BFME_TABLE_SLOT( playerControllerSlot12, PlayerController, "?Rva00160E10Zero@@YAHXZ" )
	BFME_TABLE_SLOT( playerControllerSlot13, PlayerController, "?evaluate@AddressPredicate00160E20@@QAE_NPAX0@Z" )
	BFME_TABLE_SLOT( playerControllerSlot14, PlayerController, "?repairStructure@AIPlayer@@UAEXW4ObjectID@@@Z" )
	BFME_TABLE_SLOT( playerControllerSlot15, PlayerController, "?selectSkillset@AIPlayer@@UAEXH@Z" )
	BFME_TABLE_SLOT( playerControllerSlot16, PlayerController, "?checkReadyTeams@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot17, PlayerController, "?checkQueuedTeams@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot18, PlayerController, "?update@BfmeThingDTK@@QAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot19, PlayerController, "?doUpgradesAndSkills@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot20, PlayerController, "?findDozer@AIPlayer@@MAEPAVObject@@PBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( playerControllerSlot21, PlayerController, "?queueDozer@AIPlayer@@MAEXXZ" )
	BFME_TABLE_SLOT( playerControllerSlot22, PlayerController, "?selectTeamToBuild@AIPlayer@@MAE_NXZ" )
	BFME_TABLE_SLOT( playerControllerSlot23, PlayerController, "?selectTeamToReinforce@AIPlayer@@MAE_NH@Z" )
	BFME_TABLE_SLOT( playerControllerSlot24, PlayerController, "?startTraining@AIPlayer@@MAE_NPAVWorkOrder@@_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( playerControllerSlot25, PlayerController, "?isAGoodIdeaToBuildTeam@AIPlayer@@MAE_NPAVTeamPrototype@@@Z" )
	BFME_TABLE_SLOT( playerControllerSlot26, PlayerController, "?bfmeGoDTK@BfmeThingDTK@@QAEXXZ" )
};

// ?removeAll_TeamBuildQueue@AIPlayer@@QAEXP6AXPAVTeamInQueue@@@Z@Z
void AIPlayer::removeAll_TeamBuildQueue( RemoveAllProc removeCallback )
{
	while( m_buildQueueHead )
	{
		TeamInQueue *tmp = m_buildQueueHead;

		tmp->dlink_removeFrom_TeamBuildQueue( &m_buildQueueHead );

		if( removeCallback )
			(*removeCallback)( tmp );
	}
}

// ?removeAll_TeamReadyQueue@AIPlayer@@QAEXP6AXPAVTeamInQueue@@@Z@Z
void AIPlayer::removeAll_TeamReadyQueue( RemoveAllProc removeCallback )
{
	while( m_readyQueueHead )
	{
		TeamInQueue *tmp = m_readyQueueHead;

		tmp->dlink_removeFrom_TeamReadyQueue_LocalView( &m_readyQueueHead );

		if( removeCallback )
			(*removeCallback)( tmp );
	}
}

// ?clearTeamsInQueue@AIPlayer@@IAEXXZ
void AIPlayer::clearTeamsInQueue()
{
	removeAll_TeamBuildQueue(deleteQueue);
	removeAll_TeamReadyQueue(deleteQueue);
}

// ??1AIPlayer@@UAE@XZ
AIPlayer::~AIPlayer()
{
	removeAll_TeamBuildQueue(deleteQueue);
	removeAll_TeamReadyQueue(deleteQueue);
}
