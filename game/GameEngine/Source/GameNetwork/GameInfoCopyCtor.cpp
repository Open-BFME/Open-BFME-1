// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: GameInfo copy constructor, retail 0x004F9A70, 134 bytes.
// Compiler-generated copy of the BFME GameInfo object. It stores the same
// vtable the default ctor at 0x00620310 installs (0x01102F7C), copies the
// three bools as bytes, block-copies the eight slot pointers, and calls
// AsciiString's copy ctor for the map name at +0x3C.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

class GameSlot;
class LANGameInfo;
class GameSpyStagingRoom;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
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

private:
	int m_preorderMask;
	int m_crcInterval;
	unsigned char m_inGame;
	unsigned char m_inProgress;
	unsigned char m_surrendered;
	int m_gameID;
	GameSlot *m_slots[8];
	int m_localIP;
	int m_extra38;
	AsciiString m_mapName;
	int m_mapCRC;
	int m_mapSize;
	int m_mapMask;
	int m_seed;
	int m_useStats;
	int m_tail;
};

inline void *operator new(unsigned int, void *place) { return place; }

void BfmeGameInfoCopyAnchor(void *storage, const GameInfo &other)
{
	new (storage) GameInfo(other);
}
