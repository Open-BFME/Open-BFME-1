// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /O2 /GX /Igame/Libraries/Source/WWVegas/WWLib
// The script-debug-window frame pump, both halves:
//
//   0x00336F20  isTimeFrozenDebug          is the LOGIC frame held
//   0x00336F50  _bfme_isClientFrameFrozen  is the CLIENT frame held
//   0x00336F80  notifyCameraChange         poke the window when the camera moves
//   0x00339B10  _bfme_updateLogicDebugFrame
//   0x00339B90  _bfme_updateClientDebugFrame
//
// One switch drives all four: m_useLogicDebugFrame at ScriptEngine+0x17638
// decides which of the two frames the debug window is stepping. The logic half
// runs when it is set and the client half when it is clear, and each asks the
// same two exports of the same DLL -- SetFrameNumber with its own frame counter,
// then CanAppContinue into its own flag. The two frozen-tests are the same
// predicate read back, one per flag, and they were in the same file already
// while the two pumps that set those flags were in two.
//
// The frame counters are the only real asymmetry: the client half takes it from
// TheGameClient through vtable slot 26, the logic half reads TheGameLogic+0x3C
// directly.

#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine
{
public:
	bool isTimeFrozenDebug(void);
	bool _bfme_isClientFrameFrozen(void);
	void _bfme_updateClientDebugFrame(void);
	void _bfme_updateLogicDebugFrame(void);
	void notifyCameraChange(void);
	void Rva0033E880();
	void AppendDebugMessage(const AsciiString &text, bool forcePause);

private:
	char m_unknown00[0x17638];
	bool m_useLogicDebugFrame;
};

typedef int (__stdcall *FarProc)(void);
typedef int (__stdcall *FARPROC)();
extern "C" __declspec(dllimport) FarProc __stdcall GetProcAddress(
	void *module, const char *name);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameClient.h
class GameClient
{
public:
	virtual void slot00(void); virtual void slot01(void); virtual void slot02(void);
	virtual void slot03(void); virtual void slot04(void); virtual void slot05(void);
	virtual void slot06(void); virtual void slot07(void); virtual void slot08(void);
	virtual void slot09(void); virtual void slot10(void); virtual void slot11(void);
	virtual void slot12(void); virtual void slot13(void); virtual void slot14(void);
	virtual void slot15(void); virtual void slot16(void); virtual void slot17(void);
	virtual void slot18(void); virtual void slot19(void); virtual void slot20(void);
	virtual void slot21(void); virtual void slot22(void); virtual void slot23(void);
	virtual void slot24(void); virtual void slot25(void);
	virtual unsigned int getFrame(void);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	char m_unknown00[0x3C];
	unsigned int m_frame;
};

void _bfme_updateDebugWindowInputs(void);

// The subsystems the debug window is handed each frame, under their pinned
// extern spellings.
class AudioManager;
class GlobalData;
class NameKeyGenerator;
class View;
class TerrainLogic;
class SidesList;

extern ScriptEngine *TheScriptEngine;
extern AudioManager *TheAudio;
extern GlobalData *TheWritableGlobalData;
extern NameKeyGenerator *TheNameKeyGenerator;
extern View *TheTacticalView;
extern TerrainLogic *TheTerrainLogic;
// 0x012EF1D8 is EA's `ThingFactory *TheThingFactory` (name from
// ?findByTemplateID@ThingFactory@@QAEPBVThingTemplate@@, class declared in
// common/System/game_engine_subsystems.h); only its address is forwarded here,
// as the tenth argument of SetTheSidesList.
class ThingFactory;
extern ThingFactory *TheThingFactory;
extern SidesList *TheSidesList;
extern void *TheScriptDebugWindowDLL;
extern GameClient *TheGameClient;
extern GameLogic *TheGameLogic;

// Retail keeps the two CanAppContinue flags as adjacent single bytes: the
// frozen predicates above read [0x012F075C] (client) and [0x012F075D] (logic)
// next to TheScriptDebugWindowDLL at [0x012F0758], and the two update pumps in
// this same unit write them, so this is their owner.
extern bool g_012F075C;
extern bool g_012F075D;
bool g_012F075C = false;
bool g_012F075D = false;
#define ClientCanAppContinue g_012F075C
#define LogicCanAppContinue g_012F075D

bool ScriptEngine::isTimeFrozenDebug(void)
{
	if (m_useLogicDebugFrame && TheScriptDebugWindowDLL)
		return !LogicCanAppContinue;
	return false;
}

bool ScriptEngine::_bfme_isClientFrameFrozen(void)
{
	if (!m_useLogicDebugFrame && TheScriptDebugWindowDLL)
		return !ClientCanAppContinue;
	return false;
}

void ScriptEngine::notifyCameraChange(void)
{
	typedef void (*funcptr)(void);

	if (TheScriptDebugWindowDLL)
	{
		FARPROC proc = GetProcAddress(TheScriptDebugWindowDLL, "NotifyCameraChange");
		if (proc)
			((funcptr)proc)();
	}
}

