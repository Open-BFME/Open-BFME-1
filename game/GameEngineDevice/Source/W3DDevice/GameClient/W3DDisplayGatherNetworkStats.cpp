// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/stringbaseunicode

// W3DDisplay::gatherNetworkStats (0x006EE800, 2784 bytes): fills the seventeen
// network debug display strings. The statements follow the BFME 2 version of the
// method; the class views below model only what the body reads.

#include <wchar.h>
#include "ascii_string.h"
#include "Common/UnicodeString.h"
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

template <>
inline void StringBase<wchar_t>::set(const wchar_t *text)
{
	set(text, (int)wcslen(text));
}

template <typename T>
inline bool StringBase<T>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

inline UnicodeString::~UnicodeString()
{
	((StringBase<wchar_t> *)this)->releaseBuffer();
}

class GameFont;

class FontLibrary
{
public:
	GameFont *getFont(AsciiString *name, Real size, Bool bold);
};

extern FontLibrary *TheFontLibrary;

struct FontDesc
{
	AsciiString name;
	Int size;
	Bool bold;
};

class GlobalLanguage
{
public:
	unsigned char m_unmodelled00[0xC4];
	FontDesc m_nativeDebugDisplay;
};

extern GlobalLanguage *TheGlobalLanguageData;

class DisplayString
{
public:
	virtual ~DisplayString();
	virtual void setText(UnicodeString text);
	virtual UnicodeString getText();
	virtual Int getTextLength();
	virtual void notifyTextChanged();
	virtual void reset();
	virtual void setFont(GameFont *font);
};

class DisplayStringManager
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual DisplayString *newDisplayString();
};

extern DisplayStringManager *TheDisplayStringManager;

struct PlayerLeaveStatus
{
	Int m_status;
	Int m_quitFrame;
	Int m_defeatFrame;
	Int m_victoryFrame;
	Bool m_notPresent;
	unsigned char padding[3];
	Int m_isHuman;
	AsciiString m_playerName;
};

class GameLogic
{
public:
	PlayerLeaveStatus *getPlayerLeaveStatus(Int playerIndex);
	UnsignedInt getFrame() const { return m_frame; }

private:
	unsigned char m_unmodelled00[0x3C];
	UnsignedInt m_frame;
};

extern GameLogic *TheGameLogic;

class NetworkInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual Bool isPacketRouter();
	virtual UnsignedInt getPacketRouterSlot();
	virtual void slot94();
	virtual void slot98();
	virtual UnicodeString getPlayerName(Int slot);
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual Real getIncomingBytesPerSecond();
	virtual Real getIncomingPacketsPerSecond();
	virtual Real getOutgoingBytesPerSecond();
	virtual Real getOutgoingPacketsPerSecond();
	virtual void slotC4();
	virtual void slotC8();
	virtual Int getFramesBehindPacketRouter();
	virtual Int getRunAheadCeilingHits();
	virtual Int getSequentialBuffer(Int slot);
	virtual Int getSlotFrame(Int slot);
};

extern NetworkInterface *TheNetwork;

class GameEngine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual Int getFramesPerSecondLimit();
};

extern GameEngine *TheGameEngine;

class GlobalData;
extern GlobalData *TheWritableGlobalData;

// The global data fields this body reads.
struct Rva006EE800GlobalData
{
	unsigned char m_unmodelled000[0x24];
	Int m_framesPerSecondLimit;
	unsigned char m_unmodelled028[0xBC8 - 0x28];
	Int m_iniCRC;
	Int m_exeCRC;
	Int m_fieldBD0;
	Int m_cmdCRC;
};

extern "C" unsigned long __stdcall bfme_timeGetTime();

// Frame pacing statistics; the names follow the line they print or the address.
extern Int BfmeSkippedClientFrames;
extern UnsignedInt g_Va012ED50C;	// total sleep time
extern Int g_Va012ED510;		// last sleep
extern Int g_Va012ED514;		// last frame delta
extern UnsignedInt g_Va012ED51C;	// engine start time
extern Bool g_Va012ED520;		// frame rate is limited
extern Real g_Va012A72A4;		// logic time scale
extern Real g_Va012F8050;		// average frame rate ratio
extern "C" Int __identifier("?g_012F8054@@3HA");		// frame of the last run-ahead change
#define g_Va012F8054 __identifier("?g_012F8054@@3HA")
extern Int g_Va012F81C0;		// last run-ahead ceiling hits

enum { NETWORK_DEBUG_LINES = 17 };

class W3DDisplay
{
protected:
	void gatherNetworkStats();

private:
	unsigned char m_unmodelled000[0x22C];
	DisplayString *m_networkDebugString[NETWORK_DEBUG_LINES];
};

