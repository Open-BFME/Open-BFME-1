// cl: /DNDEBUG /MD /EHsc
// Real-C++ reconstruction of GameState::saveGame at retail RVA 0x00110170.
//
// The named GameState::missionSave caller supplies a fifth stack byte to this
// body.  The ledger and object symbol use the proven five-argument ABI,
// replacing the old four-argument spelling attached to the naked dump.
// The save path also brackets xferSaveData with the retail Watchdog calls;
// those direct global loads and the neighboring xferSaveData body establish
// the GameState/XferFile identity without introducing a wrapper body.

typedef unsigned short UnsignedShort;
typedef bool Bool;

extern "C" const char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define Rva006A16B0Empty __identifier("?g_bfmeEmptyAscii@@3QBDB")
extern const unsigned short BFMEEmptyUnicodeString;

template <typename T> struct BfmeStringData
{
	int refs;
	UnsignedShort length;
	UnsignedShort capacity;
	T text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

protected:
	StringBase() : m_data(0) {}
private:
	StringBase(const StringBase<T> &other);
protected:
	~StringBase() { releaseBuffer(); }
	BfmeStringData<T> *m_data;

private:
	StringBase(const T *text);
public:
	void set(const StringBase<T> &other);
private:
	void releaseBuffer();
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}

	void set(const AsciiString &other)
	{
		StringBase<char>::set(other);
	}

	AsciiString &operator=(const AsciiString &other)
	{
		set(other);
		return *this;
	}

	void clear()
	{
		StringBase<char>::releaseBuffer();
	}

	int isEmpty() const
	{
		return m_data == 0 || m_data->length == 0;
	}

	const char *str() const
	{
		return m_data ? m_data->text : Rva006A16B0Empty;
	}
};

class UnicodeString : private StringBase<UnsignedShort>
{
public:
	UnicodeString() : StringBase<UnsignedShort>() {}
	UnicodeString(const UnicodeString &other)
		: StringBase<UnsignedShort>(other) {}
	~UnicodeString() {}

	void set(const UnicodeString &other)
	{
		StringBase<UnsignedShort>::set(other);
	}

	UnicodeString &operator=(const UnicodeString &other)
	{
		set(other);
		return *this;
	}

	void translate(const AsciiString &value);
	void format(UnicodeString format, ...);

	const UnsignedShort *str() const
	{
		return m_data ? m_data->text : &BFMEEmptyUnicodeString;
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

// Retail returns 1 for the no-file path and 3 for an exception/open error.
enum SaveCode
{
	SC_OK = 0,
	SC_NO_FILE_AVAILABLE = 1,
	SC_ERROR = 3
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
};

class FileSystem
{
public:
	File *openFile(const char *path, int mode);
};

class CampaignManager
{
public:
	AsciiString getCurrentMap();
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

class InGameUI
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
	virtual void message(UnicodeString message, ...);
};

// The BFME vtable puts the string-manager-label overload at slot 12 and the
// Unicode overload at slot 13.  Keeping separate views prevents the compiler
// from reordering the two overloaded declarations in this TU.
class InGameUIAscii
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
	virtual void message(AsciiString label, ...);
};

class BfmeActivationStream {};

class Gen009D6300
{
public:
	Bool bfmeTryActivate(BfmeActivationStream *stream, int enabled,
		Bool flags);
};

class Gen009D6DD0
{
public:
	void bfmeClose();
};

// The save-side block writer's base constructor and virtual destructor are
// matched under Gen_009D83D0 (0x009D8630 / 0x009D83D0), so the local view of
// the 0x40-byte base spells the class that way.
class Gen_009D83D0
{
public:
	Gen_009D83D0();
	virtual ~Gen_009D83D0();

private:
	unsigned char body[0x3c];
};

extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(
	const char *path, void *security);

class GameWindow;
GameWindow *MessageBoxOk(UnicodeString title, UnicodeString body,
	void (*callback)(void));

extern FileSystem *TheFileSystem;
// Retail 0x012F1028 is EA's LivingWorldLogic *TheLivingWorldLogic (defined in
// GameLogic/LivingWorld/LivingWorldLogic.cpp); CurrentMapCallTarget is this
// TU's view of it.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
extern Watchdog *Watchdog0040F780;
extern GameTextInterface *TheGameText;
extern InGameUI *TheInGameUI;
extern char g_rva00061150;
#define TheWatchdog Watchdog0040F780
#define TheInGameUIAscii (reinterpret_cast<InGameUIAscii *>(TheInGameUI))
#define TheWriterFlag (*reinterpret_cast<Bool *>(&g_rva00061150))

class GameState : public SubsystemInterface, public Snapshot
{
	AsciiString findNextSaveFilename(UnicodeString description);
	void xferSaveData(Xfer *xfer, SnapshotType which);

