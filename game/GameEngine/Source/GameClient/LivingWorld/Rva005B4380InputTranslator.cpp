// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
// Living world view input translator, RVA 0x005B4380, 1,989 bytes with its
// jump and index tables. One caller reaches it through the thunk 0x0002F978.
// Names that retail does not prove stay derived from addresses.
// Evidence: targets/game/reverse/identity_evidence/005b4380-living-world-input.md
#include "PreRTS.h"
#include "Common/MessageStream.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GameLogicPortraitShim { public: bool isInMultiplayerOrSkirmishGame(); };
class BfmeGameLogicPause { public: bool isGamePaused(); };
class Rva003BDEC0 { public: bool allowed(); };
class Rva003BCA20 { public: void go(); };
class Gen_005B4260 { public: void bfmeAddMask(int); };
class Rva006092D0State { public: void rva00609360(void *); };
class BfmeGameCW { public: void rva0060D4C0(void *); };
class BfmeLivingWorldManager { public: void rva006159c0(); };
class LivingWorldRegion;
class LivingWorldLogic { public: bool rva003C3850(LivingWorldRegion *); };
struct Rva00615D50Object;
class Glo012F706CType { public: Rva00615D50Object *lookup(const ICoord2D *, int); };
extern "C" void __identifier("?bfmeDispatchAAX@@YGXPAUBfmeArgAAX@@H@Z")() throw(...);
class Rva006140C0 {};
static __forceinline void callBfmeDispatchAAX(void *self, Rva00615D50Object *obj, int mode)
{
	union { void (*symbol)(); void (Rva006140C0::*member)(Rva00615D50Object *, int); } fn;
	fn.symbol = &__identifier("?bfmeDispatchAAX@@YGXPAUBfmeArgAAX@@H@Z");
	(((Rva006140C0 *)self)->*fn.member)(obj, mode);
}
void setFPMode();

struct BfmeGameLogic
{
	char m_pad000[0x1a0];
	int m_fpGuard;                 // +0x1A0
};

struct Rva005B4380Player
{
	char m_pad00[0x08];
	LivingWorldRegion *m_region;   // +0x08
};

class Glo012F1028Type { public: void rva003C4740(); };

class CampaignObject
{
public:
	__forceinline LivingWorldRegion *region() { return m_28->m_region; }

	char m_pad00[0x1c];
	bool m_cursorMoved;            // +0x1C
	int m_cursorX;                 // +0x20
	int m_cursorY;                 // +0x24
	Rva005B4380Player *m_28;       // +0x28
};

class BfmeStateDF
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(int, int);

	int m_mode;                    // +0x04
	bool m_active;                 // +0x08
	char m_pad09[2];
	bool m_0b;                     // +0x0B
};

class BfmeGlobal012F706C
{
public:
	char m_pad000[0x288];
	bool m_locked;                 // +0x288
};

class GenFallback
{
public:
	char m_pad00[0x29];
	bool m_29;                     // +0x29
	char m_pad2a[0x64];
	bool m_8e;                     // +0x8E
};

class BfmeShell
{
public:
	char m_pad00[0x58];
	bool m_58;                     // +0x58
};

class Mouse
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13();
	virtual void setCursor(int);   // +0x38
	void _bfme_setEngineVisibility(bool);

	char m_pad0004[0x4da4];
	int m_currentCursor;           // +0x4DA8
};

class BfmeDisplay
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10();
	virtual unsigned width();      // +0x2C
	virtual unsigned height();     // +0x30
};

extern "C" BfmeGameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")
extern "C" CampaignObject *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define TheLivingWorldLogic __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")
extern "C" BfmeGlobal012F706C *__identifier("?TheLivingWorldManager@@3PAVLivingWorldManager@@A");
#define TheBfmeGlobal012F706C __identifier("?TheLivingWorldManager@@3PAVLivingWorldManager@@A")
extern "C" GenFallback *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define GenFallback0012ED5C8 __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")
extern Mouse *TheMouse;
extern "C" BfmeStateDF *__identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A");
#define g_bfmeStateDF __identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A")
extern "C" BfmeDisplay *__identifier("?TheDisplay@@3PAVDisplay@@A");
#define TheDisplay __identifier("?TheDisplay@@3PAVDisplay@@A")
extern "C" BfmeShell *__identifier("?TheShell@@3PAVShell@@A");
#define TheShell __identifier("?TheShell@@3PAVShell@@A")

