// ?rva00613d60@Rva00613D60Owner@@QAEXPAURva00613D60Region@@@Z
// Address-derived reconstruction of the retail body at RVA 0x00613D60.
// Rva003C2530Owner::prepare at 0x003BCC70 reaches it through ILT 0x000309EA
// and passes one pointer argument.
// Retail returns with ret 4 at +0x201 and begins INT3 padding at +0x204,
// for 516 bytes.
// The body builds a map path from the argument and queues message 0x1E.
// No evidence names the owner or method, so this source keeps address-derived names.
//
// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/ScalarTypes.h"


class Rva0036CA00Str;

class Rva00386090
{
public:
	void set(Rva0036CA00Str *value);
};

class Rva003860F0
{
public:
	void set(Rva0036CA00Str *first, Rva0036CA00Str *second,
		Rva0036CA00Str *third);
};

class Rva00618E60FieldAddress { public: const void *get() const; };
class Rva00618E70FieldAddress { public: const void *get() const; };
class Rva00618E80FieldAddress { public: const void *get() const; };
class Rva00618E90FieldAddress { public: const void *get() const; };

struct RGBColor;

template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

// upstream layout: reference/shims/stringinline/StringInline.h
template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

private:
	StringBase() : m_data(0) {}
	StringBase(const T *text);
	StringBase(const StringBase<T> &other);
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	StringInlineData<T> *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}

	void __cdecl format(AsciiString text, ...);

	const char *str(void) const
	{
		return m_data ? m_data->m_text : "";
	}
};

class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString(const UnicodeString &other) : StringBase<unsigned short>(other) {}
	~UnicodeString() {}

	static UnicodeString TheEmptyString;
};

enum RecorderModeType
{
	RECORDERMODETYPE_RECORD = 0
};

class RecorderClass
{
public:
	RecorderModeType getMode(void);								///< ILT 0x00043EEB
	void stopRecording(void);										///< ILT 0x0001E745
};

extern RecorderClass *TheRecorder;

class BfmeHost961
{
public:
	void bfmeFallback961(int a, int b);							///< ILT 0x0001C46D
};

class BfmeGameLogicPause
{
public:
	void setGamePaused(Bool paused, int mode, Bool force);		///< ILT 0x00006F50
};

struct Rva00367E30Logic
{
	void rva00010fc8(int value);								///< ILT 0x00010FC8
	void rva00001569(int value);								///< ILT 0x00001569
};

class GameLogic;
extern GameLogic *TheGameLogic;

class BfmeZ1100
{
public:
	void bfmeEnd1100(int value);								///< ILT 0x0003D578
};

class Mouse
{
public:
	void setCursorTooltip(UnicodeString text, int width,
		const RGBColor *color, float delay);					///< ILT 0x000346E9
};

extern Mouse *TheMouse;

extern "C" void __identifier("?bfmeClear@Gen_00613CC0@@QAEXXZ")() throw(...);
class BfmeHostAAY
{
public:
	__forceinline void bfmeStep6AAY()
	{
		union { void (*symbol)(); void (BfmeHostAAY::*member)(); } call;
		call.symbol = &__identifier("?bfmeClear@Gen_00613CC0@@QAEXXZ");
		(this->*call.member)();
	} ///< ILT 0x00010438
};

struct Rva006C9270GlobalData
{
	char m_pad000[0xB84];
	AsciiString m_mapPath;
};

// Native singleton: GlobalData.cpp owns VA012ED5C8.
class GlobalData;
extern GlobalData *TheWritableGlobalData;

void __cdecl InitGameLogicRandom(unsigned int now);										///< ILT 0x0002E8BB

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

class GameMessage
{
public:
	void appendIntegerArgument(int value);						///< ILT 0x00001370
};

class MessageStream
{
public:
	virtual void m00();
	virtual void m04();
	virtual void m08();
	virtual void m0C();
	virtual void m10();
	virtual void m14();
	virtual void m18();
	virtual void m1C();
	virtual void m20();
	virtual void m24();
	virtual void m28();
	virtual void m2C();
	virtual void m30();
	virtual GameMessage *appendMessage(int type);
};

