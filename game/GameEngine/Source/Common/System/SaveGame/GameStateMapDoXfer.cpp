// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include
// GameStateMap::DoXfer, retail RVA 0x00113280, saves or loads the map embedded
// in a save game.  Its four file-static helpers (0x00112A50, 0x00112BF0,
// 0x00112DA0 and 0x00112F30) take private registers, so they live in this file
// with their only caller.  Structure from Open-BFME-2 e2e9995
// Rva0041AD08Read.cpp; the .wak companion is tested with fopen in BFME 1.
// See targets/game/reverse/identity_evidence/00113280-game-state-map-do-xfer.md.
// These copies are not the retail bodies; keep them off the retail names.
#define setObjectIDCounter setObjectIDCounter_LocalView
#include "ascii_string.h"
#include "snapshot.h"
#include "../../../../../Libraries/Source/xfer/xfer.h"
#include "Common/ObjectID.h"
#include "Common/DrawableID.h"

void *__cdecl operator new[](unsigned int size);
void __cdecl operator delete[](void *memory);

template <> inline bool StringBase<char>::isEmpty() const
{
	return !m_data || m_data->length == 0;
}

// Retail 0x009D6220 uses the canonical cdecl formatter ABI.
class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &);
	~XferException();
	char *text;
	int tag;
};

// The ledger owns the exception's ThrowInfo at 0x011DFE5C under this name, so a
// plain `throw` would reference an unrecorded second name for it. Build the
// exception in plain storage and call the recorded throw helper, as
// GameLogicDoXfer.cpp does.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);

struct XferExceptionStorage
{
	char *text;
	int tag;
};

static __forceinline void throwInvalidData()
{
	XferExceptionStorage error;
	((XferException *)&error)->XferException::XferException(5, 0);
	_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
}

// This interface view covers only the decoded File virtual slots used here.
class File
{
public:
	enum seekMode
	{
		START,
		CURRENT,
		END
	};
	virtual void slot00();
	virtual bool open(const char *filename, int access);
	virtual void close();
	virtual int read(void *buffer, int bytes);
	virtual int write(const void *buffer, int bytes);
	virtual int seek(int bytes, seekMode mode);
};

class FileSystem
{
public:
	File *openFile(const char *filename, int access);
};
extern FileSystem *TheFileSystem;

// The shared Xfer header reserves these two BFME block-management slots.
class Rva00112A50BlockView
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual int beginBlock(const char *name);
	virtual void endBlock();
};

inline AsciiString::AsciiString(const AsciiString &source, int start, int length)
    : StringBase<char>(source, start, length)
{
}

// ?rva00112F30@@YAXABVAsciiString@@AAV1@@Z
static __declspec(noinline) void rva00112F30(const AsciiString &source, AsciiString &destination)
{
	int length = source.StringBase<char>::getLength() - 4;
	if (length > 0)
	{
		AsciiString temporary(source, 0, length);
		temporary.StringBase<char>::concat(".wak", 4);
		destination = temporary;
	}
	else
		destination.StringBase<char>::set("", 0);
}

// ?embedPristineMap@@YAXVAsciiString@@PAVXfer@@@Z
static __declspec(noinline) void embedPristineMap(AsciiString map, Xfer *xfer)
{
	File *file = TheFileSystem->openFile(map.str(), 0x41);
	if (file == 0)
		throwInvalidData();
	unsigned int size = file->seek(0, File::END);
	file->seek(0, File::START);
	char *buffer = (char *)::operator new[](size);
	if (buffer == 0)
		throwInvalidData();
	if (file->read(buffer, size) != size)
	{
		::operator delete[](buffer);
		throwInvalidData();
	}
	file->close();
	reinterpret_cast<Rva00112A50BlockView *>(xfer)->beginBlock("PristineMap");
	(*xfer) == size;
	xfer->XferRawBytes(buffer, size);
	reinterpret_cast<Rva00112A50BlockView *>(xfer)->endBlock();
	::operator delete[](buffer);
}

extern "C" __declspec(dllimport) void *__cdecl fopen(const char *name, const char *mode);
extern "C" __declspec(dllimport) int __cdecl fseek(void *stream, int offset, int origin);
extern "C" __declspec(dllimport) int __cdecl ftell(void *stream);
extern "C" __declspec(dllimport) unsigned int __cdecl fread(void *buffer, unsigned int size,
                                                            unsigned int count, void *stream);
extern "C" __declspec(dllimport) unsigned int __cdecl fwrite(const void *buffer, unsigned int size,
                                                             unsigned int count, void *stream);
extern "C" __declspec(dllimport) void __cdecl fclose(void *stream);

