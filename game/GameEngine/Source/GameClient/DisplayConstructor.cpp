// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Source/Common/System /Igame/Libraries/Source/WWVegas/WWLib
//
// The Display constructor, retail RVA 0x0040F260, 508 bytes.
//
// Identity: installs the Display vtable 0x010F0DC0 (Display::update is its slot
// 5) and is the base constructor that W3DDisplay's constructor at 0x006EF850
// calls.  The sorted ILT slot 0x0003198F agrees with the name.
// Zero Hour twin: GameClient/Display.cpp.  BFME moved the cinematic text, the
// video stream and the movie clock into small structs with their own
// constructors, which is where the store order comes from.

#include "PreRTS.h"

#include "../../../Libraries/Source/subsystem/SubsystemInterface.h"

#include "../../../Libraries/Source/string/StringBase.h"

#include "ascii_string.h"

#include "unicode_string.h"

typedef unsigned long DWORD;
extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(__int64 *);

extern __int64 Counter0040F780;			///< timer frequency, read by the movie clock at 0x0040F780

// Retail inlines both; the destructor calls StringBase::releaseBuffer directly.
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

struct DisplayVideoConfig
{
	DisplayVideoConfig() : m_unknown00(0), m_unknown04(0), m_unknown08(0), m_unknown0c(false) {}

	int m_unknown00;
	int m_unknown04;
	int m_unknown08;
	bool m_unknown0c;
};

struct DisplayMovieThread
{
	DisplayMovieThread() : m_threadId(GetCurrentThreadId()), m_unknown0d(false)
	{
		m_unknown04 = 0;
		m_unknown08 = 0;
		m_unknown0c = false;
		m_unknown10 = 0;
		m_unknown14 = false;
	}

	DWORD m_threadId;
	int m_unknown04;
	int m_unknown08;
	bool m_unknown0c;
	bool m_unknown0d;
	int m_unknown10;
	bool m_unknown14;
};

struct DisplayMovieImage
{
	DisplayMovieImage()
	{
		m_unknown00 = 0;
		m_unknown04 = 0;
		m_unknown08 = 0;
		m_unknown0c = 0;
		m_unknown10 = 0;
		m_unknown14 = 0;
	}

	int m_unknown00;
	int m_unknown04;
	int m_unknown08;
	int m_unknown0c;
	int m_unknown10;
	int m_unknown14;
};

class Display
{
public:
	void bfmeStopMovie();
};

// Display, under the name its vtable and destructor have in the ledger.  Only the
// members the constructor touches; the other virtuals are left out.
class BfmeObjEE : public SubsystemInterface
{
public:
	BfmeObjEE();
	virtual ~BfmeObjEE();

private:
	int clearVideoPointers()
	{
		m_unknown28 = 0;
		m_unknown2c = 0;
		m_unknown30 = 0;
		m_unknown34 = 0;
		return 0;
	}

	int m_width;							///< this+0x08
	int m_height;
	int m_bitDepth;
	bool m_windowed;
	void *m_viewList;						///< this+0x18
	float m_unknown1c;
	float m_unknown20;
	float m_unknown24;
	int m_unknown28;
	int m_unknown2c;
	int m_unknown30;
	int m_unknown34;
	DisplayVideoConfig m_videoConfig;		///< this+0x38
	int m_unknown48;
	DisplayMovieThread m_movieThread;		///< this+0x4c
	DisplayMovieImage m_movieImages[3];		///< this+0x64
	UnicodeString m_unknownac;
	int m_unknownb0;
	int m_unknownb4;
	int m_unknownb8;
	float m_unknownbc;
	float m_unknownc0;
	float m_unknownc4;
	float m_unknownc8;
	AsciiString m_currentlyPlayingMovie;	///< this+0xcc
	float m_letterBoxFadeLevel;
	bool m_letterBoxEnabled;
	int m_unknownd8;
	int m_movieHoldTime;
	int m_copyrightHoldTime;
	int m_elapsedMovieTime;
	int m_elapsedCopywriteTime;
	AsciiString m_cinematicText;			///< this+0xec
	int m_unknownf0;
	int m_unknownf4;
	float m_unknownf8;
	float m_unknownfc;
	float m_unknown100;
	float m_unknown104;
	bool m_unknown108;
	int m_unknown10c;
	bool m_unknown110;
	bool m_unknown111;
	int m_unknown114;
	float m_unknown118;
	float m_unknown11c;
	int m_unknown120;
	float m_unknown124;
	float m_unknown128;
	float m_unknown12c;
	float m_unknown130;
	int m_unknown134;
	int m_unknown138;
	bool m_unknown13c;
};

// ??0BfmeObjEE@@QAE@XZ
BfmeObjEE::BfmeObjEE() :
	m_width(0), m_height(0), m_bitDepth(0), m_windowed(false), m_viewList(0),
	m_unknown1c(0), m_unknown20(0), m_unknown24(0),
	m_unknown48(clearVideoPointers()),
	m_unknownb0(0), m_unknownb4(0), m_unknownb8(0),
	m_unknownbc(0), m_unknownc0(0), m_unknownc4(0), m_unknownc8(0),
	m_letterBoxFadeLevel(0), m_letterBoxEnabled(false), m_unknownd8(0),
	m_movieHoldTime(-1), m_copyrightHoldTime(-1), m_elapsedMovieTime(0), m_elapsedCopywriteTime(0),
	m_unknownf0(0), m_unknownf4(0), m_unknownf8(0), m_unknownfc(0), m_unknown100(0), m_unknown104(0),
	m_unknown108(false), m_unknown10c(0), m_unknown110(false), m_unknown111(false),
	m_unknown114(0), m_unknown118(1.0f), m_unknown11c(0),
	m_unknown120(0), m_unknown124(0), m_unknown128(0), m_unknown12c(0), m_unknown130(0),
	m_unknown134(0), m_unknown138(0), m_unknown13c(true)
{
	m_currentlyPlayingMovie.clear();
	QueryPerformanceFrequency(&Counter0040F780);
	((Display *)this)->bfmeStopMovie();
	m_unknown120 = 0;
	m_unknown124 = 0;
	m_unknown128 = 0;
	m_unknown12c = 0;
	m_unknown130 = 0;
	m_unknown134 = 0;
}
