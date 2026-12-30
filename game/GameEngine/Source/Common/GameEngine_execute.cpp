// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/iniexception /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include

#include <string.h>
#include "Common/INIException.h"

typedef unsigned char Bool;
#include "../../Include/Common/ScalarTypes/UnsignedInt.h"
typedef void *HANDLE;

// SubsystemInterface owns this one-pointer string at this+0x04. Retail's
// constructor at 0x009A1A30 clears it and its destructor at 0x009A1A40
// destroys it.
struct AsciiStringLayout
{
	void *m_data;
};

enum RecorderModeType
{
	RECORDER_MODE_RECORD = 0
};

extern "C" UnsignedInt __stdcall bfme_timeGetTime(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(UnsignedInt milliseconds);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Recorder.h
class RecorderClass
{
public:
	RecorderModeType getMode(void);
	bool isMultiplayer(void);
	void cleanUpReplayFile(void);
};

// Retail 0x012EF18C is the watchdog: update 0x0010B6F0, stop 0x0010BBB0.
class Watchdog
{
public:
	void update(void);
	void stop(void);
};

extern Watchdog *Watchdog0040F780;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine
{
public:
	bool isTimeFast(void);
};

class TacticalView
{
public:
	virtual void slot00(void); virtual void slot01(void); virtual void slot02(void);
	virtual void slot03(void); virtual void slot04(void); virtual void slot05(void);
	virtual void slot06(void); virtual void slot07(void); virtual void slot08(void);
	virtual void setFrame(UnsignedInt frame); virtual void slot10(void); virtual void slot11(void);
	virtual void slot12(void); virtual void slot13(void); virtual void slot14(void);
	virtual void slot15(void); virtual void slot16(void); virtual void slot17(void);
	virtual void slot18(void); virtual void slot19(void); virtual void slot20(void);
	virtual void slot21(void); virtual void slot22(void); virtual void slot23(void);
	virtual void slot24(void); virtual void slot25(void); virtual void slot26(void);
	virtual void slot27(void); virtual void slot28(void); virtual void slot29(void);
	virtual void slot30(void); virtual void slot31(void); virtual void slot32(void);
	virtual void slot33(void); virtual void slot34(void); virtual void slot35(void);
	virtual void slot36(void); virtual void slot37(void); virtual void slot38(void);
	virtual void slot39(void); virtual void slot40(void); virtual void slot41(void);
	virtual void slot42(void); virtual void slot43(void); virtual void slot44(void);
	virtual void slot45(void); virtual void slot46(void); virtual void slot47(void);
	virtual void slot48(void); virtual void slot49(void); virtual void slot50(void);
	virtual void slot51(void); virtual void slot52(void); virtual void slot53(void);
	virtual int getTimeMultiplier(void);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetworkInterface.h
class NetworkInterface
{
public:
	virtual void slot00(void); virtual void slot01(void); virtual void slot02(void);
	virtual void slot03(void); virtual void slot04(void); virtual void slot05(void);
	virtual void slot06(void); virtual void slot07(void); virtual void slot08(void);
	virtual void slot09(void); virtual void slot10(void); virtual void slot11(void);
	virtual void slot12(void); virtual void slot13(void); virtual void slot14(void);
	virtual void slot15(void);
	virtual int PeekFrameReady(void);
	virtual int getFrameHeadroom(void);
	virtual void slot18(void); virtual void slot19(void); virtual void slot20(void);
	virtual void slot21(void); virtual void slot22(void); virtual void slot23(void);
	virtual void slot24(void); virtual void slot25(void); virtual void slot26(void);
	virtual void slot27(void); virtual void slot28(void); virtual void slot29(void);
	virtual void slot30(void); virtual void slot31(void); virtual void slot32(void);
	virtual void slot33(void); virtual void slot34(void);
	virtual bool isPacketRouter(void);
	virtual void slot36(void);
	virtual int getNumPlayers(void);
};

extern NetworkInterface *TheNetwork;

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
	// Retail +0x68 -> ILT 0x0041D723 -> 0x008318C0. This is a pure load of
	// the UnsignedInt at object +0x0C, paired with setFrame at vtable +0x24.
	virtual UnsignedInt getFrame(void);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GlobalLanguage.h
class GlobalLanguage
{
public:
	void onGameEngineExit(void);
};

class CrashMessage
{
public:
	virtual void slot00(void); virtual void slot01(void); virtual void slot02(void);
	virtual void slot03(void); virtual void slot04(void); virtual void slot05(void);
	virtual void slot06(void); virtual void slot07(void); virtual void slot08(void);
	virtual void slot09(void); virtual void slot10(void); virtual void slot11(void);
	virtual void slot12(void); virtual void slot13(void);
	virtual CrashMessage *setText(const char *text);
	virtual void slot15(void); virtual void slot16(void); virtual void slot17(void);
	virtual void slot18(void);
	virtual void show(bool visible);
};

class DebugManager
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
	virtual void beginReport(void);
	virtual void slot25(void); virtual void slot26(void);
	virtual CrashMessage *getCrashMessage(void *a, void *b);
};

void _bfme_debugRecordCallsite(int kind);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameEngine.h
class GameEngine
{
public:
	virtual void slot00(void); virtual void slot01(void); virtual void slot02(void);
	virtual void slot03(void); virtual void slot04(void);
	virtual void update(void);
	virtual void execute(void);

private:
	AsciiStringLayout m_name;       // 0x04, inherited SubsystemInterface::m_name
	int m_maxFPS;                    // 0x08
	Bool m_quitting;                // 0x0C
	Bool m_isActive;                // 0x0D
	char m_alignment0E[2];
	int m_childProcessCount;        // 0x10
	HANDLE m_childProcesses[7];     // 0x14..0x2F
	int m_clientFramePeriod;         // 0x30
};

struct GlobalDataLayout
{
	char gap00[0x1E];
	bool useFpsLimit;
	char gap1F[0xC59 - 0x1F];
	bool fastMode;
};

class GlobalData;
class BfmeDebugManager;

extern RecorderClass *TheRecorder;
extern ScriptEngine *TheScriptEngine;
// Retail defines this global in game/GameEngine/Source/GameClient/View.cpp as
// `View *TheTacticalView` (?TheTacticalView@@3PAVView@@A). This TU only needs a
// vtable call through it, so it keeps its own TU-local TacticalView shape and
// casts at the use site.
class View;
extern View *TheTacticalView;
extern GameClient *TheGameClient;
extern GlobalData *TheWritableGlobalData;
// Retail 0x01336E5C: use the existing data owner; retain the local pointee view.
extern void *g_Rva00F36E5C;

extern int *g_Va012A7244;
int BfmeSavedClientFrame = 0;
// The ledger records these two as int g_Va012ED510 and g_Va012ED514
// (W3DDisplayGatherNetworkStats prints them). execute() does unsigned
// arithmetic on the same storage, so it names the recorded symbols exactly.
extern "C" UnsignedInt __identifier("?g_Va012ED510@@3HA");
extern "C" UnsignedInt __identifier("?g_Va012ED514@@3HA");
UnsignedInt g_Va012ED518;
UnsignedInt g_Va012ED51C = 0;	// first frame time; execute() is the only writer
extern bool g_Va012ED520;	// shared with W3DDisplay::gatherNetworkStats
extern bool g_deepCRC;
extern bool g_liteCRC;

// Retail reloads the settings pointer for fastMode after writing LimitFrameRate.
#define TheGlobalData reinterpret_cast<const GlobalDataLayout *>(static_cast<GlobalData *const volatile &>(TheWritableGlobalData))
#define TheDebugManager ((DebugManager *)reinterpret_cast<BfmeDebugManager *>(g_Rva00F36E5C))

extern GlobalLanguage *TheGlobalLanguageData;
extern float g_Va012A72A4;
UnsignedInt g_Va012ED50C;

#define TheWatchdog Watchdog0040F780
#define LogicTimeScale g_Va012A72A4
#define SleepTimeTotal g_Va012ED50C
#define LimitFrameRate g_Va012ED520

#define LogicFrameAdjustment (*g_Va012A7244)
#define SavedClientFrame BfmeSavedClientFrame
#define SleepTimeRemaining __identifier("?g_Va012ED510@@3HA")
#define FrameElapsedTime __identifier("?g_Va012ED514@@3HA")
#define PreviousFrameTime g_Va012ED518
#define InitialFrameTime g_Va012ED51C
#define DisablePacingA g_deepCRC
#define DisablePacingB g_liteCRC

#define REPORT_CRASH(reason) do { \
	_bfme_debugRecordCallsite(1); \
	DebugManager *manager = TheDebugManager; \
	manager->beginReport(); \
	manager = TheDebugManager; \
	CrashMessage *message = manager->getCrashMessage(0, 0); \
	message->setText(reason)->show(true); \
} while (0)

