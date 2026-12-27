// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /MD /EHsc

#include "ascii_string.h"

// Open-BFME5: RecorderClass's constructor, retail 0x000993E0, 103 bytes. The
// body carried only a machine byte-dump row; the symbols.csv pin names it, and
// the member constructor and the init it ends with are pinned with this row.
//
// SubsystemInterface is the base -- the same constructor at 0x009A1A30
// W3DTerrainVisualBase calls -- and the class puts its own vtable over it.
// Then two pointers at +0x10 and +0x1C are nulled, the member at +0x20 is
// constructed through its own constructor, the word at +0x2B0 is cleared and
// init runs on this.
//
// The unwind slot goes 0, 2, 3 rather than counting every step, because the two
// nulled members cannot throw: the compiler only writes the state where a call
// follows, and by then those two are already accounted for.

class ReplayGameInfo
{
public:
	ReplayGameInfo();					// ILT 0x00016D47
	~ReplayGameInfo();

private:
	// ReplayGameInfo is 0x278 bytes in this image: a 0x58-byte GameInfo
	// base followed by eight 0x44-byte slots.  The Recorder-owned state starts
	// immediately after it at RecorderClass+0x298.
	char m_bfmeBody[0x278];
};

// The BFME ReplayGameInfo vtable has two leading virtuals before reset.  The
// methods below are declared-only views so their calls resolve to the already
// pinned GameInfo bodies/thunks without changing the constructor's member type.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameInfo
{
public:
	virtual void bfmeGameInfoSlot0(void);
	virtual void bfmeGameInfoSlot1(void);
	virtual void reset(void);
	void clearSlotList(void);
	void setMap(AsciiString mapName);
};

// The ten-byte setter reached by RecorderClass::init is an ICF-folded
// body shared with W3DVolumetricShadow::setOptimalExtrusionPadding.  Its retail
// call-site thunk is pinned at 0x0001F4A6; using the folded owner keeps the
// clean C++ call's ABI and target address without inventing a new pin.
class RecorderClass;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DVolumetricShadow.h
class W3DVolumetricShadow
{
	friend class RecorderClass;

	protected:
	void setOptimalExtrusionPadding(float padding);
};

extern int Rva00096A50Get(void);

// GlobalData's pending/map strings are the adjacent BFME fields at +0xB84 and
// +0xB88.  The pointer itself is the established 0x012ED5C8 singleton.  The
// pending-file test is deliberately local: the retail body inlines the
// StringBase header check instead of calling StringBase::isEmpty.
struct BfmeAsciiStringState
{
	struct Header
	{
		int refCount;
		unsigned short length;
		unsigned short capacity;
	};

	Header *m_data;

	bool isEmpty(void) const
	{
		return m_data == 0 || m_data->length == 0;
	}
};

class BfmeGlobalData
{
private:
	char m_bfmeHead[0x08];

public:
	BfmeAsciiStringState m_mapName;

private:
	char m_bfmeGap[0xB84 - 0x0C];

public:
	BfmeAsciiStringState m_pendingFile;
};

// The one global at 0x012ED5C8 is EA's GlobalData *TheWritableGlobalData
// (defined in Common/GlobalData.cpp). This TU views it as BfmeGlobalData, so
// the extern carries the canonical type and the view is cast at each use.
class GlobalData;
extern GlobalData *TheWritableGlobalData;
extern int NET_CRC_INTERVAL;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	SubsystemInterface();					// retail 0x009A1A30
	virtual ~SubsystemInterface();
	virtual void init(void) = 0;
	virtual bool loadIniFilesFromLegend(void);
	virtual void postProcessLoad(void);
	virtual void reset(void) = 0;
	virtual void update(void) = 0;
	virtual bool rva00067940(int);
	virtual void unidentifiedSlot07(void);
	virtual void unidentifiedSlot08(int);

private:
	AsciiString m_name;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Recorder.h
class RecorderClass : public SubsystemInterface
{
public:
	RecorderClass();
	virtual ~RecorderClass();

	virtual void init(void);					// ILT 0x0000B721
	virtual void reset(void);					// ILT 0x0002B977
	virtual void update(void);

private:
	char m_bfmeHeadA[0x0C - 0x08];
	void *m_file;						// +0x0C
	AsciiString m_fileName;				// +0x10
	int m_currentFilePosition;				// +0x14
	int m_mode;						// +0x18
	AsciiString m_bfmeCurrentReplayFilename;			// +0x1C
	ReplayGameInfo m_gameInfo;				// +0x20
	int m_bfmeNetworkCrcInterval;				// +0x298
	int m_originalGameMode;				// +0x29C
	int m_nextFrame;					// +0x2A0
	int m_bfmeSeedOrDesync;					// +0x2A4
	unsigned char m_doingAnalysis;				// +0x2A8
	char m_bfmeModePadding[0x2AC - 0x2A9];
	int m_bfmeGameMode;					// +0x2AC
	int m_bfme2B0;						// +0x2B0
};

// ??0RecorderClass@@QAE@XZ
RecorderClass::RecorderClass()
{
	m_bfme2B0 = 0;

	init();
}

void RecorderClass::init(void)
{
	// The BFME recorder starts in NONE mode, clears its file state, and resets
	// the embedded ReplayGameInfo before selecting the pending map (or the
	// current map when no pending map is present).
	m_bfmeGameMode = 8;
	m_mode = 2;
	m_file = 0;
	static_cast<StringBase<char> &>(m_fileName).clear();

	GameInfo *gameInfo = reinterpret_cast<GameInfo *>(&m_gameInfo);
	m_currentFilePosition = 0;
	gameInfo->clearSlotList();
	gameInfo->reset();

	if (((BfmeGlobalData *)TheWritableGlobalData)->m_pendingFile.isEmpty())
		gameInfo->setMap(reinterpret_cast<const AsciiString &>(
			((BfmeGlobalData *)TheWritableGlobalData)->m_mapName));
	else
		gameInfo->setMap(reinterpret_cast<const AsciiString &>(
			((BfmeGlobalData *)TheWritableGlobalData)->m_pendingFile));

	W3DVolumetricShadow *seedView = reinterpret_cast<W3DVolumetricShadow *>(gameInfo);
	union BfmeSeedBits
	{
		int integer;
		float real;
	} seed;
	seed.integer = Rva00096A50Get();
	seedView->setOptimalExtrusionPadding(seed.real);

	m_originalGameMode = -1;
	m_bfmeNetworkCrcInterval = NET_CRC_INTERVAL;
	m_nextFrame = 0;
	m_doingAnalysis = 0;
	m_bfmeSeedOrDesync = -1;
}

extern "C" __declspec(dllimport) void __cdecl fclose(void *file);

void RecorderClass::reset(void)
{
	if (m_file)
	{
		fclose(m_file);
		m_file = 0;
	}
	static_cast<StringBase<char> &>(m_fileName).clear();
	init();
}