// ?embedInUseMap@@YAXVAsciiString@@PAVXfer@@@Z
static __declspec(noinline) void embedInUseMap(AsciiString map, Xfer *xfer)
{
	unsigned int size;
	void *fp = fopen(map.str(), "rb");
	if (fp == 0)
	{
		throwInvalidData();
	}

	// how big is the map file
	fseek(fp, 0, 2 /* SEEK_END */);
	size = ftell(fp);

	// rewind file back to start
	fseek(fp, 0, 0 /* SEEK_SET */);

	char *buffer = (char *)::operator new[](size);
	if (buffer == 0)
	{
		throwInvalidData();
	}

	if (fread(buffer, 1, size, fp) != size)
	{
		::operator delete[](buffer);
		throwInvalidData();
	}

	reinterpret_cast<Rva00112A50BlockView *>(xfer)->beginBlock("InUseMap");
	(*xfer) == size;
	xfer->XferRawBytes(buffer, size);
	reinterpret_cast<Rva00112A50BlockView *>(xfer)->endBlock();

	fclose(fp);
	::operator delete[](buffer);
}

// ?extractAndSaveMap@@YAXVAsciiString@@PAVXfer@@@Z
static __declspec(noinline) void extractAndSaveMap(AsciiString mapToSave, Xfer *xfer)
{
	unsigned int dataSize;

	void *fp = fopen(mapToSave.str(), "w+b");
	if (fp == 0)
	{
		throwInvalidData();
	}

	reinterpret_cast<Rva00112A50BlockView *>(xfer)->beginBlock("EmbeddedMap");
	(*xfer) == dataSize;

	char *buffer = (char *)::operator new[](dataSize);
	if (buffer == 0)
	{
		throwInvalidData();
	}

	xfer->XferRawBytes(buffer, dataSize);
	if (fwrite(buffer, 1, dataSize, fp) != dataSize)
	{
		::operator delete[](buffer);
		throwInvalidData();
	}

	fclose(fp);
	reinterpret_cast<Rva00112A50BlockView *>(xfer)->endBlock();
	::operator delete[](buffer);
}

class GameInfo
{
public:
	GameInfo();
	~GameInfo();
	virtual void slot00();
	virtual void slot01();
	virtual void reset();
	void init();
	void clearSlotList();

private:
	unsigned char m_storage[0x54];
};

class SkirmishGameInfo : public GameInfo, public Snapshot
{
public:
	SkirmishGameInfo();
	virtual ~SkirmishGameInfo();
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer(Xfer &xfer);

private:
	unsigned char m_skirmishSlot[0x220];
};
extern SkirmishGameInfo *TheSkirmishGameInfo;

struct SaveMapRecord
{
	AsciiString saveGameMapName;
	AsciiString pristineMapName;
};

class GameState
{
public:
	AsciiString getFilePathInSaveDirectory(const AsciiString &leaf) const;
	AsciiString getMapLeafName(const AsciiString &path) const;
	AsciiString realMapPathToPortableMapPath(const AsciiString &path) const;
	AsciiString portableMapPathToRealMapPath(const AsciiString &path) const;
	bool isInSaveDirectory(const AsciiString &path) const;
	unsigned char prefix[0x18];
	SaveMapRecord saveGameInfo;
};
extern GameState *TheGameState;

class GameLogic
{
public:
	ObjectID getObjectIDCounter() { return m_nextObjID; }
	void setObjectIDCounter(ObjectID nextObjID) { m_nextObjID = nextObjID; }
	void startNewGame(bool loadingSaveGame);
	unsigned char prefix[0x6A];
	bool m_loadingSave;
	unsigned char gap6B[0x9D];
	ObjectID m_nextObjID;
	int m_gameMode;
};
extern GameLogic *TheGameLogic;

class GameClient
{
public:
	unsigned char prefix[0x28];
	DrawableID m_nextDrawableID;
};
extern GameClient *TheGameClient;

class GlobalData
{
public:
	unsigned char prefix[8];
	AsciiString m_mapName;
};
extern GlobalData *TheWritableGlobalData;

// ILT 0x0000C9B4 and 0x00008CA1.
Xfer &operator==(Xfer &xfer, ObjectID &id);
Xfer &operator==(Xfer &xfer, DrawableID &id);

struct XferVersionInfo
{
	XferVersionInfo(unsigned char v, unsigned char c) : version(v), currentVersion(c) {}
	unsigned char version, currentVersion;
};

class GameStateMap
{
public:
	virtual void DoXfer(Xfer &xfer);
};

