// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include
//
// GadgetTextEntryInput, retail 0x004BEBD0 (2155 bytes with its switch tables),
// reached through ILT 0x00028033.
//
// The body follows the matched BFME 2 function (Open-BFME-2 e2e99959950e,
// Code/GameEngine/Source/GameClient/GUI/Gadget/GadgetTextEntryInput.cpp) and
// Zero Hour's GadgetTextEntry.cpp. BFME 1 numbers the entry messages one lower,
// orders the cases as written here, and lets Backspace run at position zero.
//
// Evidence: targets/game/reverse/identity_evidence/004bebd0-gadget-text-entry-input.md

#include "../../../../Include/Common/ScalarTypes.h"

class GameWindow;

#include "ascii_string.h"
#include "unicode_string.h"

// Both getText temporaries release their wide buffers directly at 0x008881D0.
inline UnicodeString::~UnicodeString()
{
    ((StringBase<wchar_t> *)this)->releaseBuffer();
}

typedef unsigned short WideChar;
typedef UnsignedInt WindowMsgData;

enum WindowMsgHandledType
{
	MSG_IGNORED,
	MSG_HANDLED
};

enum
{
	GWM_LEFT_DOWN = 5,
	GWM_LEFT_UP = 6,
	GWM_LEFT_DRAG = 8,
	GWM_MOUSE_ENTERING = 17,
	GWM_MOUSE_LEAVING = 18,
	GWM_CHAR = 21,
	GWM_MOUSE_POS = 24,
	GWM_IME_CHAR = 25
};

enum
{
	GGM_LEFT_DRAG = 0x4000,
	GBM_MOUSE_ENTERING = 0x4006,
	GBM_MOUSE_LEAVING = 0x4007,
	GEM_EDIT_DONE = 0x4030,
	GEM_UPDATE_TEXT = 0x4031
};

enum
{
	KEY_ESC = 0x01,
	KEY_BACKSPACE = 0x0E,
	KEY_TAB = 0x0F,
	KEY_ENTER = 0x1C,
	KEY_CAPS = 0x3A,
	KEY_F1 = 0x3B,
	KEY_F2 = 0x3C,
	KEY_F3 = 0x3D,
	KEY_F4 = 0x3E,
	KEY_F5 = 0x3F,
	KEY_F6 = 0x40,
	KEY_F7 = 0x41,
	KEY_F8 = 0x42,
	KEY_F9 = 0x43,
	KEY_F10 = 0x44,
	KEY_F11 = 0x57,
	KEY_F12 = 0x58,
	KEY_KPENTER = 0x9C,
	KEY_HOME = 0xC7,
	KEY_PGUP = 0xC9,
	KEY_LEFT = 0xCB,
	KEY_RIGHT = 0xCD,
	KEY_END = 0xCF,
	KEY_PGDN = 0xD1,
	KEY_DEL = 0xD3
};

enum
{
	KEY_STATE_DOWN = 0x0002,
	KEY_STATE_CONTROL = 0x000C,
	KEY_STATE_SHIFT = 0x0430,
	KEY_STATE_ALT = 0x00C0
};

enum
{
	WIN_STATE_HILITED = 0x02
};

enum
{
	GWS_MOUSE_TRACK = 0x00000400,
	GWS_COMBO_BOX = 0x00008000
};

#define BitTest(x, i) (((x) & (i)) != 0)
#define BitSet(x, i) ((x) |= (i))
#define BitClear(x, i) ((x) &= ~(i))

class WinInstanceData
{
public:
	virtual ~WinInstanceData();
	UnsignedInt getStyle() { return m_style; }

	Int m_id;
	UnsignedInt m_state;			// +0x08
	UnsignedInt m_style;			// +0x0C
};

class GameWindow
{
public:
	void *winGetUserData();
	WinInstanceData *winGetInstanceData();
	GameWindow *winGetOwner();
	GameWindow *winGetParent();
	UnsignedInt winGetStyle();
	Int winGetScreenPosition(Int *x, Int *y);
	Int winGetSize(Int *width, Int *height);
};

class DisplayString
{
public:
	virtual void v00();
	virtual void setText(UnicodeString);
	virtual UnicodeString getText();
	virtual Int getTextLength();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual Int getWidth(Int charPos = -1);
};

