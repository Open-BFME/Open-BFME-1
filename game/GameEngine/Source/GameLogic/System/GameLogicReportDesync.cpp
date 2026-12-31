// cl: /DNDEBUG /MD /EHsc
//
// GameLogic desync reporter, retail RVA 0x00388C10 (1744 bytes).
// On the first CRC mismatch it logs to the replay, closes the script windows and
// shows the desync message; then it writes DESYNC-<frame>-<map>-<player>.txt from
// the CRC stream and, under the binary deep CRC flag, a BIN_DESYNC file as well.
// Follows the BFME 2 donor. Retail passes two values to the forced desync format,
// which has three conversions; that is kept.
//
// The caller processLogicCRC pushes player, frame, stream and thiscall target;
// the third player argument is unused in this body.
// Direct helper identities/routes:
// Recorder::bfmeFlushReplayHeader -> ILT 0x000365D4 -> 0x000971B0 (updates the
// recording header with frame/seed and flushes it); getMode -> 0x00043EEB.
// bfmeShowDesyncDialog -> 0x00020B21 -> 0x00522DD0; this forwards three args
// plus an empty callback object to its four-argument dialog implementation.
// BfmeByteStream::takeBuffer -> 0x009CB1F0; MemoryReadFile::Open -> 0x009CB470.
// bfmeDesyncDetail -> 0x00043072 -> 0x00387D90 (returns an AsciiString ref).
// Recorder::bfmeDumpFrame -> 0x0000D9B8 -> 0x0009A580.
// _bfme_dumpXferStream -> 0x009D9D90; output openFile -> 0x009C8860.
// TheFileSystem VA0x0134CB48; TheRecorder VA0x012ED62C; ScriptActions
// VA0x012F0620 (closeWindows slot10); GameText VA0x012F147C (fetch slot10);
// unknown UI receiver VA0x012F076C (slot12). GlobalData VA0x012ED5C8,
// map name+8; PlayerList VA0x012ED748, localPlayer+0xC, playerName+0x1C.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
template <> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->clear(); }
class File
{
public:
	virtual void slot00(); virtual void slot04(); virtual void close(); virtual void slot0C();
	virtual int write(const void *data, int size);
};
class FileSystem { public: File *openFile(const char *name, int access); };
extern FileSystem *TheFileSystem;
class MemoryReadFile { public: static File *Open( char *data, int size ); };
class MemoryWriteFile { public: char *Rva009CB1F0TakeData(int *size); };
class BfmeByteStream
{
public:
	char *takeBuffer(int *size) { return (char *)((MemoryWriteFile *)this)->Rva009CB1F0TakeData(size); }
	void *m_vtable;
	AsciiString m_name;						// +0x04
};
// The stream dump at 0x009D9D90, defined in Libraries/Source/xfer/XferDumpStream.cpp.
extern "C" void __identifier("?_bfme_dumpXferStream@@YA_NPAVFile@@0@Z")(void);
typedef void (__cdecl *DumpXferStream)(File *input, File *output);
enum RecorderModeType { RECORDERMODETYPE_RECORD = 0, RECORDERMODETYPE_PLAYBACK = 1 };
class CommandDumpFile0009A580;
class RecorderClass
{
public:
	void logCRCMismatch();
	RecorderModeType getMode();
	void dumpCommandHistory0009A580(CommandDumpFile0009A580 *file, unsigned int frame);
};
extern RecorderClass *TheRecorder;
class ScriptActionsInterface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C(); virtual void slot10();
	virtual void slot14(); virtual void slot18(); virtual void slot1C(); virtual void slot20(); virtual void slot24();
	virtual void closeWindows(bool suppressNewWindows);
};
extern ScriptActionsInterface *TheScriptActions;
class GameTextInterface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C(); virtual void slot10();
	virtual void slot14(); virtual void slot18(); virtual void slot1C(); virtual void slot20(); virtual void slot24();
	virtual UnicodeString fetch(const char *label, bool *exists = 0);
};
extern GameTextInterface *TheGameText;
class ScriptEngine
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C(); virtual void slot10();
	virtual void slot14(); virtual void slot18(); virtual void slot1C(); virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C(); virtual void onDesync();
};
extern ScriptEngine *TheScriptEngine;
class GlobalData { public: char pad[8]; AsciiString m_mapName; };
extern GlobalData *TheWritableGlobalData;
class Player { public: char pad[0x1c]; AsciiString m_playerName; };
class PlayerList { public: Player *getLocalPlayer() { return m_local; } char pad[0xc]; Player *m_local; };
extern PlayerList *ThePlayerList;
extern bool ignoreCRCMismatches;
bool g_Va012F4C68;
extern "C" bool __identifier("?g_binaryDeepCRC@@3DA");
extern int forcedCRCFrame;
extern "C" __declspec(dllimport) int __stdcall GetComputerNameA(char *buffer, unsigned long *size);
extern "C" __declspec(dllimport) void __cdecl free(void *block);
void __cdecl bfmeMakeZB(void *type, void *title, void *text);
__forceinline void showMessageBox(int type, const UnicodeString &title, const UnicodeString &text) { bfmeMakeZB((void *)type, (void *)&title, (void *)&text); }
class Rva00387D90String;
class Rva00387D90Owner { public: Rva00387D90String *at(int index); };
class GameLogic
{
public:
	void bfme_reportDesync(BfmeByteStream *stream, unsigned int frame, int player);
	const AsciiString &getCRCDetail(int index) { return *(const AsciiString *)((Rva00387D90Owner *)this)->at(index); }
	unsigned int getDetailCount() const { return detailsEnd - detailsBegin; }
	char pad0[0x3c];
	unsigned int currentFrame;					// +0x3C
	char pad40[0x50 - 0x40];
	AsciiString desyncInfo;
	AsciiString *detailsBegin;			// +0x54
	AsciiString *detailsEnd;
	AsciiString *detailsCapacity;
	AsciiString detailTail;
	AsciiString detailEnd;
	char pad68[4];
	bool sawMismatch;					// +0x6C
	char pad6d[0x1a4 - 0x6d];
	int desyncState;
	bool dialogShown;				// +0x1A8
};

