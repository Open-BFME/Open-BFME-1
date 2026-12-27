// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Real C++ reconstruction of GameState::loadGame at retail RVA 0x001107B0.
//
// The 1064-byte body runs from 0x001107B0 through the ret at 0x00110BD5 and
// holds both catch (...) continuations.  The sibling bodies saveGame
// (GameStateSaveGame.cpp), xferSaveData and gameStatePostProcessLoad fix the
// class, record and helper names; Zero Hour GameState::loadGame supplies the
// load, latch and error-message order.

#include "ascii_string.h"
#include "../../../../Include/Common/ScalarTypes.h"

// class-gate: allow UnicodeString retail calls the StringBase bodies directly; the shared header keeps them out of line
class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() {}
	UnicodeString(const UnicodeString &other)
		: StringBase<unsigned short>(other) {}
	~UnicodeString() {}

	void translate(const AsciiString &value);
	void format(UnicodeString format, ...);

	const unsigned short *str() const
	{
		return StringBase<unsigned short>::str();
	}
};

enum SaveFileType
{
	SAVE_FILE_TYPE_NORMAL,
	SAVE_FILE_TYPE_MISSION
};

enum SnapshotType
{
	SNAPSHOT_SAVELOAD,
	SNAPSHOT_DEEPCRC_LOGICONLY,
	SNAPSHOT_DEEPCRC,
	SNAPSHOT_MAX
};

enum SaveCode
{
	SC_OK = 0,
	SC_FILE_NOT_FOUND = 2,
	SC_INVALID_DATA = 3,
	SC_UNABLE_TO_OPEN_FILE = 4
};

struct SaveGameInfo
{
	AsciiString saveGameMapName;
	AsciiString pristineMapName;
	AsciiString mapLabel;
	unsigned char date[0x10];
	AsciiString campaignSide;
	int missionNumber;
	UnicodeString description;
	SaveFileType saveFileType;
	AsciiString missionMapName;
};

struct AvailableGameInfo
{
	~AvailableGameInfo();

	AsciiString filename;
	SaveGameInfo saveGameInfo;
	AvailableGameInfo *next;
	AvailableGameInfo *prev;
};

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual void reset() = 0;
	virtual void update() = 0;

private:
	void *name;
};

class Xfer;

class Snapshot
{
public:
	Snapshot() {}
	virtual ~Snapshot() {}
	virtual void crc(Xfer *xfer) = 0;
	virtual void xfer(Xfer *xfer) = 0;
	virtual void loadPostProcess() = 0;
};

class File
{
public:
	virtual ~File();
	virtual Bool open(const char *path, int mode);
	virtual void close();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual File *getStream();
};

class FileSystem
{
public:
	File *openFile(const char *path, int mode);
};

class Watchdog
{
public:
	void suppressTimeouts();
	void resumeTimeouts();
};

class GameTextInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual UnicodeString fetch(const char *label, Bool *exists = 0);
};

extern void setFPMode();
extern void InitRandom(unsigned int seed);

class GameLogic
{
public:
	// const keeps the pinned ?clearGameData@GameLogic@@QAEX_N_N@Z spelling.
	void clearGameData(const Bool showScoreScreen, Bool second);

	__forceinline void enterFPScope()
	{
		if (m_fpScopeDepth == 0)
			setFPMode();
		m_fpScopeDepth++;
	}
	__forceinline void leaveFPScope() { m_fpScopeDepth--; }

	unsigned char m_pad000[0x11d];
	Bool m_loadedMissionSave;
	unsigned char m_pad11E[0x1a0 - 0x11e];
	int m_fpScopeDepth;
};

class GameStateMap
{
public:
	void clearScratchPadMaps();
};

class GameEngine
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void reset();
};

class GhostObjectManager
{
public:
	unsigned char m_pad00[9];
	Bool m_saveLockGhostObjects;
};

class PartitionManager
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
};

class Pathfinder
{
public:
	void bfmeRefreshCellMap();
};

class AI
{
public:
	unsigned char m_pad00[0x0c];
	Pathfinder *m_pathfinder;
};

class BfmeDisplay
{
public:
	unsigned char m_pad000[0x110];
	Bool m_flag110;
};

class VideoPlayerInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
};

class AudioManager
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12(int which, int affect, int flag);
};

// The load-side block reader: constructor 0x009D8CA0, reset 0x009D8D00.
class Gen009D8CA0
{
public:
	Gen009D8CA0(int first, int second, int third);
	~Gen009D8CA0();
	Bool readAt009D89E0(File *file, void *output);

private:
	unsigned char body[0x20];
};

class Rva009D8AA0
{
public:
	void apply();
};

template <typename T> class LatchRestore
{
protected:
	T valueToRestore;
	T &whereToRestore;

public:
	LatchRestore(T &dest, const T &src) : whereToRestore(dest)
	{
		valueToRestore = dest;
		dest = src;
	}

	virtual ~LatchRestore() { whereToRestore = valueToRestore; }
};

class GameWindow;
GameWindow *MessageBoxOk(UnicodeString title, UnicodeString body,
	void (*callback)(void));

class GameState;
class Rva0010F100Receiver;
void __cdecl rva00110790Forward(Snapshot *snapshot, GameState *state,
	unsigned int sequence);