// ?execute@GameEngine@@UAEXXZ
// Retail 0x0006BBE0, 959 bytes. The parent row covers the 94 bytes up to the
// INIException handler; the handlers and the 614 bytes that resume at
// 0x0006BD39 after them bind through their object labels.
void GameEngine::execute(void)
{
	GameEngine *self = this;
	if (InitialFrameTime == 0)
		InitialFrameTime = bfme_timeGetTime();
	float oldScale = LogicTimeScale;
	while (!self->m_quitting)
	{
		try
		{
			self->update();
		}
		catch (INIException &e)
		{
			char *failure = e.mFailureMessage;
			if (failure)
			{
				_bfme_debugRecordCallsite(1);
				DebugManager *manager = TheDebugManager;
				manager->beginReport();
				manager = TheDebugManager;
				CrashMessage *message = manager->getCrashMessage(0, 0);
				message->setText("\n\n")->setText(e.mFailureMessage)->show(true);
			}
			else
				REPORT_CRASH("\n\nUncaught INI exception in GameEngine::update");
		}
		catch (...)
		{
			try
			{
				RecorderClass *recorder = TheRecorder;
				if (recorder && recorder->getMode() == RECORDER_MODE_RECORD && TheRecorder->isMultiplayer())
					TheRecorder->cleanUpReplayFile();
			}
			catch (...)
			{
			}
			REPORT_CRASH("Uncaught Exception in GameEngine::update");
		}

		TacticalView *view = (TacticalView *)TheTacticalView;
		LimitFrameRate = false;
		const bool normalSpeed = view->getTimeMultiplier() <= 1 && !TheScriptEngine->isTimeFast();
		if (normalSpeed)
			LimitFrameRate = TheGlobalData->useFpsLimit;
		if (TheGlobalData->fastMode)
			LimitFrameRate = false;

		oldScale = LogicTimeScale;
		NetworkInterface *network = TheNetwork;
		if (!network)
			goto force_normal_speed;
		if (DisablePacingA)
			goto force_normal_speed;
		if (DisablePacingB)
			goto force_normal_speed;
		if (self->m_clientFramePeriod != 1)
			goto pacing_done;

		LogicTimeScale = 1.0f;
		if (network->getNumPlayers() == 1)
		{
	force_normal_speed:
			LogicTimeScale = 1.0f;
			goto frame_pacing_ready;
		}

		float desired;
		if (TheNetwork->isPacketRouter())
		{
			network = TheNetwork;
			LimitFrameRate = true;
			int headroom = network->getFrameHeadroom();
			if (headroom > 10)
				headroom = 10;
			if (headroom <= 5)
				goto pacing_done;
			desired = (10.0f - (float)headroom) * 0.1f + 0.5f;
			LogicTimeScale = (desired + oldScale) * 0.5f;
		}
		else
		{
			network = TheNetwork;
			desired = (float)network->PeekFrameReady() * 0.1f + 0.7f;
			if (!(desired < 1.0f))
				desired = 1.0f;
			LogicTimeScale = (desired + oldScale) * 0.5f;
		}

	pacing_done:
		if (LogicTimeScale != 1.0f)
			LimitFrameRate = true;

	frame_pacing_ready:
		if ((UnsignedInt)SavedClientFrame + 6 > TheGameClient->getFrame())
			LimitFrameRate = false;
		else if (LimitFrameRate)
		{
			UnsignedInt now = bfme_timeGetTime();
			int limit = (int)(1000.0f / ((float)self->m_maxFPS * LogicTimeScale) + (float)LogicFrameAdjustment);
			UnsignedInt elapsed = now - PreviousFrameTime;
			FrameElapsedTime = elapsed;
			UnsignedInt remaining;
			if (elapsed >= (UnsignedInt)limit)
				remaining = 0;
			else
				remaining = (UnsignedInt)limit - elapsed;
			UnsignedInt total = SleepTimeTotal + remaining;
			SleepTimeRemaining = remaining;
			SleepTimeTotal = total;
			while (elapsed < (UnsignedInt)limit)
			{
				Sleep(0);
				now = bfme_timeGetTime();
				elapsed = now - PreviousFrameTime;
			}
			PreviousFrameTime = now;
			goto frame_complete;
		}

		{
			UnsignedInt now = bfme_timeGetTime();
			FrameElapsedTime = now - PreviousFrameTime;
			SleepTimeRemaining = 0;
			PreviousFrameTime = now;
		}

	frame_complete:
		if (TheWatchdog)
			TheWatchdog->update();
	}

	if (TheWatchdog)
		TheWatchdog->stop();
	GlobalLanguage *language = TheGlobalLanguageData;
	if (language)
		language->onGameEngineExit();
}
