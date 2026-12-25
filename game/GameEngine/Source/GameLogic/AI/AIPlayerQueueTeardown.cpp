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

class PlayerController
{
protected:
	virtual ~PlayerController() {}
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
