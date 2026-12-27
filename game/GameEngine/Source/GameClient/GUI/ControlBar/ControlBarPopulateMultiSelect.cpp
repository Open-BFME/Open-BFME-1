// ControlBar::populateMultiSelect, retail 0x004A9300, 634 bytes.
// The first pass picks the selected object with the highest experience rank, the
// second one is Zero Hour's: common commands and a shared portrait.
// cl: /DNDEBUG /MD /EHsc
#include "../../../../Include/Common/ScalarTypes.h"

enum { MAX_COMMANDS_PER_SET = 20 };

class Object;
class Image;
class ThingTemplate;

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const;
	const Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	const ThingTemplate *getFinal() const
	{
		if (m_nextOverride)
			return (const ThingTemplate *)m_nextOverride->getFinalOverride();
		return this;
	}

	unsigned char m_pad08[0xCC - 0x08];
	UnsignedInt m_kindOf[2];
};

// The portrait getter behind ILT 0x000166D0, under its pinned name.
class Open2Template143730
{
public:
	const Image *getSelectedPortraitImage() const;
};

class Thing
{
public:
	virtual ~Thing();
	const ThingTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return m_template->getFinal();
	}
	const ThingTemplate *getFinalTemplate() const
	{
		const ThingTemplate *found = m_template;
		if (found && found->m_nextOverride)
			found = (const ThingTemplate *)found->m_nextOverride->getFinalOverride();
		return found;
	}
	UnsignedInt isKindOf0(UnsignedInt bits) const { return getFinalTemplate()->m_kindOf[0] & bits; }
	UnsignedInt isKindOf1(UnsignedInt bits) const { return getFinalTemplate()->m_kindOf[1] & bits; }

	const ThingTemplate *m_template;
};

class Object : public Thing
{
public:
	UnsignedInt testStatus(UnsignedInt bits) const { return m_status & bits; }

	unsigned char m_pad08[0x90 - 0x08];
	UnsignedInt m_status;
};

class Drawable : public Thing
{
public:
	const Image *getPortraitImage() const
	{
		return ((const Open2Template143730 *)getTemplate())->getSelectedPortraitImage();
	}
	Object *getObject() const { return m_object; }

	unsigned char m_pad08[0xFC - 0x08];
	Object *m_object;
};

class GameWindow
{
public:
	int winHide(bool hide);
};

void GadgetButtonDrawOverlayImage(GameWindow *window, const Image *image);

struct BfmeControlBarDrawableListNode
{
	BfmeControlBarDrawableListNode *next;
	BfmeControlBarDrawableListNode *prev;
	Drawable *value;
};

struct BfmeControlBarDrawableList
{
	BfmeControlBarDrawableListNode *head;
};

class InGameUI;
extern InGameUI *TheInGameUI;