void _bfme_updateDebugWindowInputs(void)
{
	if (!TheScriptDebugWindowDLL)
		return;

	typedef void (__cdecl *SetTheSidesListProc)(
		void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
	FarProc proc = GetProcAddress(TheScriptDebugWindowDLL, "SetTheSidesList");
	if (proc)
	{
		((SetTheSidesListProc)proc)(
			TheSidesList,
			TheScriptEngine,
			TheAudio,
			TheWritableGlobalData,
			TheNameKeyGenerator,
			0,
			0,
			TheTacticalView,
			TheTerrainLogic,
			TheThingFactory,
			TheGameLogic);
	}
}

void ScriptEngine::_bfme_updateLogicDebugFrame(void)
{
	if (!m_useLogicDebugFrame)
		return;

	void *module = TheScriptDebugWindowDLL;
	if (module)
	{
		_bfme_updateDebugWindowInputs();
		module = TheScriptDebugWindowDLL;
		typedef void (__cdecl *SetFrameNumberProc)(unsigned int frame);
		FarProc proc = GetProcAddress(module, "SetFrameNumber");
		if (proc)
			((SetFrameNumberProc)proc)(TheGameLogic->m_frame);

		module = TheScriptDebugWindowDLL;
		if (module)
		{
			typedef bool (__cdecl *CanAppContinueProc)(void);
			proc = GetProcAddress(module, "CanAppContinue");
			if (proc)
			{
				LogicCanAppContinue = ((CanAppContinueProc)proc)();
				return;
			}
			return;
		}
	}

	LogicCanAppContinue = true;
}

void ScriptEngine::_bfme_updateClientDebugFrame(void)
{
	if (m_useLogicDebugFrame)
		return;

	if (TheScriptDebugWindowDLL)
	{
		_bfme_updateDebugWindowInputs();
		typedef void (__cdecl *SetFrameNumberProc)(unsigned int frame);
		FarProc proc = GetProcAddress(TheScriptDebugWindowDLL, "SetFrameNumber");
		if (proc)
		{
			unsigned int frame = TheGameClient->getFrame();
			((SetFrameNumberProc)proc)(frame);
		}

		if (TheScriptDebugWindowDLL)
		{
			typedef bool (__cdecl *CanAppContinueProc)(void);
			FarProc continueProc = GetProcAddress(TheScriptDebugWindowDLL, "CanAppContinue");
			if (continueProc)
			{
				ClientCanAppContinue = ((CanAppContinueProc)continueProc)();
				return;
			}
			return;
		}
	}

	ClientCanAppContinue = true;
}

// Retail 0x003372D0 publishes the logic frame without the ScriptEngine mode gate.
void __cdecl rva003372d0PublishFrame(void)
{
	if (TheScriptDebugWindowDLL)
	{
		_bfme_updateDebugWindowInputs();
		typedef void (__cdecl *SetFrameNumberProc)(unsigned int frame);
		FarProc proc = GetProcAddress(TheScriptDebugWindowDLL, "SetFrameNumber");
		if (proc)
			((SetFrameNumberProc)proc)(TheGameLogic->m_frame);
	}
}

// Retail 0x00337280 publishes the client frame through its frame-query slot.
void __cdecl rva00337280PublishClientFrame(void)
{
	if (TheScriptDebugWindowDLL)
	{
		_bfme_updateDebugWindowInputs();
		typedef void (__cdecl *SetFrameNumberProc)(unsigned int frame);
		FarProc proc = GetProcAddress(TheScriptDebugWindowDLL, "SetFrameNumber");
		if (proc)
		{
			unsigned int frame = TheGameClient->getFrame();
			((SetFrameNumberProc)proc)(frame);
		}
	}
}

void ScriptEngine::Rva0033E880()
{
	bool forcePause = isTimeFrozenDebug() || _bfme_isClientFrameFrozen();
	m_useLogicDebugFrame = !m_useLogicDebugFrame;
	if (m_useLogicDebugFrame)
		AppendDebugMessage(AsciiString("Stepping logic frames."), forcePause);
	else
		AppendDebugMessage(AsciiString("Stepping client frames."), forcePause);
}

// ScriptEngineSequentialScripts.cpp names vector::erase by its address.
class Bfme5CtorA0;
class MatchedBodyView {};
extern "C" void __identifier( "?erase@?$vector@PAVBfme5CtorA0@@V?$allocator@PAVBfme5CtorA0@@@_STL@@@_STL@@QAEPAPAVBfme5CtorA0@@PAPAV3@@Z" )() throw( ... );

class Rva00339D10Vector
{
public:
	Bfme5CtorA0 **rva00339D10( Bfme5CtorA0 **position );
};

// ?rva00339D10@Rva00339D10Vector@@QAEPAPAVBfme5CtorA0@@PAPAV2@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
Bfme5CtorA0 **Rva00339D10Vector::rva00339D10( Bfme5CtorA0 **position )
{
	union { void ( *symbol )(); Bfme5CtorA0 **( MatchedBodyView::*member )( Bfme5CtorA0 ** ); } call;
	call.symbol = &__identifier( "?erase@?$vector@PAVBfme5CtorA0@@V?$allocator@PAVBfme5CtorA0@@@_STL@@@_STL@@QAEPAPAVBfme5CtorA0@@PAPAV3@@Z" );
	return ( ( ( MatchedBodyView * )( void * )this )->*call.member )( position );
}
