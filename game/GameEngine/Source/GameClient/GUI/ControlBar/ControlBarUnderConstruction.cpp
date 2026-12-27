// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// ControlBar::populateUnderConstruction, retail 0x004AF6A0, 627 bytes.
// Zero Hour's body (ControlBarUnderConstruction.cpp) with BFME's additions:
// the twenty command windows are cleared first, the cancel button is
// m_commandWindows[0] rather than a winGetWindowFromId lookup, and the
// overlay pass collects the windows it lit into a vector the object at
// this+0x2f0 consumes. The string literal is Zero Hour's own
// "Command_CancelConstruction".
//
// BFME's ExitInterface reaches getRallyPoint at vtable+0x20, one slot later
// than Zero Hour's declaration order puts it.

#include <vector>

#include "../../../../Include/Common/ScalarTypes.h"




enum { MAX_COMMANDS_PER_SET = 20 };


class CommandButton;

template <class Type>
class StringBase
{
private:
	StringBase(const char *s);
	friend class AsciiString;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:

	AsciiString(const char *s)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(s);
	}

	~AsciiString() { releaseBuffer(); }

protected:

	void releaseBuffer();

private:

	void *m_text;

};

#include "../../../../../Libraries/Include/Lib/Coord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class ExitInterface
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual const Coord3D *getRallyPoint(void) const = 0;	// slot 8, vtable+0x20
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	ExitInterface *getObjectExitInterface(void) const;
};

extern "C" void __identifier("?winHide@GameWindow@@QAEH_N@Z")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindow.h
class GameWindow
{
public:
	__forceinline void bfmeClose(Bool hide)
	{
		union { void (*symbol)(); void (GameWindow::*member)(Bool); } call;
		call.symbol = &__identifier("?winHide@GameWindow@@QAEH_N@Z");
		(this->*call.member)(hide);
	}
	// Retail reaches the status setter only through ILT 0x00033523 -> 0x00478420
	// (?_bfme_winSetStatus@GameWindow@@QAEII@Z, status dword at this+8).  The
	// EA-spelled ?winSetStatus@GameWindow@@QAEII@Z is a different body at 0x00840FC0
	// (status at this+4) that nothing in the image references, so spelling the call
	// the way the shared header does makes retail truth read the wrong home and
	// charge this TU wrong_selected.
	UnsignedInt _bfme_winSetStatus(UnsignedInt status);
	UnsignedInt winClearStatus(UnsignedInt status);
};

extern "C" void __identifier("?winEnable@GameWindow@@QAEH_N@Z")() throw(...);
// The enable/disable call the cancel button takes; named by the pin that
// already stands at its thunk.
class BfmeUnit1013
{
public:
	__forceinline void bfmeStop1013(char enable)
	{
		union { void (*symbol)(); void (BfmeUnit1013::*member)(char); } call;
		call.symbol = &__identifier("?winEnable@GameWindow@@QAEH_N@Z");
		(this->*call.member)(enable);
	}
};

extern "C" void __identifier("?isLocallyControlled@Object@@QBE_NXZ")() throw(...);
// The predicate the object under construction answers, and the one the
// player list answers; both reached through their existing pins.
class BfmeTargetJB
{
public:
	__forceinline Bool bfmeTailJB()
	{
		union { void (*symbol)(); Bool (BfmeTargetJB::*member)(); } call;
		call.symbol = &__identifier("?isLocallyControlled@Object@@QBE_NXZ");
		return (this->*call.member)();
	}
};

class BfmePlayersERH
{
public:
	char bfmeBusyERH(void);
};

extern "C" void __identifier("?isPlayerActive@Player@@QBE_NXZ")() throw(...);
class BfmeMemberRV
{
public:
	__forceinline Bool bfmeAskRV()
	{
		union { void (*symbol)(); Bool (BfmeMemberRV::*member)(); } call;
		call.symbol = &__identifier("?isPlayerActive@Player@@QBE_NXZ");
		return (this->*call.member)();
	}
};

class Player;

class Rva002EE330PlayerList
{
private:
	char m_slice_pad[0x0C];

public:
	Player *m_localPlayer;
};

class PlayerList;
extern PlayerList *ThePlayerList;	// retail [0x012ED748]

// The same object as ThePlayerList; these bodies read it through this view.
static inline Rva002EE330PlayerList *rva002EE330ThePlayers( void )
{
	return (Rva002EE330PlayerList *)ThePlayerList;
}

