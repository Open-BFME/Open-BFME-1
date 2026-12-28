// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /O2 /GX

typedef void *HANDLE;
#include "../../Include/Common/ScalarTypes/Source/EngineBool.h"

struct AsciiStringLayout
{
	void *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetworkInterface.h
class NetworkInterface
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void liteupdate(int phase) = 0;
	virtual void update(int phase) = 0;
	virtual void slot11(void) = 0;
	virtual void slot12(void) = 0;
	virtual void slot13(void) = 0;
	virtual void slot14(void) = 0;
	virtual int IsFrameReady(void) = 0;
	virtual int PeekFrameReady(void) = 0;
	virtual void slot17(void) = 0;
	virtual void slot18(void) = 0;
	virtual void slot19(void) = 0;
	virtual void slot20(void) = 0;
	virtual void slot21(void) = 0;
	virtual void slot22(void) = 0;
	virtual void slot23(void) = 0;
	virtual void slot24(void) = 0;
	virtual void slot25(void) = 0;
	virtual void slot26(void) = 0;
	virtual void slot27(void) = 0;
	virtual void slot28(void) = 0;
	virtual void slot29(void) = 0;
	virtual void slot30(void) = 0;
	virtual void slot31(void) = 0;
	virtual void slot32(void) = 0;
	virtual void slot33(void) = 0;
	virtual void slot34(void) = 0;
	virtual bool isPacketRouter(void) = 0;
	virtual void slot36(void) = 0;
	virtual void slot37(void) = 0;
	virtual void slot38(void) = 0;
	virtual void slot39(void) = 0;
	virtual void slot40(void) = 0;
	virtual void beginUpdate(void) = 0;
	virtual void endUpdate(void) = 0;
};

extern NetworkInterface *TheNetwork;
// LogicTimeScale is the retail float at 0x012A72A4; it is spelled with its
// address (dir32 baseline row `?g_012A72A4@@3MA`) because no ledger identity
// owns the datum yet.
float g_Va012A72A4 = 1.0f;
#define LogicTimeScale g_Va012A72A4
#define One 1.0f

class BfmeGameLogicPause
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void update(int phase) = 0;
	bool isGamePaused(void);

	char m_gap04[0x108];
	int m_gameMode;
};

// Retail's game-logic singleton (GameLogic *TheGameLogic, defined once in
// GameLogic.cpp).  This TU reads it through its own BfmeGameLogicPause view.
class GameLogic;
extern GameLogic *TheGameLogic;
static inline BfmeGameLogicPause *localTheGameLogic(void) { return (BfmeGameLogicPause *)TheGameLogic; }

class GameClient;
extern GameClient *TheGameClient;
#define TheGameClient ((unsigned char *)TheGameClient)

extern "C" void __identifier("?HandleBuddyResponses@@YAXXZ")();

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameEngine.h
class GameEngine
{
public:
	virtual void _bfme_updateNetworkAndLogic(int phase);
	virtual void _bfme_updateClientSubsystems(void);

private:
	bool _bfme_shouldSkipClientFrame(void);
	void _bfme_updateClientFrameRatio(void);

	AsciiStringLayout m_name;       // 0x04, inherited SubsystemInterface::m_name
	int m_maxFPS;                   // 0x08
	EngineBool m_quitting;          // 0x0C
	EngineBool m_isActive;          // 0x0D
	char m_alignment0E[2];
	int m_childProcessCount;        // 0x10
	HANDLE m_childProcesses[7];     // 0x14..0x2F
	int m_clientFramePeriod;
	int m_clientFrameCounter;
	float m_clientFrameRatio;
	char m_gap3C[4];
	float m_clientFrameLimit;
};

class ClientSubsystem
{
public:
	virtual void slot00(void);
	virtual void slot01(void);
	virtual void slot02(void);
	virtual void slot03(void);
	virtual void slot04(void);
	virtual void update(void);
};