void GameLogic::bfme_reportDesync(BfmeByteStream *stream, unsigned int frame, int player)
{
	sawMismatch = true;
	if (ignoreCRCMismatches && forcedCRCFrame != currentFrame)
		return;
	if (!dialogShown)
	{
		dialogShown = true;
		TheRecorder->logCRCMismatch();
		TheScriptActions->closeWindows(true);
		if (TheRecorder && TheRecorder->getMode() == RECORDERMODETYPE_PLAYBACK && forcedCRCFrame != currentFrame)
		{
			desyncState = 0;
		}
		else
		{
			showMessageBox(3, TheGameText->fetch("GUI:DesyncTitle"), TheGameText->fetch("GUI:DesyncText"));
			desyncState = 0;
		}
		if (!TheRecorder || TheRecorder->getMode() != RECORDERMODETYPE_PLAYBACK || forcedCRCFrame == currentFrame)
			TheScriptEngine->onDesync();
	}
	if (!stream)
		return;

	const AsciiString &mapName = TheWritableGlobalData->m_mapName;
	const char *map;
	const char *begin = mapName.str();
	const char *p = begin + ((const StringBase<char> &)mapName).getLength();
	for (;;)
	{
		if (p == begin)
		{
			map = "";
			break;
		}
		--p;
		if (*p == '\\')
		{
			map = p + 1;
			break;
		}
	}

	AsciiString playerName = ThePlayerList->getLocalPlayer()->m_playerName;
	if (playerName.isEmpty())
	{
		char computerName[256] = { 0 };
		unsigned long size = 256;
		GetComputerNameA(computerName, &size);
		playerName = computerName;
	}

	AsciiString frameName;
	if (stream->m_name.str())
		frameName.format("Frame%s", stream->m_name.str());
	else
		frameName.format("Frame%d", frame);

	AsciiString filename;
	if (frame > 0)
		filename.format("DESYNC-%s-%s-%s.txt", frameName.str(), map, playerName.str());
	else
		filename.format("DESYNC-%s-%s.txt", map, playerName.str());

	File *output = TheFileSystem->openFile(filename.str(), 0x2a);
	if (!output)
		return;
	int size;
	char *buffer = stream->takeBuffer(&size);
	File *input = MemoryReadFile::Open(buffer, size);
	if (!input)
		return;

	AsciiString text;
	if (frame > 0)
	{
		if (g_Va012F4C68)
			text.format("*** Frame #%d -- THIS IS A FAKE DESYNC THAT WAS TRIGGERED INTENTIONALLY BY THIS PLAYER! IGNORE!\n\n", frame);
		else if (forcedCRCFrame == currentFrame)
			text.format("*** Frame #%d -- THIS IS A FORCED DESYNC TRIGGERED ON FRAME %d USING COMMANDLINE -forceDesyncOnFrame %d! IGNORE!!!!\n\n", frame, currentFrame);
		else
			text.format("Frame #%d\n\n", frame);
		output->write(text.str(), ((const StringBase<char> &)text).getLength());
	}
	text = desyncInfo;
	output->write(text.str(), ((const StringBase<char> &)text).getLength());
	for (unsigned int i = 0; i < getDetailCount(); ++i)
	{
		text = getCRCDetail(i);
		output->write(text.str(), ((const StringBase<char> &)text).getLength());
	}
	text = detailTail;
	output->write(text.str(), ((const StringBase<char> &)text).getLength());
	text = detailEnd;
	output->write(text.str(), ((const StringBase<char> &)text).getLength());
	text.format("\n");
	output->write(text.str(), ((const StringBase<char> &)text).getLength());
	text.format("\n--------------------------------------------------------\nREPLAY FILE\n---------------------------------------------------------\n");
	output->write(text.str(), ((const StringBase<char> &)text).getLength());
	TheRecorder->dumpCommandHistory0009A580((CommandDumpFile0009A580 *)output, frame);
	text.format("---------------------------------------------------------\n\n");
	output->write(text.str(), ((const StringBase<char> &)text).getLength());
	((DumpXferStream)__identifier("?_bfme_dumpXferStream@@YA_NPAVFile@@0@Z"))(input, output);
	input->close();
	output->close();
	if (__identifier("?g_binaryDeepCRC@@3DA"))
	{
		if (frame > 0)
			filename.format("BIN_DESYNC-%s-%s-%s.bin", frameName.str(), map, playerName.str());
		else
			filename.format("BIN_DESYNC-%s-%s.bin", map, playerName.str());
		File *binFile = TheFileSystem->openFile(filename.str(), 0x42);
		if (!binFile)
			return;
		binFile->write(buffer, size);
		binFile->close();
	}
	free(buffer);
}
