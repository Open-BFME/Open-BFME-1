// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/asciistring_downloadmanager
// Open-BFME5: convert the BFME quick-match shutdown callback to clean C++.

#include "../../../../../Include/Common/ScalarTypes.h"

class GameWindow;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/WindowLayout.h
class WindowLayout
{
public:
	void WOLQuickMatchMenuShutdown(void *userData);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/PeerDefsImplementation.h
class GameSpyInfo
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot0A(); virtual void slot0B();
	virtual void slot0C(); virtual void slot0D(); virtual void slot0E(); virtual void slot0F();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13();
	virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
	virtual void slot18(); virtual void slot19(); virtual void slot1A(); virtual void slot1B();
	virtual void slot1C(); virtual void slot1D(); virtual void slot1E(); virtual void slot1F();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot2A(); virtual void slot2B();
	virtual void slot2C(); virtual void slot2D(); virtual void slot2E(); virtual void slot2F();
	virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33();
	virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
	virtual void slot38(); virtual void slot39();
	virtual void unregisterTextWindow(GameWindow *window);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameEngine.h
class GameEngine
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot0A(); virtual void slot0B();
	virtual void slot0C(); virtual void slot0D();
	virtual Bool getQuitting() const;
};

#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Shell.h
class Shell
{
public:
	void reverseAnimatewindow();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowTransitions.h
class GameWindowTransitionsHandler
{
public:
	void reverse(AsciiString groupName);
};

struct QuickMatchScreen
{
	unsigned char m_padding[0x294];
	GameWindow *m_textWindow;
};

class GameSpyInfoInterface;
extern GameSpyInfoInterface *TheGameSpyInfo;
extern GameEngine *TheGameEngine;
extern "C" QuickMatchScreen *__identifier("?TheQuickMatchLadderPanel@@3PAVBfmeQuickMatchLadderPanel@@A");
#define TheQuickMatchScreen __identifier("?TheQuickMatchLadderPanel@@3PAVBfmeQuickMatchLadderPanel@@A")
class Image;
extern const Image *selectedImage;
extern const Image *unselectedImage;
extern volatile Bool isShuttingDown;
extern Shell *TheShell;
extern GameWindowTransitionsHandler *TheTransitionHandler;

void j_00031e0d(void);
void j_00048e73(void);
void RaiseGSMessageBox(void);

typedef void (__fastcall *QuickMatchSaveFunction)(QuickMatchScreen *);
typedef void (__fastcall *ImmediateShutdownFunction)(WindowLayout *);

// ?WOLQuickMatchMenuShutdown@WindowLayout@@QAEXPAX@Z
void WindowLayout::WOLQuickMatchMenuShutdown(void *userData)
{
	GameWindow *textWindow = TheQuickMatchScreen->m_textWindow;
	reinterpret_cast<GameSpyInfo *>(TheGameSpyInfo)->unregisterTextWindow(textWindow);

	if (!TheGameEngine->getQuitting())
		((QuickMatchSaveFunction)j_00031e0d)(TheQuickMatchScreen);

	TheQuickMatchScreen = 0;
	if (*(Bool *)userData)
	{
		reinterpret_cast<const Image *volatile &>(unselectedImage) = 0;
		reinterpret_cast<const Image *volatile &>(selectedImage) = 0;
		isShuttingDown = true;
		((ImmediateShutdownFunction)j_00048e73)(this);
		return;
	}

	reinterpret_cast<const Image *volatile &>(unselectedImage) = 0;
	reinterpret_cast<const Image *volatile &>(selectedImage) = 0;
	isShuttingDown = true;

	TheShell->reverseAnimatewindow();
	TheTransitionHandler->reverse("WOLQuickMatchMenuFade");

	RaiseGSMessageBox();
}