#define BFME_CONTROLBAR_INGAME_SLOT(n) virtual void slot##n(void) = 0;
class BfmeControlBarInGameUISelectionView
{
public:
	BFME_CONTROLBAR_INGAME_SLOT(0)  BFME_CONTROLBAR_INGAME_SLOT(1)
	BFME_CONTROLBAR_INGAME_SLOT(2)  BFME_CONTROLBAR_INGAME_SLOT(3)
	BFME_CONTROLBAR_INGAME_SLOT(4)  BFME_CONTROLBAR_INGAME_SLOT(5)
	BFME_CONTROLBAR_INGAME_SLOT(6)  BFME_CONTROLBAR_INGAME_SLOT(7)
	BFME_CONTROLBAR_INGAME_SLOT(8)  BFME_CONTROLBAR_INGAME_SLOT(9)
	BFME_CONTROLBAR_INGAME_SLOT(10) BFME_CONTROLBAR_INGAME_SLOT(11)
	BFME_CONTROLBAR_INGAME_SLOT(12) BFME_CONTROLBAR_INGAME_SLOT(13)
	BFME_CONTROLBAR_INGAME_SLOT(14) BFME_CONTROLBAR_INGAME_SLOT(15)
	BFME_CONTROLBAR_INGAME_SLOT(16) BFME_CONTROLBAR_INGAME_SLOT(17)
	BFME_CONTROLBAR_INGAME_SLOT(18) BFME_CONTROLBAR_INGAME_SLOT(19)
	BFME_CONTROLBAR_INGAME_SLOT(20) BFME_CONTROLBAR_INGAME_SLOT(21)
	BFME_CONTROLBAR_INGAME_SLOT(22) BFME_CONTROLBAR_INGAME_SLOT(23)
	BFME_CONTROLBAR_INGAME_SLOT(24) BFME_CONTROLBAR_INGAME_SLOT(25)
	BFME_CONTROLBAR_INGAME_SLOT(26) BFME_CONTROLBAR_INGAME_SLOT(27)
	BFME_CONTROLBAR_INGAME_SLOT(28) BFME_CONTROLBAR_INGAME_SLOT(29)
	BFME_CONTROLBAR_INGAME_SLOT(30) BFME_CONTROLBAR_INGAME_SLOT(31)
	BFME_CONTROLBAR_INGAME_SLOT(32) BFME_CONTROLBAR_INGAME_SLOT(33)
	BFME_CONTROLBAR_INGAME_SLOT(34) BFME_CONTROLBAR_INGAME_SLOT(35)
	BFME_CONTROLBAR_INGAME_SLOT(36) BFME_CONTROLBAR_INGAME_SLOT(37)
	BFME_CONTROLBAR_INGAME_SLOT(38) BFME_CONTROLBAR_INGAME_SLOT(39)
	BFME_CONTROLBAR_INGAME_SLOT(40) BFME_CONTROLBAR_INGAME_SLOT(41)
	BFME_CONTROLBAR_INGAME_SLOT(42) BFME_CONTROLBAR_INGAME_SLOT(43)
	BFME_CONTROLBAR_INGAME_SLOT(44) BFME_CONTROLBAR_INGAME_SLOT(45)
	BFME_CONTROLBAR_INGAME_SLOT(46) BFME_CONTROLBAR_INGAME_SLOT(47)
	BFME_CONTROLBAR_INGAME_SLOT(48) BFME_CONTROLBAR_INGAME_SLOT(49)
	BFME_CONTROLBAR_INGAME_SLOT(50) BFME_CONTROLBAR_INGAME_SLOT(51)
	BFME_CONTROLBAR_INGAME_SLOT(52) BFME_CONTROLBAR_INGAME_SLOT(53)
	BFME_CONTROLBAR_INGAME_SLOT(54) BFME_CONTROLBAR_INGAME_SLOT(55)
	BFME_CONTROLBAR_INGAME_SLOT(56) BFME_CONTROLBAR_INGAME_SLOT(57)
	BFME_CONTROLBAR_INGAME_SLOT(58) BFME_CONTROLBAR_INGAME_SLOT(59)
	BFME_CONTROLBAR_INGAME_SLOT(60) BFME_CONTROLBAR_INGAME_SLOT(61)
	BFME_CONTROLBAR_INGAME_SLOT(62)
	virtual const BfmeControlBarDrawableList *getAllSelectedDrawables(void) const = 0;
};
#undef BFME_CONTROLBAR_INGAME_SLOT

struct Iterator004B25D0
{
	void *a;
	void *b;
	Iterator004B25D0() {}
	Iterator004B25D0(const Iterator004B25D0 &other) : a(other.a), b(other.b) {}
};

class ExperienceLevelSystem
{
public:
	void rva0037F190(struct Rva0037F190Result *, Object *);
};
extern ExperienceLevelSystem *TheExperienceLevelSystem;

// The two level queries, bound to the names of their matched bodies as in
// Rva004B24F0.cpp.
struct BfmeFlagHolder;
class BfmeFlagCandidate;
struct BfmeThingEGA;
bool __stdcall bfmeMpSkirmishFlagGate(BfmeFlagHolder *, BfmeFlagCandidate *);
void *__stdcall bfmeGoEGAa(void *, BfmeThingEGA *);

typedef bool (ExperienceLevelSystem::*MpSkirmishFlagGateCall)(Iterator004B25D0);
__forceinline MpSkirmishFlagGateCall Rva0037E810Binding()
{
	union { bool (__stdcall *raw)(BfmeFlagHolder *, BfmeFlagCandidate *); MpSkirmishFlagGateCall member; } fn;
	fn.raw = bfmeMpSkirmishFlagGate;
	return fn.member;
}

typedef int (ExperienceLevelSystem::*GoEGAaCall)(Iterator004B25D0);
__forceinline GoEGAaCall Rva0037D810Binding()
{
	union { void *(__stdcall *raw)(void *, BfmeThingEGA *); GoEGAaCall member; } fn;
	fn.raw = bfmeGoEGAa;
	return fn.member;
}

