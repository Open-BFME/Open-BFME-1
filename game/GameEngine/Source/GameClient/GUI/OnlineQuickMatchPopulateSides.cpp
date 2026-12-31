// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Ob1 /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Include
// stlport

#include "../../../../Libraries/Source/string/StringBase.h"
template <> inline const char *StringBase<char>::str() const { return m_data ? m_data->data : ""; }
#include "ascii_string.h"
#include "unicode_string.h"
#include <list>
#include <set>
#include <vector>
#include <algorithm>

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

#include "Common/ScalarTypes.h"
typedef int Color;

inline UnicodeString::UnicodeString()
{
	m_text = 0;
}

inline UnicodeString::UnicodeString(const UnicodeString &that)
{
	((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(
		*(const StringBase<wchar_t> *)&that);
}

inline UnicodeString::~UnicodeString()
{
	((StringBase<wchar_t> *)this)->releaseBuffer();
}

class GameWindow
{
public:
	Int winEnable(Bool enable);
};

// Retail inlines std::find here but calls the list<AsciiString> __find body
// (0x00506180, through ILT 0x0004093A) out of line.
typedef std::list<AsciiString>::const_iterator FactionIterator;
namespace _STL {
template <> FactionIterator __find(FactionIterator first, FactionIterator last,
	const AsciiString &val, const input_iterator_tag &);
template <> inline FactionIterator find(FactionIterator first, FactionIterator last,
	const AsciiString &val)
{
	return __find(first, last, val, bidirectional_iterator_tag());
}
inline FactionIterator find(FactionIterator first, FactionIterator last,
	const AsciiString &val, const bidirectional_iterator_tag &tag)
{
	return __find(first, last, val, tag);
}
}
class LadderInfo
{
public:
	char m_unmodelled[0x18];
	Bool randomMaps;
	Bool randomFactions;
	char m_unmodelled1a[0x2];
	std::list<AsciiString> validMaps;
	std::list<AsciiString> validFactions;
};

class PlayerTemplate
{
public:
	const AsciiString &getSide() const { return m_side; }

	char m_beforeSide[0x8];
	AsciiString m_side;
	char m_beforePlayableSide[0xbd - 0xc];
	Bool m_playableSide;
	char m_afterPlayableSide[0x124 - 0xbe];
};

class PlayerTemplateStore
{
public:
	Int getPlayerTemplateCount() const { return m_playerTemplates.size(); }
	const PlayerTemplate *getNthPlayerTemplate(Int i) const;

	char m_unmodelled[0x8];
	std::vector<PlayerTemplate> m_playerTemplates;
};

class MultiplayerColorDefinition
{
public:
	Color getColor() const { return m_color; }

	char m_unmodelled[0x10];
	Color m_color;
};

class MultiplayerSettings
{
public:
	MultiplayerColorDefinition *getColor(Int which);
};

class GameTextInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1c() = 0;
	virtual void slot20() = 0;
	virtual UnicodeString fetch(const char *label, Bool *exists = 0) = 0;
	virtual UnicodeString fetch(AsciiString label, Bool *exists = 0) = 0;
};

typedef unsigned int UnsignedInt;
extern PlayerTemplateStore *ThePlayerTemplateStore;
extern MultiplayerSettings *TheMultiplayerSettings;
extern GameTextInterface *TheGameText;

enum { PLAYERTEMPLATE_RANDOM = -1 };

void GadgetComboBoxReset(GameWindow *comboBox);
Int GadgetComboBoxAddEntry(GameWindow *comboBox, UnicodeString text, Color color);
void GadgetComboBoxSetItemData(GameWindow *comboBox, Int index, void *data);
void GadgetComboBoxSetSelectedPos(GameWindow *comboBox, Int selectedIndex, Bool dontsend = false);

class LadderList
{
public:
	const LadderInfo *findLadderByIndex(Int index);
};
extern LadderList *TheLadderList;
void GadgetComboBoxGetSelectedPos(GameWindow *comboBox, Int *selected);
void *GadgetComboBoxGetItemData(GameWindow *comboBox, Int index);

class QuickMatchPreferences
{
public:
	virtual ~QuickMatchPreferences();
	Int getSide();

private:
	unsigned char m_unmodelled[0x10];
};

class BfmeAptScreenOnlineQuickMatch
{
public:
	bool rva00559E60Ready();

private:
	const LadderInfo *getLadderInfo() { Int selected; GadgetComboBoxGetSelectedPos(m_ladder, &selected); Int ladderID = (Int)GadgetComboBoxGetItemData(m_ladder, selected); return TheLadderList->findLadderByIndex(ladderID); }
	unsigned char m_beforePreferences[0x40];
	QuickMatchPreferences m_preferences;
	bool m_ready;
	bool m_startRequested;
	unsigned char m_pad56[2];
	int m_flags;
	GameWindow *m_color;
	GameWindow *m_numPlayers;
	GameWindow *m_side;
	GameWindow *m_connectionSpeed;
	GameWindow *m_ladder;
};

// True when the ladder allows the given faction.
__forceinline bool ladderAllowsSide(const LadderInfo *li, const AsciiString &side)
{
	FactionIterator it = _STL::find(li->validFactions.begin(), li->validFactions.end(), side);
	return it != li->validFactions.end();
}

inline bool isNewSide(std::set<AsciiString> &seenSides, const AsciiString &side)
{
	std::set<AsciiString>::iterator it = seenSides.find(side);
	return it == seenSides.end();
}

extern "C" void __cdecl _ReadWriteBarrier(void);

// Emits no code. The extra use keeps the loop counter in ebp, as retail has it.
#define KEEP_USE(value) { if (value) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

// Fills the side combo box of the online quick match screen with "Random" and
// every playable side that the selected ladder allows. Zero Hour's
// populateQMSideComboBox (WOLQuickMatchMenu.cpp) is the source of the logic.
bool BfmeAptScreenOnlineQuickMatch::rva00559E60Ready()
{
	if (m_side == 0)
		return false;

	UnicodeString randomText;
	Int favSide = m_preferences.getSide();
	Int selected;
	GadgetComboBoxGetSelectedPos(m_ladder, &selected);
	Int ladderID = (Int)GadgetComboBoxGetItemData(m_ladder, selected);
	const LadderInfo *li = TheLadderList->findLadderByIndex(ladderID);
	Int numPlayerTemplates = ThePlayerTemplateStore->getPlayerTemplateCount();
	UnicodeString playerTemplateName;

	GadgetComboBoxReset(m_side);

	MultiplayerColorDefinition *def = TheMultiplayerSettings->getColor(PLAYERTEMPLATE_RANDOM);
	Int newIndex = GadgetComboBoxAddEntry(m_side, TheGameText->fetch("GUI:Random"), def->getColor());
	GadgetComboBoxSetItemData(m_side, newIndex, (void *)PLAYERTEMPLATE_RANDOM);

	std::set<AsciiString> seenSides;

	Int entryToSelect = 0;

	for (Int c = 0; c < numPlayerTemplates; ++c)
	{
		const PlayerTemplate *fac = ThePlayerTemplateStore->getNthPlayerTemplate(c);
		if (!fac)
			continue;
		if (!fac->m_playableSide)
			continue;
		KEEP_USE(c)

		AsciiString side;
		side.format("SIDE:%s", fac->getSide().str());
		if (isNewSide(seenSides, side))
		{
			if (!li || ladderAllowsSide(li, fac->getSide()))
			{
				seenSides.insert(side);
				newIndex = GadgetComboBoxAddEntry(m_side, TheGameText->fetch(side), def->getColor());
				GadgetComboBoxSetItemData(m_side, newIndex, (void *)c);
				if (c == favSide)
					entryToSelect = newIndex;
			}
		}
	}
	seenSides.clear();

	GadgetComboBoxSetSelectedPos(m_side, entryToSelect);
	if (li && li->randomFactions)
		m_side->winEnable(false);
	else
		m_side->winEnable(true);
	return true;
}