void __cdecl rva0010f100Forward(void *first, Rva0010F100Receiver *receiver,
	void *third);

extern FileSystem *TheFileSystem;
extern GameLogic *TheGameLogic;
extern GameStateMap *TheGameStateMap;
extern GameEngine *TheGameEngine;
extern GhostObjectManager *TheGhostObjectManager;
extern "C" PartitionManager *__identifier("?TheShroudManager@@3PAVShroudManager@@A");
#define TheShroudManager __identifier("?TheShroudManager@@3PAVShroudManager@@A")
extern AI *TheAI;
extern "C" BfmeDisplay *__identifier("?TheDisplay@@3PAVDisplay@@A");
#define TheDisplay __identifier("?TheDisplay@@3PAVDisplay@@A")
extern VideoPlayerInterface *TheVideoPlayer;
extern AudioManager *TheAudio;
extern Watchdog *Watchdog0040F780;
extern GameTextInterface *TheGameText;
#define TheWatchdog Watchdog0040F780

class GameState : public SubsystemInterface, public Snapshot
{
	void xferSaveData(Xfer *xfer, SnapshotType which);
	void gameStatePostProcessLoad();

public:
	bool doesSaveGameExist(AsciiString filename);
	AsciiString getFilePathInSaveDirectory(const AsciiString &filename) const;
	SaveCode loadGame(AvailableGameInfo gameInfo);

private:
	unsigned char snapshotBlocks[0x0c];
	SaveGameInfo m_gameInfo;
	unsigned char m_pad48[0x0c];
	Bool m_isInLoadGame;
};

// ?loadGame@GameState@@QAE?AW4SaveCode@@UAvailableGameInfo@@@Z
SaveCode GameState::loadGame(AvailableGameInfo gameInfo)
{
	TheGameLogic->enterFPScope();

	if (!doesSaveGameExist(gameInfo.filename))
	{
		TheGameLogic->leaveFPScope();
		return SC_FILE_NOT_FOUND;
	}

	if (TheWatchdog != 0)
		TheWatchdog->suppressTimeouts();
	if (gameInfo.saveGameInfo.saveFileType == SAVE_FILE_TYPE_MISSION)
		TheGameLogic->clearGameData(false, false);
	TheGameStateMap->clearScratchPadMaps();

	AsciiString filepath = getFilePathInSaveDirectory(gameInfo.filename);
	File *file = TheFileSystem->openFile(filepath.str(), 0x41);
	Bool error;
	File *stream;
	if (file == 0)
		goto failed;

	error = false;
	stream = file->getStream();
	{
		Gen009D8CA0 xferLoad(reinterpret_cast<int>(rva00110790Forward),
			reinterpret_cast<int>(this),
			reinterpret_cast<int>(rva0010f100Forward));
		unsigned int version;
		if (!xferLoad.readAt009D89E0(stream, &version))
		{
			stream->close();
			return SC_UNABLE_TO_OPEN_FILE;
		}
		if (version > 1)
		{
			stream->close();
			return SC_UNABLE_TO_OPEN_FILE;
		}

		TheGameEngine->reset();
		TheGhostObjectManager->m_saveLockGhostObjects = true;
		LatchRestore<Bool> inLoadGame(m_isInLoadGame, true);
		try
		{
			xferSaveData(reinterpret_cast<Xfer *>(&xferLoad),
				SNAPSHOT_SAVELOAD);
		}
		catch (...)
		{
			error = true;
		}

		reinterpret_cast<Rva009D8AA0 *>(&xferLoad)->apply();
		stream->close();
		TheGhostObjectManager->m_saveLockGhostObjects = false;
		try
		{
			gameStatePostProcessLoad();
		}
		catch (...)
		{
			error = true;
		}
		TheShroudManager->slot05();
		TheAI->m_pathfinder->bfmeRefreshCellMap();
	}

	if (error == true)
	{
failed:
		TheDisplay->m_flag110 = true;
		TheVideoPlayer->slot23();
		TheGameLogic->clearGameData(false, true);
		TheDisplay->m_flag110 = true;
		TheVideoPlayer->slot23();
		TheGameEngine->reset();

		UnicodeString ufilepath;
		ufilepath.translate(filepath);
		UnicodeString msg;
		msg.format(TheGameText->fetch("GUI:ErrorLoadingGame"),
			ufilepath.str());
		MessageBoxOk(TheGameText->fetch("GUI:Error"), msg, 0);
		TheGameLogic->leaveFPScope();
		if (TheWatchdog != 0)
			TheWatchdog->resumeTimeouts();
		return SC_INVALID_DATA;
	}

	if (m_gameInfo.saveFileType == SAVE_FILE_TYPE_MISSION)
	{
		InitRandom(0);
		m_gameInfo.saveFileType = SAVE_FILE_TYPE_NORMAL;
		m_gameInfo.missionMapName.clear();
		TheGameLogic->m_loadedMissionSave = true;
	}

	TheGameLogic->leaveFPScope();
	TheAudio->slot12(0x3f, 7, 0);
	if (TheWatchdog != 0)
		TheWatchdog->resumeTimeouts();
	return SC_OK;
}