#define LIVING_WORLD_ALLOWED() (((Rva003BDEC0 *)TheLivingWorldLogic)->allowed() && !TheBfmeGlobal012F706C->m_locked)

class Rva005B4380
{
public:
	int method(GameMessage *msg);

private:
	__forceinline void clearMask(int bit)
	{
		if (m_mask & bit)
			m_mask -= bit;
		if (m_mask < 0)
			m_mask = 0;
		if (m_mask == 0)
			m_scrolling = false;
	}

	void *m_00;
	int m_mask;                    // +0x04
	int m_08;
	ICoord2D m_leftDown;           // +0x0C
	ICoord2D m_position;           // +0x14
	ICoord2D m_rightDown;          // +0x1C
	ICoord2D m_dragPosition;           // +0x24
	bool m_scrolling;              // +0x2C
	unsigned char m_keys[8];       // +0x2D
};

int Rva005B4380::method(GameMessage *msg)
{
	int result = 0;
	if (((GameLogicPortraitShim *)TheGameLogic)->isInMultiplayerOrSkirmishGame())
		return 0;

	int &guard = TheGameLogic->m_fpGuard;
	if (guard == 0)
		setFPMode();
	++guard;

	if (!g_bfmeStateDF)
	{
		--TheGameLogic->m_fpGuard;
		return 0;
	}
	int type = (int)msg->getType();
	if (!g_bfmeStateDF->m_active)
	{
		--TheGameLogic->m_fpGuard;
		return 0;
	}
	if (((BfmeGameLogicPause *)TheGameLogic)->isGamePaused())
	{
		--TheGameLogic->m_fpGuard;
		return 0;
	}

	switch (type)
	{
	case 14:
		if (g_bfmeStateDF && LIVING_WORLD_ALLOWED())
		{
			m_leftDown = msg->getArgument(0)->pixel;
			m_position = msg->getArgument(0)->pixel;
			if (TheMouse->m_currentCursor)
				((Gen_005B4260 *)this)->bfmeAddMask(1);
		}
		result = 1;
		break;

	case 11:
		if (g_bfmeStateDF && g_bfmeStateDF->m_active && LIVING_WORLD_ALLOWED())
		{
			if (g_bfmeStateDF->m_mode == 1)
			{
				g_bfmeStateDF->slot12(0, 0);
				((BfmeLivingWorldManager *)TheBfmeGlobal012F706C)->rva006159c0();
			}
			result = 1;
		}
		break;

	case 10:
		if (LIVING_WORLD_ALLOWED())
		{
			m_rightDown = msg->getArgument(0)->pixel;
			m_dragPosition = msg->getArgument(0)->pixel;
			if (TheMouse->m_currentCursor)
				((Gen_005B4260 *)this)->bfmeAddMask(2);
		}
		result = 1;
		break;

	case 12:
		clearMask(2);
		result = 1;
		break;

	case 3:
	{
		m_position = msg->getArgument(0)->pixel;
		m_dragPosition = msg->getArgument(0)->pixel;
		unsigned height = TheDisplay->height();
		unsigned width = TheDisplay->width();
		if (!g_bfmeStateDF->m_active)
		{
			m_mask = 0;
			m_scrolling = false;
			break;
		}
		if (TheLivingWorldLogic)
		{
			// Retail reads the global again for y but keeps the first copy
			// for the flag; the barrier keeps the copy ahead of the x store.
			CampaignObject *owner = TheLivingWorldLogic;
			TheLivingWorldLogic->m_cursorX = m_position.x;
			_ReadWriteBarrier();
			TheLivingWorldLogic->m_cursorY = m_position.y;
			owner->m_cursorMoved = true;
		}
		if (!GenFallback0012ED5C8->m_29 && TheMouse->m_currentCursor != 0)
		{
			if (m_mask & 8)
			{
				if (m_mask == 8 && m_position.x >= 3 && m_position.y >= 3
					&& (unsigned)m_position.y < height - 3 && (unsigned)m_position.x < width - 3)
				{
					m_mask = 0;
					m_scrolling = false;
				}
			}
			else
			{
				if (LIVING_WORLD_ALLOWED()
					&& (m_position.x < 3 || m_position.y < 3
						|| (unsigned)m_position.y >= height - 3 || (unsigned)m_position.x >= width - 3))
					((Gen_005B4260 *)this)->bfmeAddMask(8);
			}
		}
		result = 1;
		break;
	}

	case 16:
	{
		bool special = TheMouse->m_currentCursor == 40;
		clearMask(1);
		if (special)
			TheMouse->setCursor(40);
		result = 1;
		break;
	}

	case 21:
	case 22:
	{
		unsigned char key = msg->getArgument(0)->integer;
		bool down = (~msg->getArgument(1)->integer) & 1;
		if (TheShell && TheShell->m_58)
			break;
		switch (key)
		{
		case 0xc8: m_keys[0] = down; break;
		case 0xd0: m_keys[1] = down; break;
		case 0xcb: m_keys[2] = down; break;
		case 0xcd: m_keys[3] = down; break;
		case 0x4b: m_keys[4] = down; break;
		case 0x4d: m_keys[5] = down; break;
		case 0x48: m_keys[6] = down; break;
		case 0x50: m_keys[7] = down; break;
		}
		int count = 0;
		if (m_keys[0])
			++count;
		if (m_keys[1])
			++count;
		if (m_keys[2])
			++count;
		if (m_keys[3])
			++count;
		if (count)
			((Gen_005B4260 *)this)->bfmeAddMask(4);
		else
			clearMask(4);
		result = 1;
		break;
	}

	case 19:
		result = 1;
		break;

	case 23:
	{
		if (g_bfmeStateDF && LIVING_WORLD_ALLOWED())
		{
			ICoord2D where = msg->getArgument(0)->pixel;
			int cursor = TheMouse->m_currentCursor;
			if (cursor == 41)
			{
				g_bfmeStateDF->m_0b = false;
				TheMouse->setCursor(1);
			}
			else if (cursor == 40)
			{
				if (g_bfmeStateDF->m_mode == 1)
				{
					TheMouse->setCursor(1);
					result = 1;
					break;
				}
				else
				{
					((Rva006092D0State *)g_bfmeStateDF)->rva00609360(&where);
					TheMouse->setCursor(1);
					TheMouse->_bfme_setEngineVisibility(false);
					result = 1;
					break;
				}
			}
			else if (cursor != 0)
			{
				if (cursor == 5)
				{
					((Glo012F1028Type *)TheLivingWorldLogic)->rva003C4740();
					((BfmeGameCW *)TheBfmeGlobal012F706C)->rva0060D4C0(0);
					TheMouse->setCursor(1);
					((Rva003BCA20 *)TheLivingWorldLogic)->go();
				}
				else
				{
					if (!GenFallback0012ED5C8->m_8e
						&& ((LivingWorldLogic *)TheLivingWorldLogic)->rva003C3850(TheLivingWorldLogic->region()) == true)
					{
						result = 1;
						break;
					}
					Rva00615D50Object *object = ((Glo012F706CType *)TheBfmeGlobal012F706C)->lookup(&where, 2);
					if (object)
					{
						callBfmeDispatchAAX(TheBfmeGlobal012F706C, object, 2);
						goto handled;
					}
					else
					{
						object = ((Glo012F706CType *)TheBfmeGlobal012F706C)->lookup(&where, 1);
						if (object)
						{
							callBfmeDispatchAAX(TheBfmeGlobal012F706C, object, 1);
							result = 1;
							break;
						}
					}
					((BfmeGameCW *)TheBfmeGlobal012F706C)->rva0060D4C0(0);
				}
			}
			TheMouse->setCursor(1);
		}
	handled:
		result = 1;
		break;
	}

	case 27:
		if (g_bfmeStateDF && LIVING_WORLD_ALLOWED())
			msg->getArgument(0);
		result = 1;
		break;

	case 1103:
		result = 1;
		break;
	}

	// Nothing jumps here, but the label keeps retail's shared result blocks.
done:
	--TheGameLogic->m_fpGuard;
	return result;
}
