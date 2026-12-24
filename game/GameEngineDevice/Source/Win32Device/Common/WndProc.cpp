// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/toolchains/vs2003/PROG~FBU/MICR~2RR.NET/Vc7/PlatformSDK/Include
//
// WndProc, retail 0x0005CC20. Zero Hour Main/WinMain.cpp with BFME's changes:
// a debug-manager early out, Unicode/ANSI DefWindowProc selection, the
// watchdog pause on deactivation and an extended close guard.
// Evidence: targets/game/reverse/identity_evidence/0005cc20-wndproc.md
// Zero Hour home is Main/WinMain.cpp; the commit hook accepts no new file in
// game/Main, so the window procedure sits with the other Win32 device sources.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

class IMEManagerInterface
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
	virtual Bool serviceIMEMessage(void *windowsHandle, UnsignedInt message, Int wParam, Int lParam);
	virtual Int result();
};

class GameEngine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void reset();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void setQuitting(Bool quitting);
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void setIsActive(Bool isActive);
};

class AudioManager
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
	virtual void loseFocus();
	virtual void regainFocus();
};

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
	virtual void slot3C();
	virtual void slot40();
	virtual void setMouseLimits();
};

class Win32Mouse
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
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();

	void addWin32Event(UINT msg, WPARAM wParam, LPARAM lParam, DWORD time);
	void lostFocus(Bool state) { m_lostFocus = state; }
	Int getMouseCursor() { return m_currentCursor; }

private:
	char m_unmodelled0004[0x4DA8 - 4];
	Int m_currentCursor;
	char m_unmodelled4DAC[0x5E24 - 0x4DAC];
	Bool m_lostFocus;
};

class GameLogic
{
public:
	Bool isInMultiplayerGame();
	char m_unmodelled0000[0x94];
	Bool m_flag0094;
};

class Rva005A4210TailPairForwarder
{
public:
	void invoke();
};

class Keyboard;

class Watchdog
{
public:
	void suppressTimeouts();
	void resumeTimeouts();
};

class CopyProtect
{
public:
	static void checkForMessage(UINT message, LPARAM lParam);
};

class BfmeAwakenDebug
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
	virtual BfmeAwakenDebug &slot38(const char *text);
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C(Bool value);
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual BfmeAwakenDebug &slot6C(const char *file, Int line);
	virtual void slot70();
	virtual Bool slot74();
};

extern IMEManagerInterface *TheIMEManager;
extern GameEngine *TheGameEngine;
extern AudioManager *TheAudio;
extern Mouse *TheMouse;
extern Win32Mouse *TheWin32Mouse;
extern GameLogic *TheGameLogic;
extern Keyboard *TheKeyboard;
extern Watchdog *Watchdog0040F780;
extern void *ApplicationHWnd;
extern DWORD TheMessageTime;
extern void *g_Rva00F36E5C;
#define TheBfmeAwakenDebug ( *(BfmeAwakenDebug **)&g_Rva00F36E5C )

extern Bool g_Va012ED248Initializing;
extern Bool g_Va012A6514;
extern unsigned char g_bfmeLevelEUH;
#define isWinMainActive ( *(Bool *)&g_bfmeLevelEUH )
Bool g_Va012ED23C = false;
void *g_Va012ED24C = NULL;

extern void Reset_D3D_Device(bool active);
extern void _bfme_debugRecordCallsite(int value);

