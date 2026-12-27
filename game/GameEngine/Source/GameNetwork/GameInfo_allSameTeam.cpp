// GameInfo::isSandbox at 0x0061EB40, and the small GameInfo virtuals whose
// bodies need BFME's own layout: the local address at +0x34 carries a port.
// The body calls the BFME getLocalSlotNum virtual at vtable +0x14 and walks the
// eight slot pointers directly.

#include "../../Include/Common/ScalarTypes.h"

#include "../../Include/Common/Enums/SlotState.h"









class GameSlot
{
public:
	__forceinline bool isOccupiedForSameTeamCheck() const
	{
		return m_state == SLOT_PLAYER || m_state == SLOT_EASY_AI ||
			m_state == SLOT_MED_AI || m_state == SLOT_BRUTAL_AI;
	}

	int getTeamNumber() const { return m_teamNumber; }

private:
	void *_vtable;
	int m_state;
	bool m_isAccepted;
	bool m_hasMap;
	bool m_isMuted;
	char m_pad0b;
	int m_color;
	int m_startPos;
	int m_playerTemplate;
	int m_teamNumber;
	char m_pad1c[0x14];

public:
	bool isPlayerAt(int ip, unsigned short port) const
	{
		return m_state == SLOT_PLAYER && m_ip == ip && m_port == port;
	}

private:
	int m_ip;
	unsigned short m_port;
};

class LANGameInfo;
class GameSpyStagingRoom;

class GameInfo
{
public:
	virtual LANGameInfo *asLANGameInfo();
	virtual GameSpyStagingRoom *asGameSpyStagingRoom();
	virtual void reset();
	virtual void startGame(int gameID);
	virtual bool amIHost() const;
	virtual int getLocalSlotNum() const;
	virtual void resetAccepted();
	virtual void resetStartSpots();
	virtual void adjustSlotsForMap();
	virtual void closeOpenSlots();
	virtual bool isSkirmish();
	virtual bool isMultiPlayer();
	virtual bool isSandbox();
	virtual bool isSinglePlayerSkirmish();

	GameSlot *getSlot(int index) const
	{
		if (index >= 0 && index < 8)
			return m_slots[index];
		return 0;
	}

private:
	int m_preorderMask;
	int m_crcInterval;
	bool m_inGame;
	bool m_inProgress;
	bool m_surrendered;
	char m_pad0f;
	int m_gameID;
	GameSlot *m_slots[8];
	int m_localIP;
	unsigned short m_localPort;
};

LANGameInfo *GameInfo::asLANGameInfo()
{
	return 0;
}

GameSpyStagingRoom *GameInfo::asGameSpyStagingRoom()
{
	return 0;
}

bool GameInfo::isSinglePlayerSkirmish()
{
	return false;
}

bool GameInfo::amIHost() const
{
	if (!m_inGame)
		return false;
	return m_slots[0]->isPlayerAt(m_localIP, m_localPort);
}

int GameInfo::getLocalSlotNum() const
{
	if (!m_inGame)
		return -1;

	for (int index = 0; index < 8; ++index)
	{
		GameSlot *slot = getSlot(index);
		if (slot != 0 && slot->isPlayerAt(m_localIP, m_localPort))
			return index;
	}
	return -1;
}

bool GameInfo::isSandbox()
{
	int localSlotNum = getLocalSlotNum();
	int localTeam = -1;

	if (localSlotNum < 0)
	{
		for (int i = 0; i < 8; ++i)
		{
			GameSlot *slot = getSlot(i);
			if (slot->isOccupiedForSameTeamCheck())
			{
				localTeam = slot->getTeamNumber();
				break;
			}
		}
	}
	else
	{
		GameSlot *slot = getSlot(localSlotNum);
		localTeam = slot->getTeamNumber();
	}

	for (int i = 0; i < 8; ++i)
	{
		if (i == localSlotNum)
			continue;

		GameSlot *slot = getSlot(i);
		if (slot->isOccupiedForSameTeamCheck())
		{
			int team = slot->getTeamNumber();
			if (team < 0 || team != localTeam)
				return false;
		}
	}

	return true;
}