// The global at 0x012F4B98. Its two entry points here are the already
// matched bodies at 0x0058C040 and 0x005976B0, reached through their
// incremental-link thunks.
class Rva0058C040
{
public:
	void invoke(void);
};

class Rva005976B0
{
public:
	void update(void *object);
};



class AptPalantir;
extern AptPalantir *TheAptPalantir;

// The object ControlBar keeps at +0x2f0, identified only by the body it runs.
class Rva004B19E0
{
public:
	void apply(void *windows);
};

class ControlBar;

extern ControlBar *TheControlBar;

extern "C" void __identifier("?findCommandButton@ControlBar@@QAEPBVCommandButton@@ABVAsciiString@@@Z")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ControlBar.h
class ControlBar
{
protected:
	void updateConstructionTextDisplay(Object *obj);

private:
	__forceinline const CommandButton *findCommandButton(const AsciiString &name)
	{
		union { void (*symbol)(); const CommandButton * (ControlBar::*member)(const AsciiString &); } call;
		call.symbol = &__identifier("?findCommandButton@ControlBar@@QAEPBVCommandButton@@ABVAsciiString@@@Z");
		return (this->*call.member)(name);
	}
	void setPortraitByObject(Object *obj);
public:
	void setControlCommand(GameWindow *window, const CommandButton *commandButton);
private:

protected:
	void populateUnderConstruction(Object *objectUnderConstruction);
	void showRallyPoint(const Coord3D *loc);

	char m_slice_pad[0x100];				// retail this+0x00 .. +0xFF, untouched
	GameWindow *m_commandWindows[MAX_COMMANDS_PER_SET];	// this+0x100
	char m_slice_padA[0x2EC - 0x150];			// this+0x150 .. +0x2EB, untouched

public:
	Int m_bfmeOverlayMode;					// this+0x2EC
	Rva004B19E0 *m_bfmeOverlaySink;				// this+0x2F0

};

// ?populateUnderConstruction@ControlBar@@IAEXPAVObject@@@Z
void ControlBar::populateUnderConstruction(Object *objectUnderConstruction)
{

	// sanity
	if (objectUnderConstruction == 0)
	{
		if (TheAptPalantir)
			((Rva0058C040 *)TheAptPalantir)->invoke();
		return;
	}

	// clear every command window before the cancel button is placed
	for (Int i = 0; i < MAX_COMMANDS_PER_SET; ++i)
	{
		if (m_commandWindows[i])
		{
			m_commandWindows[i]->bfmeClose(true);
			setControlCommand(m_commandWindows[i], 0);
		}
	}

	Bool overlay = (TheControlBar->m_bfmeOverlayMode == 1);

	_STL::vector<GameWindow *> windows;

	Bool underConstruction = ((BfmeTargetJB *)objectUnderConstruction)->bfmeTailJB();
	Bool lit = ((BfmePlayersERH *)rva002EE330ThePlayers())->bfmeBusyERH() || underConstruction;

	// set the cancel construction button
	const CommandButton *commandButton = findCommandButton("Command_CancelConstruction");
	GameWindow *win = m_commandWindows[0];

	if (commandButton && win)
	{
		win->bfmeClose(false);

		if (overlay && lit)
		{
			win->_bfme_winSetStatus(0x4000000);				// WIN_STATUS_USE_OVERLAY_STATES
			windows.push_back(win);
		}
		else
			win->winClearStatus(0x4000000);

		setControlCommand(win, commandButton);

		if (underConstruction)
		{
			((BfmeUnit1013 *)win)->bfmeStop1013(1);
			win->winClearStatus(0x40000000);
		}
		else if (((BfmeMemberRV *)rva002EE330ThePlayers()->m_localPlayer)->bfmeAskRV())
		{
			((BfmeUnit1013 *)win)->bfmeStop1013(0);
			win->winClearStatus(0x40000000);
		}
		else
		{
			((BfmeUnit1013 *)win)->bfmeStop1013(0);
			win->_bfme_winSetStatus(0x40000000);
		}
	}

	// set the text description of what is building
	updateConstructionTextDisplay(objectUnderConstruction);

	// set the portrait for the thing being constructed
	setPortraitByObject(objectUnderConstruction);

	// and show the rally point, if it should have one,
	ExitInterface *exit = objectUnderConstruction->getObjectExitInterface();
	if (exit)
		showRallyPoint(exit->getRallyPoint());

	if (TheAptPalantir)
		((Rva005976B0 *)TheAptPalantir)->update(objectUnderConstruction);

	m_bfmeOverlaySink->apply(&windows);

}  // end populateUnderConstruction