struct ClientSubsystemVtable
{
	void *m_slots00[5];
	void (__fastcall *update)(ClientSubsystem *subsystem, ClientSubsystemVtable *vtable);
};

struct ClientSubsystemVtableEax
{
	void *m_slots00[5];
	void (__fastcall *update)(ClientSubsystem *subsystem);
};

struct NetworkDispatchVtable
{
	void *m_slots00[9];
	void (__fastcall *liteupdate)(NetworkInterface *network, NetworkDispatchVtable *vtable, int phase);
};

class ClientFrameSubsystem
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void update(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void setFrame(unsigned int frame) = 0;
	virtual void slot10(void) = 0;
	virtual void slot11(void) = 0;
	virtual void slot12(void) = 0;
	virtual void slot13(void) = 0;
	virtual void slot14(void) = 0;
	virtual void slot15(void) = 0;
	virtual void slot16(void) = 0;
	virtual void slot17(void) = 0;
	virtual void slot18(void) = 0;
	virtual void slot19(void) = 0;
	virtual void slot20(void) = 0;
	virtual void slot21(void) = 0;
	virtual void slot22(void) = 0;
	virtual void slot23(void) = 0;
	virtual void slot24(void) = 0;
	virtual void slot25(void) = 0;
	virtual unsigned int getFrame(void) = 0;

	char m_gap04[0xc0];
	bool m_advanceFrame;
};

class RadarSubsystem
{
public:
	char m_gap00[4];
	ClientSubsystem m_update;
};

