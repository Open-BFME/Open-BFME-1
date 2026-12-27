// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// BFME's GameInfo base is 0x58 bytes and its ReplayGameInfo slots are
// 0x44-byte objects beginning at +0x58.  The shared ZH headers describe a
// 0x60/+0x40 layout, so this constructor keeps the retail layout local.

#include "../../../../../Include/Common/ScalarTypes.h"





// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
	GameSlot();
	~GameSlot();
	virtual void reset();

	char m_bfmeFields[0x40];
};

class LANGameInfo;
class GameSpyStagingRoom;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameInfo
{
public:
	GameInfo();
	~GameInfo();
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
	void setSlotPointer(Int index, GameSlot *slot);

	char m_bfmeFields[0x54];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Recorder.h
class ReplayGameInfo : public GameInfo
{
private:
	GameSlot m_ReplaySlot[8];

public:
	ReplayGameInfo();
};

ReplayGameInfo::ReplayGameInfo()
{
	for (Int i = 0; i < 8; ++i) {
		setSlotPointer(i, &m_ReplaySlot[i]);
	}
}
