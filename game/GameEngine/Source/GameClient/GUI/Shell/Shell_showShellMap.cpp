// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BFME's Shell::showShellMap keeps the Zero Hour control flow, but uses the
// BFME GlobalData and Shell layouts and drops the blank-window fallback.

#include "../../../../Include/Common/ScalarTypes.h"



struct BfmeStringData
{
	Int m_refCount;
	unsigned short m_length;
};

// isEmpty/isNotEmpty are StringBase<char>'s header-inline members; their
// COMDATs are retail 0x0005E4C0 and 0x0005E510.
template <typename T>
class StringBase
{
public:
	Bool isEmpty() const
	{
		return m_data == 0 || ((const BfmeStringData *)m_data)->m_length == 0;
	}

	Bool isNotEmpty() const
	{
		return !isEmpty();
	}

protected:
	void *m_data;
};

class AsciiString : public StringBase<char>
{
public:
	AsciiString &operator=(const AsciiString &that);
};

class BfmeGlobalData
{
public:
	unsigned char m_unmodelled000[0xb80];
	AsciiString m_initialFile;
	AsciiString m_pendingFile;
	unsigned char m_unmodelledB88[0xbb0 - 0xb88];
	AsciiString m_shellMapName;
	Bool m_shellMapOn;
};

// Retail's global at 0x012ED5C8 is EA's `GlobalData *TheWritableGlobalData`,
// defined once in Common/GlobalData.cpp.  BfmeGlobalData above is this TU's
// view of the pointee, so the canonical global is forward declared and the cast
// at the use is the whole translation.
class GlobalData;
extern GlobalData *TheWritableGlobalData;

static inline BfmeGlobalData *localGlobalData()
{
	return (BfmeGlobalData *)TheWritableGlobalData;
}

class BfmeGameLogic
{
public:
	unsigned char m_unmodelled000[0x10c];
	Int m_gameMode;
};

// Retail's game-mode singleton at 0x012F0898 is GameLogic *TheGameLogic;
// BfmeGameLogic is this TU's view of that pointee.
class GameLogic;
extern GameLogic *TheGameLogic;

class Display
{
public:
	void bfmeStopMovie();
};

extern Display *TheDisplay;

extern "C" void __identifier("?giveBack@Rva0057F100@@QAEXXZ")();

class BfmeShellAudioRelease
{
public:
	void releaseViaThunk()
	{
		typedef void (BfmeShellAudioRelease::*MemberThunk)();
		union
		{
			void (*function)();
			MemberThunk member;
		} thunk;
		thunk.function = __identifier("?giveBack@Rva0057F100@@QAEXXZ");
		(this->*thunk.member)();
	}
};

class GameMessage
{
public:
	void appendIntegerArgument(Int value);
};

class MessageStream
{
public:
#define MESSAGE_STREAM_SLOT(n) virtual void slot##n() = 0
	MESSAGE_STREAM_SLOT(00); MESSAGE_STREAM_SLOT(01); MESSAGE_STREAM_SLOT(02);
	MESSAGE_STREAM_SLOT(03); MESSAGE_STREAM_SLOT(04); MESSAGE_STREAM_SLOT(05);
	MESSAGE_STREAM_SLOT(06); MESSAGE_STREAM_SLOT(07); MESSAGE_STREAM_SLOT(08);
	MESSAGE_STREAM_SLOT(09); MESSAGE_STREAM_SLOT(10); MESSAGE_STREAM_SLOT(11);
	MESSAGE_STREAM_SLOT(12);
#undef MESSAGE_STREAM_SLOT
	virtual GameMessage *appendMessage(Int type) = 0;
};

extern MessageStream *TheMessageStream;

class BfmeAudioClient
{
public:
#define AUDIO_SLOT(n) virtual void slot##n() = 0
	AUDIO_SLOT(00); AUDIO_SLOT(01); AUDIO_SLOT(02); AUDIO_SLOT(03);
	AUDIO_SLOT(04); AUDIO_SLOT(05); AUDIO_SLOT(06); AUDIO_SLOT(07);
	AUDIO_SLOT(08); AUDIO_SLOT(09); AUDIO_SLOT(10); AUDIO_SLOT(11);
	AUDIO_SLOT(12); AUDIO_SLOT(13); AUDIO_SLOT(14); AUDIO_SLOT(15);
	AUDIO_SLOT(16); AUDIO_SLOT(17); AUDIO_SLOT(18);
#undef AUDIO_SLOT
	virtual void stopAudioEvent(UnsignedInt handle) = 0;
};

// Retail's global at 0x012ED668 is EA's `AudioManager *TheAudio`, defined once in
// Common/Audio/GameAudio.cpp. BfmeAudioClient above is this TU's vslot view of it,
// so the canonical global takes an opaque forward declaration and the cast at the
// use is the whole translation.
class AudioManager;

extern AudioManager *TheAudio;

static inline BfmeAudioClient *localTheAudio()
{
	return (BfmeAudioClient *)TheAudio;
}

void InitGameLogicRandom(UnsignedInt seed);

enum BfmeGameMode
{
	BFME_GAME_SHELL = 4,
	BFME_GAME_NONE = 8
};

#include "../../../../Include/Common/Enums/BfmeMessageType.h"





class Shell
{
public:
	Bool showShellMap(Bool useShellMap);

private:
	unsigned char m_unmodelled000[0x4e];
	Bool m_shellMapRequested;
	Bool m_clearBackground;
	unsigned char m_unmodelled050[0x64 - 0x50];
	UnsignedInt m_shellAudioHandle;
};

Bool Shell::showShellMap(Bool useShellMap)
{
	m_shellMapRequested = useShellMap && !localGlobalData()->m_shellMapOn;

	if (localGlobalData()->m_initialFile.isNotEmpty() || TheGameLogic == 0)
		return false;

	m_clearBackground = false;
	if (useShellMap && localGlobalData()->m_shellMapOn)
	{
		TheDisplay->bfmeStopMovie();
		((BfmeShellAudioRelease *)this)->releaseViaThunk();

		if (((BfmeGameLogic *)TheGameLogic)->m_gameMode == BFME_GAME_SHELL)
			return true;

		if (((BfmeGameLogic *)TheGameLogic)->m_gameMode != BFME_GAME_NONE)
			TheMessageStream->appendMessage(BFME_MSG_CLEAR_GAME_DATA);

		localGlobalData()->m_pendingFile = localGlobalData()->m_shellMapName;
		InitGameLogicRandom(0);
		GameMessage *message = TheMessageStream->appendMessage(BFME_MSG_NEW_GAME);
		message->appendIntegerArgument(BFME_GAME_SHELL);
		return true;
	}
	else
	{
		TheDisplay->bfmeStopMovie();

		if (TheAudio != 0)
		{
			localTheAudio()->stopAudioEvent(m_shellAudioHandle);
			m_shellAudioHandle = 1;
		}

		if (((BfmeGameLogic *)TheGameLogic)->m_gameMode == BFME_GAME_SHELL)
			TheMessageStream->appendMessage(BFME_MSG_CLEAR_GAME_DATA);

		return false;
	}
}
