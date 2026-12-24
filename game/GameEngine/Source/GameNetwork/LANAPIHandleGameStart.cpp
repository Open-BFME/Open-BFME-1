// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// LANAPI::handleGameStart, retail 0x0068BFA0, 285 bytes.
//
// Inside a game that has not started, a start message from the host hands the
// packed game options to onSerializedGameInfo. If that accepts them the game
// starts; otherwise the player leaves, the game is removed and the lobby is
// back. LANAPI::update reaches it through ILT 0x0001529E. The ILT order confirms
// the IPAddr spelling of the sender, as for handleRequestGameLeave.
//
// Two source details set the stack slots: the options string is a temporary
// bound to a const reference, and the accepting branch returns.

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef unsigned char UnsignedByte;
typedef bool Bool;

#include "StringInline.h"

extern AsciiString GenerateGameOptionsString(void);

struct IPAddr
{
	UnsignedInt m_ip;
	UnsignedShort m_port;
};

struct LANMessage
{
	UnsignedByte m_bfmeHead[0x22];
	UnsignedByte m_serializedGameInfo[0x196];
};

class LANGameInfo
{
public:
	~LANGameInfo(void);

	UnsignedByte m_bfmeHead[0x0d];
	Bool m_inProgress;
	UnsignedByte m_bfmeBeforeHost[0x88 - 0x0e];
	IPAddr m_hostAddress;
};

class LANAPI
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot09(void) = 0;
	virtual void slot10(void) = 0;
	virtual void slot11(void) = 0;
	virtual void slot12(void) = 0;
	virtual void slot13(void) = 0;
	virtual void slot14(void) = 0;
	virtual void slot15(void) = 0;
	virtual void slot16(void) = 0;
	virtual void slot17(void) = 0;
	virtual void slot18(void) = 0;
	virtual void slot19(void) = 0;
	virtual void slot20(void) = 0;
	virtual void slot21(void) = 0;
	virtual void slot22(void) = 0;
	virtual void slot23(void) = 0;
	virtual void slot24(void) = 0;
	virtual void slot25(void) = 0;
	virtual void slot26(void) = 0;
	virtual void slot27(void) = 0;
	virtual void slot28(void) = 0;
	virtual void slot29(void) = 0;
	virtual void slot30(void) = 0;
	virtual void slot31(void) = 0;
	virtual void OnPlayerLeave(UnicodeString name) = 0;
	virtual void slot33(void) = 0;
	virtual void slot34(void) = 0;
	virtual void slot35(void) = 0;
	virtual void OnGameStart(void) = 0;
	virtual void slot37(void) = 0;
	virtual void slot38(void) = 0;
	virtual Bool onSerializedGameInfo(const IPAddr &sender, Int playerSlot,
		char *buffer, UnsignedInt size) = 0;

protected:
	void handleGameStart(LANMessage *msg, const IPAddr &sender);
	void removeGame(LANGameInfo *game);

	UnsignedByte m_bfmeHead[0x10 - 4];
	UnicodeString m_name;
	UnsignedByte m_bfmeBeforeLobby[0x24 - 0x14];
	Int m_pendingAction;
	UnsignedInt m_expiration;
	UnsignedInt m_actionTimeout;
	UnsignedByte m_bfmeBeforeLobbyFlag[0x3d - 0x30];
	Bool m_inLobby;
	UnsignedByte m_bfmeBeforeCurrentGame[0x40 - 0x3e];
	LANGameInfo *m_currentGame;
};

void LANAPI::handleGameStart(LANMessage *msg, const IPAddr &sender)
{
	if (m_inLobby || !m_currentGame)
		return;
	if (m_currentGame->m_hostAddress.m_ip != sender.m_ip
		|| m_currentGame->m_hostAddress.m_port != sender.m_port
		|| m_currentGame->m_inProgress)
		return;

	const AsciiString &options = GenerateGameOptionsString();
	if (onSerializedGameInfo(sender, 0, (char *)msg->m_serializedGameInfo,
		sizeof(msg->m_serializedGameInfo)))
	{
		GenerateGameOptionsString();
		OnGameStart();
		return;
	}

	OnPlayerLeave(m_name);
	removeGame(m_currentGame);
	LANGameInfo *gameToDelete = m_currentGame;
	delete gameToDelete;
	m_currentGame = 0;
	m_inLobby = true;
}