class AptPalantir;
struct Rva005976B0
{
	void update(void *);
};
extern AptPalantir *TheAptPalantir;
// Retail tail call: ILT 0x00033F19 -> 0x004B1720.
extern "C" void __identifier("?bfmeClear@Gen_004B1720@@QAEXXZ")() throw(...);
class BfmeB1044
{
public:
	__forceinline void bfmeTailB1044()
	{
		union { void (*symbol)(); void (BfmeB1044::*member)(); } call;
		call.symbol = &__identifier("?bfmeClear@Gen_004B1720@@QAEXXZ");
		(this->*call.member)();
	}
};

class CommandButton;
class CommandSet;
class AsciiString;

class ControlBar
{
public:
	void commandSetButtonWalk(const AsciiString &name);
	void setControlCommand(GameWindow *window, const CommandButton *commandButton);
	void updateConstructionTextDisplay(Object *obj);
	void populateOCLTimer(Object *creatorObject);
	void rva004A9010(void *draw, Bool populate);

private:
	void updateContextOCLTimer(void);
	void setPortraitByObject(Object *obj);

protected:
	void populateMultiSelect(void);
	void populateStructureInventory(Object *building, Bool refresh);
	void populateCommand(Object *obj, Bool refresh);
	void evaluateContextUI(void);
	void resetContainData(void);

	void clearCommonCommands()
	{
		for (Int i = 0; i < MAX_COMMANDS_PER_SET; i++)
		{
			m_commonCommands[i] = 0;
			if (m_commandWindows[i])
				GadgetButtonDrawOverlayImage(m_commandWindows[i], 0);
		}
	}

private:
	char m_slice_pad[0x5C];
	Drawable *m_currentSelectedDrawable;
	char m_slice_padC[0x100 - 0x60];
	GameWindow *m_commandWindows[MAX_COMMANDS_PER_SET];
	char m_slice_padD[0x1F0 - 0x150];
	const CommandButton *m_commonCommands[MAX_COMMANDS_PER_SET];
	char m_slice_padE[0x2F0 - 0x240];
	BfmeB1044 *m_at2F0;
};

// ?populateMultiSelect@ControlBar@@IAEXXZ
void ControlBar::populateMultiSelect(void)
{
	const BfmeControlBarDrawableList *selected =
		((BfmeControlBarInGameUISelectionView *)TheInGameUI)->getAllSelectedDrawables();
	Drawable *best = 0;
	Int bestRank = 0;
	BfmeControlBarDrawableListNode *it;

	for (it = selected->head->next; it != selected->head; it = it->next)
	{
		Drawable *draw = it->value;
		Object *object = draw->getObject();
		if (object && object->isKindOf1(0x02000000) && !object->isKindOf0(0x8000))
		{
			Iterator004B25D0 level;
			TheExperienceLevelSystem->rva0037F190(reinterpret_cast<Rva0037F190Result *>(&level), object);
			if ((TheExperienceLevelSystem->*Rva0037E810Binding())(level))
			{
				Int rank = (TheExperienceLevelSystem->*Rva0037D810Binding())(level);
				if (!best || rank > bestRank)
				{
					best = draw;
					bestRank = rank;
				}
			}
		}
	}

	if (best)
	{
		m_currentSelectedDrawable = best;
		populateCommand(best->getObject(), false);
		return;
	}

	Bool firstDrawable = true;
	Bool portraitSet = false;
	const Image *portrait = 0;
	Object *portraitObj = 0;

	clearCommonCommands();
	for (Int i = 0; i < MAX_COMMANDS_PER_SET; i++)
	{
		if (m_commandWindows[i])
			m_commandWindows[i]->winHide(true);
	}

	for (it = selected->head->next; it != selected->head; it = it->next)
	{
		Drawable *draw = it->value;
		Object *object = draw->getObject();
		if (draw->getObject()->isKindOf0(0x8000))
			continue;

		if (object && !object->testStatus(0x80000))
		{
			rva004A9010(draw, firstDrawable);
			firstDrawable = false;

			if (portraitSet == false)
			{
				portrait = draw->getPortraitImage();
				portraitObj = draw->getObject();
				portraitSet = true;
			}
			else if (draw->getPortraitImage() != portrait)
			{
				portrait = 0;
			}
		}
	}

	setPortraitByObject(portraitObj);
	if (TheAptPalantir)
		reinterpret_cast<Rva005976B0 *>(TheAptPalantir)->update(0);
	m_at2F0->bfmeTailB1044();
}