extern MessageStream *TheMessageStream;

class AptPalantir
{
public:
	void hide(Bool hidden);										///< ILT 0x0001420E
};

extern AptPalantir *TheAptPalantir;

class InGameUI
{
public:
	virtual void u00();
	virtual void u04();
	virtual void u08();
	virtual void u0C();
	virtual void u10();
};

extern InGameUI *TheInGameUI;

// The pointee at retail 0x012F7090 is SinglePlayerSkirmishGameInfo: its ctor
// (??0SinglePlayerSkirmishGameInfo@@QAE@XZ, 0x00619720, matched) publishes its
// new(0x27C) result there (at 0x0061B58B), and its Snapshot table 0x011171C8
// names the class (identity_evidence/0061fda0-singleplayerskirmishgameinfo-xfer.md).
// The global's EA name is unproven (the class is BFME-1-only; no donor or image
// evidence names the pointer), so the pointer keeps the address name. A data row
// cannot own it: its retail .data cell holds a runtime pointer, not a zero or a
// relocatable address, so tools/add_data_match.py cannot verify the datum.
class SinglePlayerSkirmishGameInfo;
extern "C" SinglePlayerSkirmishGameInfo *__identifier("?g_Va012F7090@@3PAXA");
#define g_Va012F7090 __identifier("?g_Va012F7090@@3PAXA")

class GameInfo
{
public:
	void setMap(AsciiString path);
};

class Glo012F1028Type
{
public:
	char m_pad00[0x90];
	int m_at90;
};

// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

struct Rva00613D60Region
{
										///< ILT 0x00040D31
										///< ILT 0x000149B6
									///< ILT 0x0003F31E
									///< ILT 0x00024505

	char m_pad00[8];
	AsciiString m_name;
};

class Rva00613D60Owner
{
public:
	void rva00613d60(Rva00613D60Region *region);
};

void Rva00613D60Owner::rva00613d60(Rva00613D60Region *region)
{
	if (TheRecorder->getMode() == RECORDERMODETYPE_RECORD)
		TheRecorder->stopRecording();

	((BfmeHost961 *)TheGameLogic)->bfmeFallback961(0, 0);
	((BfmeZ1100 *)TheMouse)->bfmeEnd1100(0);
	((BfmeHostAAY *)this)->bfmeStep6AAY();

	const char *name = region->m_name.str();
	AsciiString path;
	path.format(AsciiString("maps\\%s\\%s.map"), name, name);
	reinterpret_cast<Rva006C9270GlobalData *>(TheWritableGlobalData)->m_mapPath.format(path);

	if (g_Va012F7090 != 0)
		InitGameLogicRandom(timeGetTime());
	else
		InitGameLogicRandom(0);

	GameMessage *message = TheMessageStream->appendMessage(0x1E);

	((BfmeGameLogicPause *)TheGameLogic)->setGamePaused(true, 1, false);
	((BfmeGameLogicPause *)TheGameLogic)->setGamePaused(false, 1, false);

	((Rva00386090 *)TheGameLogic)->set((Rva0036CA00Str *)((Rva00618E60FieldAddress *)region)->get());
	((Rva003860F0 *)TheGameLogic)->set(
		(Rva0036CA00Str *)((Rva00618E70FieldAddress *)region)->get(),
		(Rva0036CA00Str *)((Rva00618E80FieldAddress *)region)->get(),
		(Rva0036CA00Str *)((Rva00618E90FieldAddress *)region)->get());

	((AptPalantir *)TheAptPalantir)->hide(true);
	TheInGameUI->u10();
	TheMouse->setCursorTooltip(UnicodeString::TheEmptyString, -1, 0, 1.0f);

	int extra;
	if (g_Va012F7090 != 0)
	{
		((GameInfo *)g_Va012F7090)->setMap(path);
		message->appendIntegerArgument(6);
		extra = Glo012F1028->m_at90;
		message->appendIntegerArgument(extra);
		message->appendIntegerArgument(0);
	}
	else
	{
		message->appendIntegerArgument(0);
		extra = Glo012F1028->m_at90;
		message->appendIntegerArgument(extra);
		message->appendIntegerArgument(0);
	}
}