	public:
	AsciiString getSaveDirectory() const;
	AsciiString getFilePathInSaveDirectory(const AsciiString &filename) const;
	SaveCode saveGame(AsciiString filename, UnicodeString desc,
		SaveFileType saveType, SnapshotType which, Bool showMessage);

private:
	unsigned char snapshotBlocks[0x0c];
	SaveGameInfo gameInfo;
};

// CampaignManager::getCurrentMap is an incremental-link thunk whose hidden
// return buffer is visibly the GameState pristineMapName field in retail.
// This call view keeps that proven thunk and its direct destination.
extern "C" void __identifier("?Rva003BDB40@@YGXPAV?$StringBase@D@@@Z")();
struct CurrentMapCallTarget
{
	void getCurrentMap(AsciiString *result);
};
typedef void (CurrentMapCallTarget::*CurrentMapCall)(AsciiString *result);

// ?saveGame@GameState@@QAE?AW4SaveCode@@VAsciiString@@VUnicodeString@@W4SaveFileType@@W4SnapshotType@@_N@Z
SaveCode GameState::saveGame(AsciiString filename, UnicodeString desc,
	SaveFileType saveType, SnapshotType which, Bool showMessage)
{
	if (filename.isEmpty())
		filename = findNextSaveFilename(desc);
	if (filename.isEmpty())
		return SC_NO_FILE_AVAILABLE;

	CreateDirectoryA(getSaveDirectory().str(), 0);
	AsciiString filepath = getFilePathInSaveDirectory(filename);
	gameInfo.description = desc;

	File *file = TheFileSystem->openFile(filepath.str(), 0x4a);
	if (file == 0)
	{
		TheInGameUIAscii->message(AsciiString("GUI:Error"));
		return SC_ERROR;
	}

	Gen_009D83D0 xferSave;
	try
	{
		reinterpret_cast<Gen009D6300 *>(&xferSave)->bfmeTryActivate(
			reinterpret_cast<BfmeActivationStream *>(file), 1, TheWriterFlag);
	}
	catch (...)
	{
		file->close();
		TheInGameUIAscii->message(AsciiString("GUI:Error"));
		return SC_ERROR;
	}

	gameInfo.saveFileType = saveType;
	if (saveType == SAVE_FILE_TYPE_MISSION)
	{
		union
		{
			void (*asFunction)();
			CurrentMapCall asMember;
		} currentMapCast;
		currentMapCast.asFunction = __identifier("?Rva003BDB40@@YGXPAV?$StringBase@D@@@Z");
		(reinterpret_cast<CurrentMapCallTarget *>(TheLivingWorldLogic)->*
			currentMapCast.asMember)(&gameInfo.pristineMapName);
	}
	else
		gameInfo.missionMapName.clear();

	if (TheWatchdog != 0)
		TheWatchdog->suppressTimeouts();
	try
	{
		xferSaveData(reinterpret_cast<Xfer *>(&xferSave), which);
	}
	catch (...)
	{
		UnicodeString ufilepath;
		ufilepath.translate(filepath);
		UnicodeString message;
		message.format(TheGameText->fetch("GUI:ErrorSavingGame"),
			ufilepath.str());
		MessageBoxOk(TheGameText->fetch("GUI:Error"), message, 0);
		reinterpret_cast<Gen009D6DD0 *>(&xferSave)->bfmeClose();
		file->close();
		if (TheWatchdog != 0)
			TheWatchdog->resumeTimeouts();
		return SC_ERROR;
	}

	reinterpret_cast<Gen009D6DD0 *>(&xferSave)->bfmeClose();
	file->close();
	if (showMessage)
	{
		UnicodeString message = TheGameText->fetch("GUI:GameSaveComplete");
		TheInGameUI->message(message);
	}
	if (TheWatchdog != 0)
		TheWatchdog->resumeTimeouts();
	return SC_OK;
}