class IMEManagerInterface
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void enable();
	virtual void disable();
	virtual void v13();
	virtual Bool isAttachedTo(GameWindow *window);
	virtual void v15();
	virtual Bool isComposing();
};

class GameWindowManager
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void winNextTab(GameWindow *window);
	virtual void winPrevTab(GameWindow *window);
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual Int winSetFocus(GameWindow *window);
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual WindowMsgHandledType winSendSystemMsg(GameWindow *window, UnsignedInt msg, WindowMsgData mData1, WindowMsgData mData2);
	virtual void v54();
	virtual void v55();
	virtual Int winCapture(GameWindow *window);
	virtual Int winRelease(GameWindow *window);
	virtual GameWindow *winGetCapture();
};

// The cursor-mode setter both hover messages call, under its ledger name.
class Rva005A6790Object
{
public:
	Int setValue(Int value);
};

struct EntryData
{
	DisplayString *text;
	DisplayString *sText;
	DisplayString *constructText;
	UnsignedInt validation;
	Short maxTextLen;
	Bool secretText;				// +0x12
	Bool drawTextFromStart;			// +0x13
	Bool systemFlag;				// +0x14
	unsigned char m_pad15[0x1C - 0x15];
	UnsignedShort charPos;			// +0x1C
	UnsignedShort conCharPos;		// +0x1E
	UnsignedShort unknown20;		// +0x20
	unsigned char m_pad22[0x24 - 0x22];
	UnsignedInt drawStart;			// +0x24
};

class LookAtTranslator;

extern GameWindowManager *TheWindowManager;
extern IMEManagerInterface *TheIMEManager;
extern LookAtTranslator *TheLookAtTranslator;

extern void GadgetTextEntrySetCursorPositionRva004BE210(GameWindow *window, UnsignedInt position);
extern Bool GadgetTextEntryInsertCharacter(GameWindow *window, UnsignedInt character);
// The ledger row returns void; the callee and both callers here use AL.
extern void GadgetTextEntryUpdateComposition(GameWindow *window);
#define UPDATE_COMPOSITION(window) \
	(((Bool (*)(GameWindow *))GadgetTextEntryUpdateComposition)(window))

