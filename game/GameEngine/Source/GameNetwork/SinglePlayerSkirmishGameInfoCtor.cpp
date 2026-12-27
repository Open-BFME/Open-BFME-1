// cl: /DNDEBUG /MD /EHsc
// SinglePlayerSkirmishGameInfo's constructor, retail 0x00619720 (134 bytes).
// It installs the Snapshot table 0x011171C8, whose slot-2 literal getter
// 0x00619820 returns "SinglePlayerSkirmishGameInfo", and its object is stored
// to 0x012F7090 by the caller at 0x0061B58B. The byte twin at 0x00075C10 is
// SkirmishGameInfo's (SkirmishGameInfoCtor.cpp). Evidence:
// targets/game/reverse/identity_evidence/0061fda0-singleplayerskirmishgameinfo-xfer.md.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
	GameSlot();
	~GameSlot();
private:
	unsigned char m_storage[0x44];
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
	void setSlotPointer(int index, GameSlot *slot);
private:
	unsigned char m_storage[0x54];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot();
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

class SinglePlayerSkirmishGameInfo : public GameInfo, public Snapshot
{
public:
	SinglePlayerSkirmishGameInfo();
	virtual ~SinglePlayerSkirmishGameInfo();
	virtual bool isSkirmish();
	virtual bool isMultiPlayer();
	virtual bool isSandbox();
	virtual bool isSinglePlayerSkirmish();
protected:
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);

private:
	GameSlot m_skirmishSlot[8];	// twin layout of SkirmishGameInfo; member name unproven
};

// ??0SinglePlayerSkirmishGameInfo@@QAE@XZ
SinglePlayerSkirmishGameInfo::SinglePlayerSkirmishGameInfo()
{
	for (int i = 0; i < 8; ++i)
		setSlotPointer(i, &m_skirmishSlot[i]);
}

bool SinglePlayerSkirmishGameInfo::isSkirmish()
{
	return false;
}

bool SinglePlayerSkirmishGameInfo::isMultiPlayer()
{
	return false;
}

bool SinglePlayerSkirmishGameInfo::isSandbox()
{
	return false;
}

bool SinglePlayerSkirmishGameInfo::isSinglePlayerSkirmish()
{
	return true;
}

void SinglePlayerSkirmishGameInfo::LoadPostProcess()
{
}

const char *SinglePlayerSkirmishGameInfo::GetSnapshotName()
{
	return "SinglePlayerSkirmishGameInfo";
}