class GameLogic
{
public:
	bool rva0038D100(void);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MessageStream.h
class MessageStream
{
public:
	void propagateMessages(void);
};

class BFMEDesyncCheck
{
public:
	BFMEDesyncCheck();
	~BFMEDesyncCheck() { writeReportIfMismatched(); }
	void writeReportIfMismatched(void);
};

class BfmeInGameUI_setInputEnabled
{
public:
	void setEngineInputEnabled(bool enabled);
};

class Mouse
{
public:
	void _bfme_setEngineVisibility(bool visible);
};

unsigned int updateTimedOperations(void);

#define GameClientSubsystem reinterpret_cast<ClientFrameSubsystem *>(TheGameClient)
class WindowManager;
// Retail 0x012F19E8 is ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A
// (data_rows.csv, GUI/WindowManager.cpp); g_theWindowManager was only a pin.
extern WindowManager *g_rva012F19E8WindowManager;
#define g_theWindowManager g_rva012F19E8WindowManager
#define WindowManagerSubsystem ((ClientSubsystem *)g_theWindowManager)
class Radar;
extern Radar *TheRadar;
#define Radar ((RadarSubsystem *)TheRadar)
extern MessageStream *TheMessageStream;
#define MessageStreamSubsystem TheMessageStream
class Keyboard;
extern Keyboard *TheKeyboard;
#define InputLockSubsystem ((ClientSubsystem *)TheKeyboard)
class InGameUI;
extern InGameUI *TheInGameUI;
#define InGameUISubsystem ((BfmeInGameUI_setInputEnabled *)TheInGameUI)
extern Mouse *TheMouse;
#define MouseSubsystem TheMouse
class AudioManager;
extern AudioManager *TheAudio;
class CDManagerInterface;
extern CDManagerInterface *TheCDManager;
#define AuxiliarySubsystem ((ClientSubsystem *)TheCDManager)
extern int *g_Va012A7244;
// retail 0x012A7244 points at the int before it, which starts at 10
int g_Va012A7240 = 10;
extern "C" int *__identifier("?g_Va012A7244@@3PAHA") = &g_Va012A7240;
extern int BfmeSavedClientFrame;
int BfmeSkippedClientFrames = 0;
#define SavedClientFrame BfmeSavedClientFrame
#define SkippedClientFrames BfmeSkippedClientFrames
int TimedOperationInputLocked = 0;

// The ratio helper is defined with its caller in GameEngineUpdate.cpp.

bool GameEngine::_bfme_shouldSkipClientFrame(void)
{
	NetworkInterface *network = TheNetwork;
	if (network != 0)
	{
		if (!(LogicTimeScale < One))
		{
			if (m_clientFramePeriod != 1)
			{
				if (m_clientFramePeriod > m_clientFrameCounter)
				{
					if (network->PeekFrameReady() > 1)
						return true;

					++m_clientFrameCounter;
					if ((float)m_clientFrameCounter > m_clientFrameLimit)
						m_clientFrameLimit = (float)m_clientFrameCounter;
					return false;
				}
				else if (network->PeekFrameReady() > 3)
				{
					if ((float)m_clientFramePeriod < m_clientFrameLimit)
						m_clientFrameLimit = (float)m_clientFramePeriod;
					return true;
				}
			}
		}
	}

	return false;
}

void GameEngine::_bfme_updateNetworkAndLogic(int phase)
{
	BfmeGameLogicPause *logic = localTheGameLogic();
	bool ready = true;
	if (phase == 1)
	{
		ready = !logic->isGamePaused();
		if (TheNetwork != 0)
		{
			if (TheNetwork->IsFrameReady() > 0)
			{
				TheNetwork->beginUpdate();
				TheNetwork->update(phase);
				TheNetwork->endUpdate();
				ready = true;
				if (!TheNetwork->isPacketRouter())
					TheNetwork->PeekFrameReady();
			}
			else
			{
				ready = false;
			}
		}

		logic = localTheGameLogic();
		if (logic != 0 && logic->m_gameMode == 5)
		{
			__identifier("?HandleBuddyResponses@@YAXXZ")();
			logic = localTheGameLogic();
		}

	}

	if (ready)
		logic->update(phase);
	else
		TheGameClient[0xc4] = 0;
}

void GameEngine::_bfme_updateClientSubsystems(void)
{
	TheGameLogic->rva0038D100();

	if (GameClientSubsystem->m_advanceFrame)
	{
		GameClientSubsystem->setFrame(GameClientSubsystem->getFrame() + 1);
	}

	WindowManagerSubsystem->update();
	if (*g_Va012A7244 == 0 &&_bfme_shouldSkipClientFrame())
	{
		int skippedClientFrames = SkippedClientFrames;
		ClientFrameSubsystem *client = GameClientSubsystem;
		SkippedClientFrames = skippedClientFrames + 1;
		SavedClientFrame = client->getFrame();
		return;
	}

	BFMEDesyncCheck desyncCheck;
	Radar->m_update.update();
	GameClientSubsystem->update();
	MessageStreamSubsystem->propagateMessages();

	unsigned int timedOps = updateTimedOperations();
	int inputLocked = timedOps & 1;
	if (inputLocked)
		InputLockSubsystem->update();

	if (inputLocked != TimedOperationInputLocked)
	{
		if (inputLocked)
		{
			InGameUISubsystem->setEngineInputEnabled(false);
			MouseSubsystem->_bfme_setEngineVisibility(false);
		}
		else
		{
			InGameUISubsystem->setEngineInputEnabled(true);
			if ((timedOps & 4) == 0)
				MouseSubsystem->_bfme_setEngineVisibility(true);
		}
	}

	ClientSubsystem *audio = (ClientSubsystem *)TheAudio;
	ClientSubsystemVtable *audioVtable = *(ClientSubsystemVtable **)audio;
	TimedOperationInputLocked = inputLocked;
	audioVtable->update(audio, audioVtable);
	ClientSubsystem *auxiliary = AuxiliarySubsystem;
	ClientSubsystemVtableEax *auxiliaryVtable = *(ClientSubsystemVtableEax **)auxiliary;
	auxiliaryVtable->update(auxiliary);
	if (TheNetwork != 0)
	{
		NetworkInterface *network = TheNetwork;
		NetworkDispatchVtable *networkVtable = *(NetworkDispatchVtable **)network;
		networkVtable->liteupdate(network, networkVtable, 0);
	}
}