#define GLOBAL_DATA ((Rva006EE800GlobalData *)TheWritableGlobalData)

void W3DDisplay::gatherNetworkStats()
{
	UnicodeString unibuffer;
	UnicodeString unibuffer2;

	if (!m_networkDebugString[0])
	{
		GameFont *font;
		GlobalLanguage *language = TheGlobalLanguageData;
		if (language && !language->m_nativeDebugDisplay.name.isEmpty())
		{
			font = TheFontLibrary->getFont(&language->m_nativeDebugDisplay.name,
				(Real)language->m_nativeDebugDisplay.size, language->m_nativeDebugDisplay.bold);
		}
		else
		{
			AsciiString fixedSys("FixedSys");
			font = TheFontLibrary->getFont(&fixedSys, 8.0f, false);
		}
		for (Int i = 0; i < NETWORK_DEBUG_LINES; ++i)
		{
			if (!m_networkDebugString[i])
			{
				m_networkDebugString[i] = TheDisplayStringManager->newDisplayString();
				m_networkDebugString[i]->setFont(font);
			}
		}
	}

	Real fps = GLOBAL_DATA->m_framesPerSecondLimit * g_Va012F8050;

	Real sleptTime = g_Va012ED50C;
	Int sleptMinutes = sleptTime / 60000.0f;
	Int sleptSeconds = (sleptTime - sleptMinutes * 60000.0f) / 1000.0f;
	Int sleptTenths = (sleptTime - (sleptMinutes * 60000.0f + sleptSeconds * 1000.0f)) * 0.1f;

	UnsignedInt elapsed = bfme_timeGetTime() - g_Va012ED51C;
	Real totalTime = elapsed;
	Int totalMinutes = totalTime / 60000.0f;
	Int totalSeconds = (totalTime - totalMinutes * 60000.0f) / 1000.0f;
	Int totalTenths = (totalTime - (totalMinutes * 60000.0f + totalSeconds * 1000.0f)) * 0.1f;

	if (g_Va012ED520)
	{
		unibuffer.format(UnicodeString(L"FPS:%2.2f (%3d%% max) FPSLimit:%d, SCALAR:%1.2f, FSkipped:%d, Slept:%02dms, Delta:%02dms"),
			fps, (Int)(g_Va012F8050 * 100.0f), TheGameEngine->getFramesPerSecondLimit(),
			g_Va012A72A4, BfmeSkippedClientFrames, g_Va012ED510, g_Va012ED514);
	}
	else
	{
		unibuffer.format(UnicodeString(L"FPS:%2.2f (%3d%% max) FPSLimit:NA, SCALAR:%1.2f, FSkipped:%d, Slept:%02dms, Delta:%02dms"),
			fps, (Int)(g_Va012F8050 * 100.0f),
			g_Va012A72A4, BfmeSkippedClientFrames, g_Va012ED510, g_Va012ED514);
	}
	unibuffer2.format(UnicodeString(L", TSlept:%02d:%02d:%02d, Total:%02d:%02d:%02d"),
		sleptMinutes, sleptSeconds, sleptTenths, totalMinutes, totalSeconds, totalTenths);
	unibuffer.concat(unibuffer2);
	m_networkDebugString[0]->setText(unibuffer);

	// Retail passes one argument more than the format string names.
	unibuffer.format(UnicodeString(L"Frame: %d -- exeCRC=%d, iniCRC=%d, cmdCRC=%d"), TheGameLogic->getFrame(),
		GLOBAL_DATA->m_exeCRC, GLOBAL_DATA->m_fieldBD0, GLOBAL_DATA->m_iniCRC, GLOBAL_DATA->m_cmdCRC);
	m_networkDebugString[1]->setText(unibuffer);

	if (TheNetwork)
	{
		unibuffer.format(UnicodeString(L"Bandwidth IN: %.2f bytes/sec, %.2f packets/sec"),
			TheNetwork->getIncomingBytesPerSecond(), TheNetwork->getIncomingPacketsPerSecond());
		m_networkDebugString[2]->setText(unibuffer);
		unibuffer.format(UnicodeString(L"Bandwidth OUT: %.2f bytes/sec, %.2f packets/sec"),
			TheNetwork->getOutgoingBytesPerSecond(), TheNetwork->getOutgoingPacketsPerSecond());
		m_networkDebugString[3]->setText(unibuffer);

		UnsignedInt packetRouterSlot = TheNetwork->getPacketRouterSlot();
		if (packetRouterSlot >= 8)
			return;

		if (TheNetwork->isPacketRouter())
		{
			UnicodeString unused;
			AsciiString routerName(TheNetwork->getPlayerName(packetRouterSlot));
			unibuffer.format(UnicodeString(L"**** I (Slot %d:%S) am the packet router ****"), packetRouterSlot, routerName.str());
			m_networkDebugString[7]->setText(unibuffer);
			unibuffer.format(UnicodeString(L"Frame: %d"), TheGameLogic->getFrame());
			m_networkDebugString[9]->setText(unibuffer);
		}
		else
		{
			AsciiString routerName(TheNetwork->getPlayerName(packetRouterSlot));
			unibuffer.format(UnicodeString(L"---- Other machine (Slot %d:%S) is the packet router ----"), packetRouterSlot, routerName.str());
			m_networkDebugString[7]->setText(unibuffer);
			unibuffer.format(UnicodeString(L"Frames behind the packet router: %d"), TheNetwork->getFramesBehindPacketRouter());
			m_networkDebugString[8]->setText(unibuffer);
			unibuffer.format(UnicodeString(L"Total # of times we've hit the run-ahead ceiling: %d times within %d frames"),
				TheNetwork->getRunAheadCeilingHits(), TheGameLogic->getFrame());
			m_networkDebugString[9]->setText(unibuffer);
		}

		for (Int i = 1; i < 8; ++i)
		{
			PlayerLeaveStatus *status = TheGameLogic->getPlayerLeaveStatus(i);
			if (status->m_notPresent)
				continue;

			if (status->m_status)
			{
				if (status->m_status == 2)
					unibuffer.format(UnicodeString(L"Player %d(%S) was voted out on frame %d"), i, status->m_playerName.str(), status->m_quitFrame);
				else if (status->m_status == 1)
					unibuffer.format(UnicodeString(L"Player %d(%S) quit gracefully on frame %d"), i, status->m_playerName.str(), status->m_quitFrame);
			}
			else
			{
				if (status->m_isHuman == 1)
				{
					unibuffer.format(UnicodeString(L"AIPlayer %d(%S)"), i, status->m_playerName.str());
				}
				else if (TheNetwork->isPacketRouter())
				{
					Int framesAhead = TheNetwork->getSlotFrame(i) - TheGameLogic->getFrame() + 1;
					if (framesAhead == -10)
						unibuffer.format(UnicodeString(L"Player %d(%S) is on frame#: %d (%d) -- NETWORK SIGNAL FLATLINED (WAITING...)"),
							i, status->m_playerName.str(), TheNetwork->getSlotFrame(i), framesAhead);
					else
						unibuffer.format(UnicodeString(L"Player %d(%S) is on frame#: %d (%d)"),
							i, status->m_playerName.str(), TheNetwork->getSlotFrame(i), framesAhead);
				}
				else
				{
					unibuffer.format(UnicodeString(L"Player %d(%S) is active"), i, status->m_playerName.str());
				}

				if (status->m_victoryFrame)
				{
					unibuffer2.format(UnicodeString(L" -- Victorious on frame %d"), status->m_victoryFrame);
					unibuffer.concat(unibuffer2);
				}
				else if (status->m_defeatFrame)
				{
					if (status->m_isHuman == 0)
						unibuffer2.format(UnicodeString(L" -- Defeated on frame %d (OBSERVING)"), status->m_defeatFrame);
					else
						unibuffer2.format(UnicodeString(L" -- Defeated on frame %d"), status->m_defeatFrame);
					unibuffer.concat(unibuffer2);
				}
			}
			m_networkDebugString[9 + i]->setText(unibuffer);
		}

		if (g_Va012F81C0 != TheNetwork->getRunAheadCeilingHits() && TheGameLogic->getFrame() > 5)
		{
			g_Va012F81C0 = TheNetwork->getRunAheadCeilingHits();
			g_Va012F8054 = TheGameLogic->getFrame();
		}
		unibuffer.format(UnicodeString(L"No Run Ahead"));
		m_networkDebugString[4]->setText(unibuffer);

		unibuffer = L"SequentialBuffers: ";
		for (Int j = 0; j < 9; ++j)
		{
			unibuffer2.format(UnicodeString(L"%d "), TheNetwork->getSequentialBuffer(j));
			unibuffer.concat(unibuffer2);
		}
		m_networkDebugString[5]->setText(unibuffer);
	}
	else
	{
		unibuffer.format(UnicodeString(L""));
		m_networkDebugString[3]->setText(unibuffer);
		m_networkDebugString[2]->setText(unibuffer);
		m_networkDebugString[4]->setText(unibuffer);
		m_networkDebugString[6]->setText(unibuffer);
	}
}
