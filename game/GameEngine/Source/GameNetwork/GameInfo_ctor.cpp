// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??0GameInfo@@QAE@XZ: game/GameEngine/Source/GameNetwork/GameInfo.cpp

#include "ascii_string.h"

class GameSlot;
class LANGameInfo;
class GameSpyStagingRoom;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Money.h
class Money
{
public:
	__forceinline Money() : m_value(0) {}

private:
	int m_value;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameInfo
{
public:
	GameInfo();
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

private:
	int m_preorderMask;
	int m_crcInterval;
	unsigned char m_inGame;
	unsigned char m_inProgress;
	unsigned char m_oldFactionsOnly;
	unsigned char m_padding0f;
	int m_gameID;
	GameSlot *m_slots[8];
	Money m_startingCash;
	unsigned short m_superweaponRestriction;
	unsigned char m_padding3a[2];
	AsciiString m_mapName;
};

GameInfo::GameInfo()
	: m_superweaponRestriction(0)
{
	for (int i = 0; i < 8; ++i)
		m_slots[i] = 0;
	reset();
}
