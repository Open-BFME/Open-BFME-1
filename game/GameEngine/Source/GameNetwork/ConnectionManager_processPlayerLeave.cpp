// cl: /DNDEBUG /MD /GX
//
// ConnectionManager::processPlayerLeave, retail 0x00667320, 526 bytes.
//
// Acts on a player leaving. When it is the local player every connection is
// drained and told to quit; otherwise only the leaver's connection quits and its
// frame data stops a run-ahead later. The leaver is then disconnected, and when
// it was the packet router every other connected player is told, with a
// leave-frame command, the frame on which it left.
//
// Reference: Zero Hour GameNetwork/ConnectionManager.cpp processPlayerLeave, and
// the BFME 2 body in Open-BFME-2 ConnectionManager_processPlayerLeave.cpp, which
// has the same byte argument and the same leave-frame broadcast.

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef unsigned char UnsignedByte;

enum { MAX_SLOTS = 8 };

enum PlayerLeaveCode
{
	PLAYERLEAVECODE_CLIENT = 0,
	PLAYERLEAVECODE_LOCAL,
	PLAYERLEAVECODE_PACKETROUTER,
	PLAYERLEAVECODE_UNKNOWN
};

enum NetCommandType
{
	NETCOMMANDTYPE_INFORMPLAYERLEAVEFRAME = 8
};

class NetCommandMsg
{
public:
	void detach();
	NetCommandType getNetCommandType() { return m_commandType; }
	void setExecutionFrame(UnsignedInt frame) { m_executionFrame = frame; }
	void setPlayerID(UnsignedInt playerID) { m_playerID = playerID; }
	void setID(UnsignedShort id) { m_id = id; }

private:
	void *m_vtable;
	UnsignedInt m_timestamp;
	UnsignedInt m_executionFrame;
	UnsignedInt m_playerID;
	UnsignedShort m_id;
	NetCommandType m_commandType;
	Int m_referenceCount;
};

class BFMENetInformPlayerLeaveFrameCommandMsg : public NetCommandMsg
{
public:
	BFMENetInformPlayerLeaveFrameCommandMsg();
	void setLeaveFrame(UnsignedInt frame);
	void setLeavingPlayerID(Int playerID);

private:
	UnsignedInt m_leaveFrame;
	Int m_leavingPlayerID;
};

class Connection
{
public:
	void clearCommandsExceptFrom(Int playerID);
	void setQuitting(UnsignedInt quitFrame);
	Bool isQuitting() const { return m_quitFrame != -1; }

private:
	Int getQuitFrame() const { return m_quitFrame; }
public:
	Int m_quitFrame;
};

class FrameDataManager
{
public:
	Bool getIsQuitting();
	void setQuitFrame(UnsignedInt frame);
};

class GlobalData
{
public:
	char pad[0xCB4];
	UnsignedInt m_networkRunAheadSlack;
};

class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }

private:
	char pad[0x3C];
	UnsignedInt m_frame;
};

extern GameLogic *TheGameLogic;
extern GlobalData *TheWritableGlobalData;

Bool DoesCommandRequireACommandID(NetCommandType type);
// The call target is ILT 0x00015B72 (body 0x00682D20, NetworkUtil.cpp).
#pragma comment(linker, "/alternatename:?DoesCommandRequireACommandID@@YA_NW4NetCommandType@@@Z=?DoesCommandRequireACommandID@@YAHW4NetCommandType@@@Z")
UnsignedShort GenerateNextCommandID();
void PopulateInGameDiplomacyPopup();

class ConnectionManager
{
public:
	PlayerLeaveCode processPlayerLeave(UnsignedByte playerID);
	PlayerLeaveCode disconnectPlayer(Int playerID);
	// ?isConnectedPlayer@ConnectionManager@@QAE_NH@Z absent-from-retail
	Bool isConnectedPlayer(Int playerID);
	void sendLocalCommandDirect(NetCommandMsg *msg, UnsignedByte relay);

private:
	Connection *getConnection(Int playerID) const { return m_connections[playerID]; }
	UnsignedInt getLocalSlot() const { return m_localSlot; }

	void *m_vtable;
	Connection *m_connections[MAX_SLOTS];
	char m_unknown00024[0x12028 - 0x24];
	Int m_localSlot;
	char m_unknown1202C[0x120E4 - 0x1202C];
	FrameDataManager *m_frameData[MAX_SLOTS];
};

// Zero Hour's test for a live connection; the standalone copy at 0x00662BB0 is in
// ConnectionManager.cpp, so this inlined test has its own name.
inline Bool ConnectionManager::isConnectedPlayer(Int playerID)
{
	return playerID == getLocalSlot() ||
		(m_connections[playerID] != 0 && !m_connections[playerID]->isQuitting());
}

PlayerLeaveCode ConnectionManager::processPlayerLeave(UnsignedByte playerID)
{
	if (playerID == m_localSlot)
	{
		// We are leaving, so every connection goes away.
		for (Int i = 0; i < MAX_SLOTS; ++i)
		{
			if (m_connections[i])
			{
				m_connections[i]->clearCommandsExceptFrom(m_localSlot);
				m_connections[i]->setQuitting(TheGameLogic->getFrame() + 1);
			}
		}
	}
	else
	{
		UnsignedInt quitFrame = TheGameLogic->getFrame() + 1;
		if (m_connections[playerID])
			m_connections[playerID]->setQuitting(quitFrame);
		if (m_frameData[playerID] && !m_frameData[playerID]->getIsQuitting())
			m_frameData[playerID]->setQuitFrame(TheWritableGlobalData->m_networkRunAheadSlack + quitFrame);
	}

	PlayerLeaveCode code = disconnectPlayer(playerID);
	if (code == PLAYERLEAVECODE_PACKETROUTER)
	{
		UnsignedByte mask = 0;
		for (Int i = 0; i < MAX_SLOTS; ++i)
		{
			// The repeated null test and the local-slot getter reproduce retail's checks.
			if ((UnsignedInt)i != getLocalSlot() && getConnection(i) && m_connections[i] != 0 && isConnectedPlayer(i))
				mask |= 1 << i;
		}

		if (mask != 0)
		{
			BFMENetInformPlayerLeaveFrameCommandMsg *msg = new BFMENetInformPlayerLeaveFrameCommandMsg;
			msg->setPlayerID(m_localSlot);
			msg->setExecutionFrame(-1);
			if (DoesCommandRequireACommandID(msg->getNetCommandType()))
				msg->setID(GenerateNextCommandID());
			msg->setLeaveFrame(TheGameLogic->getFrame());
			msg->setLeavingPlayerID(playerID);
			sendLocalCommandDirect(msg, mask);
			msg->detach();
		}
	}

	PopulateInGameDiplomacyPopup();
	return code;
}