WindowMsgHandledType GadgetTextEntryInput(GameWindow *window, UnsignedInt msg,
	WindowMsgData mData1, WindowMsgData mData2)
{
	EntryData *entryData = (EntryData *)window->winGetUserData();
	WinInstanceData *instData = window->winGetInstanceData();

	if (msg != GWM_LEFT_UP && TheIMEManager && TheIMEManager->isAttachedTo(window) &&
		TheIMEManager->isComposing())
	{
		// ignore input while IME has focus
		return MSG_HANDLED;
	}

	switch (msg)
	{
		case GWM_IME_CHAR:
		{
			WideChar ch = (WideChar)mData1;
			if (ch == '\r')
			{
				// Done with this edit
				entryData->drawTextFromStart = false;
				TheWindowManager->winSendSystemMsg(window->winGetOwner(),
					GEM_EDIT_DONE, (WindowMsgData)window, 0);
				return MSG_HANDLED;
			}
			if (ch)
			{
				if (GadgetTextEntryInsertCharacter(window, mData1))
					TheWindowManager->winSendSystemMsg(window->winGetOwner(),
						GEM_UPDATE_TEXT, (WindowMsgData)window, 0);
			}
			break;
		}

		case GWM_CHAR:
			if (BitTest(mData2, KEY_STATE_DOWN) &&
				BitTest(mData2, KEY_STATE_ALT | KEY_STATE_CONTROL))
			{
				WindowMsgHandledType handled = MSG_IGNORED;
				if (BitTest(mData2, KEY_STATE_CONTROL))
				{
					handled = MSG_HANDLED;
					switch (mData1)
					{
						case KEY_RIGHT:
							if (entryData->unknown20 == 0)
							{
								// jump to the start of the next word
								if (entryData->charPos < entryData->text->getTextLength())
								{
									Int len = entryData->text->getTextLength();
									const WideChar *str = entryData->text->getText().str();
									Int pos = entryData->charPos;
									while (pos < len && str[pos] == ' ')
										pos++;
									while (pos < len && str[pos] != ' ')
										pos++;
									while (pos < len && str[pos] == ' ')
										pos++;
									GadgetTextEntrySetCursorPositionRva004BE210(window, pos);
								}
								if (!BitTest(mData2, KEY_STATE_SHIFT))
									entryData->conCharPos = entryData->charPos;
							}
							break;

						case KEY_LEFT:
							if (entryData->unknown20 == 0)
							{
								// jump to the start of this or the previous word
								if (entryData->charPos > 0)
								{
									const WideChar *str = entryData->text->getText().str();
									Int pos = entryData->charPos;
									while (pos > 0 && str[pos - 1] == ' ')
										pos--;
									while (pos > 0 && str[pos - 1] != ' ')
										pos--;
									GadgetTextEntrySetCursorPositionRva004BE210(window, pos);
								}
								if (!BitTest(mData2, KEY_STATE_SHIFT))
									entryData->conCharPos = entryData->charPos;
							}
							break;

						default:
							handled = MSG_IGNORED;
							break;
					}
				}
				return handled;
			}

			switch (mData1)
			{
				case KEY_ENTER:
				case KEY_KPENTER:
					if (BitTest(mData2, KEY_STATE_CONTROL))
						return MSG_IGNORED;
					break;

				// Don't process these keys
				case KEY_ESC:
				case KEY_PGUP:
				case KEY_PGDN:
				case KEY_F1:
				case KEY_F2:
				case KEY_F3:
				case KEY_F4:
				case KEY_F5:
				case KEY_F6:
				case KEY_F7:
				case KEY_F8:
				case KEY_F9:
				case KEY_F10:
				case KEY_F11:
				case KEY_F12:
				case KEY_CAPS:
					return MSG_IGNORED;

				case KEY_TAB:
					if (BitTest(mData2, KEY_STATE_DOWN))
					{
						if (BitTest(mData2, KEY_STATE_SHIFT))
						{
							GameWindow *parent = window->winGetParent();
							if (parent && !BitTest(parent->winGetStyle(), GWS_COMBO_BOX))
								parent = NULL;
							if (parent)
								TheWindowManager->winPrevTab(parent);
							else
								TheWindowManager->winPrevTab(window);
						}
						else
						{
							GameWindow *parent = window->winGetParent();
							if (parent && !BitTest(parent->winGetStyle(), GWS_COMBO_BOX))
								parent = NULL;
							if (parent)
								TheWindowManager->winNextTab(parent);
							else
								TheWindowManager->winNextTab(window);
						}
					}
					break;

				case KEY_LEFT:
					if (BitTest(mData2, KEY_STATE_DOWN) && entryData->unknown20 == 0)
					{
						if (entryData->charPos > 0)
							GadgetTextEntrySetCursorPositionRva004BE210(window, entryData->charPos - 1);
						if (!BitTest(mData2, KEY_STATE_SHIFT))
							entryData->conCharPos = entryData->charPos;
					}
					break;

				case KEY_RIGHT:
					if (BitTest(mData2, KEY_STATE_DOWN) && entryData->unknown20 == 0)
					{
						if (entryData->charPos < entryData->text->getTextLength())
							GadgetTextEntrySetCursorPositionRva004BE210(window, entryData->charPos + 1);
						if (!BitTest(mData2, KEY_STATE_SHIFT))
							entryData->conCharPos = entryData->charPos;
					}
					break;

				case KEY_HOME:
					if (entryData->unknown20 == 0)
					{
						if (BitTest(mData2, KEY_STATE_DOWN))
							GadgetTextEntrySetCursorPositionRva004BE210(window, 0);
						if (!BitTest(mData2, KEY_STATE_SHIFT))
							entryData->conCharPos = entryData->charPos;
					}
					break;

				case KEY_END:
					if (entryData->unknown20 == 0)
					{
						if (BitTest(mData2, KEY_STATE_DOWN))
							GadgetTextEntrySetCursorPositionRva004BE210(window, entryData->text->getTextLength());
						if (!BitTest(mData2, KEY_STATE_SHIFT))
							entryData->conCharPos = entryData->charPos;
					}
					break;

				case KEY_DEL:
					if (BitTest(mData2, KEY_STATE_DOWN) && entryData->unknown20 == 0)
					{
						// an empty selection deletes the character after the cursor
						if (entryData->conCharPos == entryData->charPos)
							entryData->conCharPos = entryData->charPos + 1;
						if (UPDATE_COMPOSITION(window))
							TheWindowManager->winSendSystemMsg(window->winGetOwner(),
								GEM_UPDATE_TEXT, (WindowMsgData)window, 0);
					}
					break;

				case KEY_BACKSPACE:
					if (BitTest(mData2, KEY_STATE_DOWN) && entryData->unknown20 == 0)
					{
						// an empty selection deletes the character before the cursor
						if (entryData->conCharPos == entryData->charPos)
							entryData->conCharPos = entryData->charPos - 1;
						if (UPDATE_COMPOSITION(window))
							TheWindowManager->winSendSystemMsg(window->winGetOwner(),
								GEM_UPDATE_TEXT, (WindowMsgData)window, 0);
					}
					break;
			}
			break;

		case GWM_LEFT_DOWN:
		{
			TheWindowManager->winSetFocus(window);
			if (entryData->unknown20 && TheIMEManager)
			{
				TheIMEManager->disable();
				TheIMEManager->enable();
			}

			Int x, y, width, height;
			window->winGetScreenPosition(&x, &y);
			window->winGetSize(&width, &height);
			Int clickX = (mData1 & 0xFFFF) - x;
			DisplayString *ds = entryData->text;
			if (entryData->secretText)
				ds = entryData->sText;
			clickX += entryData->text->getWidth(entryData->drawStart);
			Int pos = ds->getTextLength();
			while (pos > 0 && clickX < ds->getWidth(pos))
				pos--;
			entryData->conCharPos = pos;
			GadgetTextEntrySetCursorPositionRva004BE210(window, pos);
			TheWindowManager->winCapture(window);
			break;
		}

		case GWM_LEFT_UP:
			if (TheWindowManager->winGetCapture() == window)
				TheWindowManager->winRelease(window);
			break;

		case GWM_MOUSE_POS:
		{
			if (TheWindowManager->winGetCapture() != window)
				return MSG_IGNORED;

			Int x, y, width, height;
			window->winGetScreenPosition(&x, &y);
			window->winGetSize(&width, &height);
			Int clickX = (mData1 & 0xFFFF) - x;
			DisplayString *ds = entryData->text;
			if (entryData->secretText)
				ds = entryData->sText;
			clickX += entryData->text->getWidth(entryData->drawStart);
			Int pos = ds->getTextLength();
			while (pos > 0 && clickX < ds->getWidth(pos))
				pos--;
			GadgetTextEntrySetCursorPositionRva004BE210(window, pos);
			break;
		}

		case GWM_MOUSE_ENTERING:
			if (BitTest(instData->getStyle(), GWS_MOUSE_TRACK))
			{
				BitSet(instData->m_state, WIN_STATE_HILITED);
				TheWindowManager->winSendSystemMsg(window->winGetOwner(),
					GBM_MOUSE_ENTERING, (WindowMsgData)window, 0);
			}
			((Rva005A6790Object *)TheLookAtTranslator)->setValue(0x2D);
			if (entryData)
				entryData->systemFlag = true;
			break;

		case GWM_MOUSE_LEAVING:
			if (BitTest(instData->getStyle(), GWS_MOUSE_TRACK))
			{
				BitClear(instData->m_state, WIN_STATE_HILITED);
				TheWindowManager->winSendSystemMsg(window->winGetOwner(),
					GBM_MOUSE_LEAVING, (WindowMsgData)window, 0);
			}
			((Rva005A6790Object *)TheLookAtTranslator)->setValue(2);
			if (entryData)
				entryData->systemFlag = false;
			break;

		case GWM_LEFT_DRAG:
			if (BitTest(instData->getStyle(), GWS_MOUSE_TRACK))
				TheWindowManager->winSendSystemMsg(window->winGetOwner(),
					GGM_LEFT_DRAG, (WindowMsgData)window, 0);
			break;

		default:
			return MSG_IGNORED;
	}

	return MSG_HANDLED;
}