// ?DoXfer@GameStateMap@@UAEXAAVXfer@@@Z
void GameStateMap::DoXfer(Xfer &xfer)
{
	if (xfer.IsLoading())
		TheGameLogic->m_loadingSave = true;
	XferVersionInfo version(1, 2);
	xfer == (Xfer::Version &)version;
	SaveMapRecord *saveGameInfo = &TheGameState->saveGameInfo;
	bool firstSave = false;
	if (xfer.IsStoring())
	{
		AsciiString mapLeafName = TheGameState->getMapLeafName(TheWritableGlobalData->m_mapName);
		saveGameInfo->saveGameMapName = TheGameState->getFilePathInSaveDirectory(mapLeafName);
		{
			AsciiString portable = TheGameState->realMapPathToPortableMapPath(saveGameInfo->saveGameMapName);
			xfer == portable;
		}
		if (!TheGameState->isInSaveDirectory(TheWritableGlobalData->m_mapName))
		{
			saveGameInfo->pristineMapName = TheWritableGlobalData->m_mapName;
			firstSave = true;
		}
		{
			AsciiString portable = TheGameState->realMapPathToPortableMapPath(saveGameInfo->pristineMapName);
			xfer == portable;
		}
		int gameMode = TheGameLogic->m_gameMode;
		xfer == gameMode;
	}
	else
	{
		AsciiString portable;
		xfer == portable;
		saveGameInfo->saveGameMapName = TheGameState->portableMapPathToRealMapPath(portable);
		if (!TheGameState->isInSaveDirectory(saveGameInfo->saveGameMapName))
			throwInvalidData();
		TheWritableGlobalData->m_mapName = saveGameInfo->saveGameMapName;
		xfer == saveGameInfo->pristineMapName;
		saveGameInfo->pristineMapName =
		    TheGameState->portableMapPathToRealMapPath(saveGameInfo->pristineMapName);
		int gameMode;
		xfer == gameMode;
		TheGameLogic->m_gameMode = gameMode;
	}
	if (xfer.IsStoring())
	{
		AsciiString auxiliary;
		if (firstSave == true)
		{
			embedPristineMap(saveGameInfo->pristineMapName, &xfer);
			if (version.currentVersion >= 2)
			{
				rva00112F30(saveGameInfo->pristineMapName, auxiliary);
				if (!auxiliary.isEmpty())
				{
					void *fp = fopen(auxiliary.str(), "rb");
					bool exists = fp != 0;
					xfer == exists;
					if (exists)
					{
						fclose(fp);
						embedPristineMap(auxiliary, &xfer);
					}
				}
			}
		}
		else
		{
			embedInUseMap(saveGameInfo->saveGameMapName, &xfer);
			if (version.currentVersion >= 2)
			{
				rva00112F30(saveGameInfo->saveGameMapName, auxiliary);
				if (!auxiliary.isEmpty())
				{
					void *fp = fopen(auxiliary.str(), "rb");
					bool exists = fp != 0;
					xfer == exists;
					if (exists)
					{
						fclose(fp);
						embedInUseMap(auxiliary, &xfer);
					}
				}
			}
		}
	}
	else
	{
		AsciiString auxiliary;
		rva00112F30(saveGameInfo->saveGameMapName, auxiliary);
		extractAndSaveMap(saveGameInfo->saveGameMapName, &xfer);
		if (version.currentVersion >= 2 && !auxiliary.isEmpty())
		{
			bool exists = false;
			xfer == exists;
			if (exists)
				extractAndSaveMap(auxiliary, &xfer);
		}
	}
	ObjectID highObjectID = TheGameLogic->getObjectIDCounter();
	xfer == highObjectID;
	TheGameLogic->setObjectIDCounter(highObjectID);
	DrawableID highDrawableID = TheGameClient->m_nextDrawableID;
	xfer == highDrawableID;
	DrawableID &nextDrawableID = TheGameClient->m_nextDrawableID;
	nextDrawableID = highDrawableID;
	if (TheGameLogic->m_gameMode == 2)
	{
		if (!TheSkirmishGameInfo)
		{
			TheSkirmishGameInfo = new SkirmishGameInfo;
			TheSkirmishGameInfo->init();
			TheSkirmishGameInfo->clearSlotList();
			TheSkirmishGameInfo->reset();
		}
		xfer == *(Snapshot *)TheSkirmishGameInfo;
	}
	else if (TheSkirmishGameInfo)
	{
		delete TheSkirmishGameInfo;
		TheSkirmishGameInfo = 0;
	}
	if (xfer.IsLoading())
	{
		TheGameLogic->startNewGame(true);
		TheGameLogic->m_loadingSave = false;
	}
}

// Both names are the body at 0x0010C3C0.
#pragma comment(linker, "/alternatename:??8@YAAAVXfer@@AAV0@AAW4ObjectID@@@Z=?Rva0010C3C0@@YAAAVXfer@@PAVMidVirtualSlot90Receiver@@PAX@Z")
// Both names are the body at 0x0010C3E0.
#pragma comment(linker, "/alternatename:??8@YAAAVXfer@@AAV0@AAW4DrawableID@@@Z=?Rva0010C3E0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")