#define DEFAULT_XRESOLUTION 800
#define DEFAULT_YRESOLUTION 600

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (TheBfmeAwakenDebug->slot74())
	{
	return IsWindowUnicode(hWnd) ? DefWindowProcW(hWnd, message, wParam, lParam) : DefWindowProcA(hWnd, message, wParam, lParam);
}

	try
	{
		// First let the IME manager do it's stuff.
		if (TheIMEManager)
		{
			if (TheIMEManager->serviceIMEMessage(hWnd, message, wParam, lParam))
				return TheIMEManager->result();
		}

		// Check for messages from the launcher
		CopyProtect::checkForMessage(message, lParam);

		switch (message)
		{
			case WM_NCHITTEST:
				// Prevent the user from selecting the menu in fullscreen mode
				if (!g_Va012ED23C)
					return HTCLIENT;
				break;

			case WM_POWERBROADCAST:
				switch (wParam)
				{
					case 0x0000: // PBT_APMQUERYSUSPEND
						return TRUE;
					case 0x0007: // PBT_APMRESUMESUSPEND
						return TRUE;
				}
				break;

			case WM_SYSCOMMAND:
				// Prevent moving/sizing and power loss in fullscreen mode
				switch (wParam)
				{
					case SC_MOVE:
					case SC_SIZE:
					case SC_MAXIMIZE:
					case SC_KEYMENU:
					case SC_MONITORPOWER:
						if (!g_Va012ED23C)
							return 1;
						break;
				}
				break;

			case WM_CLOSE:
			{
				GameLogic *logic = TheGameLogic;
				if (!logic || (!logic->isInMultiplayerGame() && !logic->m_flag0094))
				{
					TheGameEngine->reset();
					TheGameEngine->setQuitting(TRUE);
				}
				return 0;
			}

			case WM_SETFOCUS:
			{
				// reset the state of our keyboard cause we haven't been paying
				// attention to the keys while focus was away
				if (TheKeyboard)
					((Rva005A4210TailPairForwarder *)TheKeyboard)->invoke();
				if (TheWin32Mouse)
					TheWin32Mouse->lostFocus(FALSE);
				break;
			}

			case WM_SIZE:
				// When W3D initializes, it resizes the window.  So stop repainting.
				if (!g_Va012ED248Initializing)
					g_Va012A6514 = false;
				break;

			case WM_KILLFOCUS:
			{
				if (TheKeyboard)
					((Rva005A4210TailPairForwarder *)TheKeyboard)->invoke();
				if (TheWin32Mouse)
					TheWin32Mouse->lostFocus(TRUE);
				break;
			}

			case WM_ACTIVATEAPP:
			{
				if ((bool)wParam != isWinMainActive)
				{
					isWinMainActive = (BOOL)wParam;

					if (TheGameEngine)
						TheGameEngine->setIsActive(isWinMainActive);

					Reset_D3D_Device(isWinMainActive);
					if (isWinMainActive)
					{
						// restore mouse cursor to our custom version.
						if (TheWin32Mouse)
							TheWin32Mouse->setCursor(TheWin32Mouse->getMouseCursor());
						if (Watchdog0040F780)
							Watchdog0040F780->resumeTimeouts();
					}
					else
					{
						if (Watchdog0040F780)
							Watchdog0040F780->suppressTimeouts();
					}
				}
				return 0;
			}

			case WM_ACTIVATE:
			{
				Int active = LOWORD(wParam);

				// when window is becoming deactivated we must release mouse cursor
				// locks on our region, otherwise set the mouse limit region again
				// which will clip the cursor to our window
				if (active == WA_INACTIVE)
				{
					ClipCursor(NULL);
					if (TheAudio)
						TheAudio->loseFocus();
				}
				else
				{
					if (TheMouse)
						TheMouse->setMouseLimits();

					if (TheAudio)
						TheAudio->regainFocus();
				}
				break;
			}

			case WM_KEYDOWN:
			{
				Int key = (Int)wParam;

				switch (key)
				{
					case VK_ESCAPE:
						PostQuitMessage(0);
						break;
				}

				return 0;
			}

			case WM_LBUTTONDOWN:
			case WM_LBUTTONUP:
			case WM_LBUTTONDBLCLK:

			case WM_MBUTTONDOWN:
			case WM_MBUTTONUP:
			case WM_MBUTTONDBLCLK:

			case WM_RBUTTONDOWN:
			case WM_RBUTTONUP:
			case WM_RBUTTONDBLCLK:
			{
				if (TheWin32Mouse)
					TheWin32Mouse->addWin32Event(message, wParam, lParam, TheMessageTime);

				return 0;
			}

			case 0x020A: // WM_MOUSEWHEEL
			{
				long x = (long)LOWORD(lParam);
				long y = (long)HIWORD(lParam);
				RECT rect;

				// ignore when outside of client area
				GetWindowRect((HWND)ApplicationHWnd, &rect);
				if (x < rect.left || x > rect.right || y < rect.top || y > rect.bottom)
					return 0;

				if (TheWin32Mouse)
					TheWin32Mouse->addWin32Event(message, wParam, lParam, TheMessageTime);

				return 0;
			}

			case WM_MOUSEMOVE:
			{
				Int x = (Int)LOWORD(lParam);
				Int y = (Int)HIWORD(lParam);
				RECT rect;

				// ignore when outside of client area
				GetClientRect((HWND)ApplicationHWnd, &rect);
				if (x < rect.left || x > rect.right || y < rect.top || y > rect.bottom)
					return 0;

				if (TheWin32Mouse)
					TheWin32Mouse->addWin32Event(message, wParam, lParam, TheMessageTime);

				return 0;
			}

			case WM_SETCURSOR:
			{
				if (TheWin32Mouse && (void *)wParam == ApplicationHWnd)
					TheWin32Mouse->setCursor(TheWin32Mouse->getMouseCursor());
				return TRUE; // tell Windows not to reset mouse cursor image to default.
			}

			case WM_PAINT:
			{
				if (g_Va012A6514)
				{
					PAINTSTRUCT paint;
					HDC dc = ::BeginPaint(hWnd, &paint);
					if (g_Va012ED24C != NULL)
					{
						Int savContext = ::SaveDC(dc);
						HDC tmpDC = ::CreateCompatibleDC(dc);
						HBITMAP savBitmap = (HBITMAP)::SelectObject(tmpDC, (HBITMAP)g_Va012ED24C);
						::BitBlt(dc, 0, 0, DEFAULT_XRESOLUTION, DEFAULT_YRESOLUTION, tmpDC, 0, 0, SRCCOPY);
						::SelectObject(tmpDC, savBitmap);
						::DeleteDC(tmpDC);
						::RestoreDC(dc, savContext);
					}
					::EndPaint(hWnd, &paint);
					return TRUE;
				}
				break;
			}

			case WM_ERASEBKGND:
			{
				if (!g_Va012A6514)
					return TRUE; // we always draw the entire window.
				break;
			}
		}
	}
	catch (...)
	{
		_bfme_debugRecordCallsite(1);
		TheBfmeAwakenDebug->slot60();
		TheBfmeAwakenDebug->slot6C(NULL, 0)
			.slot38("Uncaught exception in Main::WndProc... probably should not happen\n")
			.slot4C(TRUE);
		// no rethrow
	}

	return IsWindowUnicode(hWnd) ? DefWindowProcW(hWnd, message, wParam, lParam) : DefWindowProcA(hWnd, message, wParam, lParam);
}
