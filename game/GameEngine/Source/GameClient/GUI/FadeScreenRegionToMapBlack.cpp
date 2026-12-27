// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
#include "StringInline.h"

#include "../../../Include/Common/ScalarTypes.h"


struct RGBColor;

enum RecorderModeType
{
	RECORDERMODETYPE_RECORD,
	RECORDERMODETYPE_PLAYBACK,
	RECORDERMODETYPE_NONE
};

class RecorderClass
{
public:
	RecorderModeType getMode();
	void stopRecording();
};
extern RecorderClass *TheRecorder;

class BfmeGameLogicPause
{
public:
	void clearGameData(Bool showScoreScreen, Bool unknown);
};
class GameLogic;
extern GameLogic *TheGameLogic;

class Glo012F7048Type
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void setEnabled(Bool enabled);
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void setMode(Int mode, Bool enabled);
};
// Retail 0x012F7048 is ?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A (data_rows.csv,
// GameClient/LivingWorld.cpp); Glo012F7048 was only a pin.
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
#define Glo012F7048 ( *(Glo012F7048Type **)&g_rva012F7048LivingWorld )

class GameWindowTransitionsHandler
{
public:
	void setGroup(AsciiString name);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001422c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?setGroup@GameWindowTransitionsHandler@@QAEXVAsciiString@@@Z=?j_0001422c@@YAXXZ")
};
extern GameWindowTransitionsHandler *TheTransitionHandler;

extern "C" void __identifier("?isFinished@GameWindowTransitionsHandler@@QAE_NXZ")() throw(...);
class TransitionHandler
{
public:
	__forceinline bool isFinished()
	{
		union { void (*symbol)(); bool (TransitionHandler::*member)(); } call;
		call.symbol = &__identifier("?isFinished@GameWindowTransitionsHandler@@QAE_NXZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00042e6f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class Rva004893D0ByteClear
{
public:
	void clear();
};

extern "C" void __identifier("?_bfme_setEngineVisibility@Mouse@@QAEX_N@Z")() throw(...);
class BfmeZ1100
{
public:
	__forceinline void bfmeEnd1100(Int visible)
	{
		union { void (*symbol)(); void (BfmeZ1100::*member)(Int); } call;
		call.symbol = &__identifier("?_bfme_setEngineVisibility@Mouse@@QAEX_N@Z");
		(this->*call.member)(visible);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003d578@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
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
	virtual void setCursor(Int cursor);
};

// Retail's singleton at 0x012F4C5C is EA's Mouse *TheMouse (defined once in
// GameEngine/Source/GameClient/Input/Mouse.cpp), so the extern must be spelled
// Mouse * to mangle to ?TheMouse@@3PAVMouse@@A.  The local BfmeZ1100 above is
// only the view of the non-virtual bfmeEnd1100 called below, so the cast stays
// at that call site (setCursor/setCursorTooltip are virtual on Mouse).
class Mouse;
extern Mouse *TheMouse;

class Mouse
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
	virtual void setCursor(Int cursor);
	void setCursorTooltip(UnicodeString tooltip, Int delay, const RGBColor *color, float width);
};

// ?fade005651F0@@YAIM_N@Z
unsigned fade005651F0(float, Bool firstCall)
{
	unsigned result = 1;

	if (firstCall)
	{
		if (TheRecorder->getMode() == RECORDERMODETYPE_RECORD)
			TheRecorder->stopRecording();
		((BfmeGameLogicPause *)TheGameLogic)->clearGameData(false, false);
		TheTransitionHandler->setGroup(AsciiString("FadeScreenRegionToMapBlack"));
		((Rva004893D0ByteClear *)TheTransitionHandler)->clear();
		Glo012F7048->setEnabled(true);
		Glo012F7048->setMode(3, false);
	}
	else if (((TransitionHandler *)TheTransitionHandler)->isFinished())
	{
		result = 3;
		TheMouse->setCursor(1);
		((BfmeZ1100 *)TheMouse)->bfmeEnd1100(1);
		TheMouse->setCursorTooltip(
			UnicodeString::TheEmptyString, -1, 0, 1.0f);
		Glo012F7048->setMode(1, false);
	}

	return result;
}
