// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/stringbaseunicode
// stlport

// W3DDisplay::gatherAnimationDebuggingInfo (0x006F2CC0, 3881 bytes): fills the
// twenty-five animation debug display strings. The statements follow the BFME 2
// version of the method; the class views below model only what the body reads.
// The module loop reads each entry into a local for its end test, which fixes
// the registers of the loop.
#define _STLP_NO_EXCEPTIONS 1

#include <wchar.h>
#include "ascii_string.h"
#include "Common/UnicodeString.h"
#include <vector>
#include <bitset>
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../../../GameEngine/Source/Common/Thing/GameLogicObjectLookup.h"

template <>
inline void StringBase<wchar_t>::concat(const wchar_t *text)
{
	concat(text, (int)wcslen(text));
}

template <typename T>
inline bool StringBase<T>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

inline UnicodeString::~UnicodeString()
{
	((StringBase<wchar_t> *)this)->releaseBuffer();
}

class GameFont;
class Object;
class Drawable;

class FontLibrary
{
public:
	GameFont *getFont(AsciiString *name, Real size, Bool bold);
};

extern FontLibrary *TheFontLibrary;

struct FontDesc
{
	AsciiString name;
	Int size;
	Bool bold;
};

class GlobalLanguage
{
public:
	unsigned char m_unmodelled00[0xC4];
	FontDesc m_nativeDebugDisplay;
};

extern GlobalLanguage *TheGlobalLanguageData;

class DisplayString
{
public:
	virtual ~DisplayString();
	virtual void setText(UnicodeString text);
	virtual UnicodeString getText();
	virtual Int getTextLength();
	virtual void notifyTextChanged();
	virtual void reset();
	virtual void setFont(GameFont *font);
};

class DisplayStringManager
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
	virtual DisplayString *newDisplayString();
};

extern DisplayStringManager *TheDisplayStringManager;

class Keyboard
{
public:
	bool isCtrl();
	bool isShift();
};

extern Keyboard *TheKeyboard;

class GameClient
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
	virtual Drawable *findDrawableByID(Int id);
};

extern GameClient *TheGameClient;

class InGameUI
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
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void slotD4();
	virtual void slotD8();
	virtual void slotDC();
	virtual void slotE0();
	virtual void slotE4();
	virtual void slotE8();
	virtual void slotEC();
	virtual Int getSelectCount();
	virtual void slotF4();
	virtual void slotF8();
	virtual void slotFC();
	virtual void slot100();
	virtual Drawable *getFirstSelectedDrawable();
	virtual void slot108();
	virtual void slot10C();
	virtual void slot110();
	virtual void slot114();
	virtual void slot118();
	virtual void slot11C();
	virtual void slot120();
	virtual void slot124();
	virtual void slot128();
	virtual void slot12C();
	virtual void slot130();
	virtual void slot134();
	virtual void slot138();
	virtual void slot13C();
	virtual void slot140();
	virtual void slot144();
	virtual void slot148();
	virtual Int getMousedOverDrawableID();
};

extern InGameUI *TheInGameUI;

class GlobalData;
extern GlobalData *TheWritableGlobalData;

// The global data field this body reads.
struct Rva006F2CC0GlobalData
{
	unsigned char m_unmodelled000[0xA98];
	Int m_animDebugMode;
};

extern GameLogic *TheGameLogic;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
void setFPMode();
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *, const char *, ...);

// The game logic fields this body reads.
struct Rva006F2CC0GameLogic
{
	unsigned char m_unmodelled000[0x3C];
	UnsignedInt m_frame;
	unsigned char m_unmodelled040[0x10C - 0x40];
	Int m_gameMode;
	unsigned char m_unmodelled110[0x1A0 - 0x110];
	Int m_logicDepth;

	UnsignedInt getFrame() const { return m_frame; }
	bool isInMultiplayerGame() const { return m_gameMode == 1 || m_gameMode == 5; }
};

static inline Rva006F2CC0GameLogic *gameLogic()
{
	return (Rva006F2CC0GameLogic *)TheGameLogic;
}

const char *g_Va012BAA1C[4] =	// animation debug mode names
{
	"ANIMATION_FILE", "MODEL_CONDITION_STATES", "MODEL_ANIM_STATE", 0,
};
const char *g_Va012AD574[8] =	// weapon status names
{
	"READY_TO_FIRE", "OUT_OF_AMMO", "BETWEEN_FIRING_SHOTS", "RELOADING_CLIP",
	"PRE_ATTACK", "FIRING", "IN_FOLLOW_THRU", 0,
};
extern const char *const TheWeaponSlotTypeNames[];

class Rva006EFF30
{
public:
	void buildDescription(AsciiString *str, const Rva006EFF30 &other, bool includeSame, int perLine) const;
};

template <unsigned int N>
class BitFlags
{
public:
	void buildDescription(AsciiString *str, int perLine) const;
	void buildDifference(AsciiString *str, const BitFlags &other, bool includeSame, int perLine) const
	{
		((const Rva006EFF30 *)this)->buildDescription(str, *(const Rva006EFF30 *)&other, includeSame, perLine);
	}
	__forceinline bool operator==(const BitFlags &other) const
	{
		for (unsigned int i = 0; i < (N + 31) / 32; ++i)
			if (m_bits._M_w[i] != other.m_bits._M_w[i])
				return false;
		return true;
	}

	_STL::bitset<N> m_bits;
};

// One history record.
struct Rva006F2C70Element
{
	AsciiString m_animationName;
	AsciiString m_animationDetails;
	BitFlags<304> m_conditionFlags;
	Int m_firstFrame;
	Int m_lastFrame;

	Rva006F2C70Element() {}
	Rva006F2C70Element(const Rva006F2C70Element &other);
};

// The ledger rows this record's copy constructor (0x006EE740) as SubtitleEntry
// and pins its range copy (ILT 0x0001DC23) as Gen006EDEA0. These two forwards
// keep the calls on the recorded names.
class SubtitleEntry
{
public:
	SubtitleEntry(const SubtitleEntry &other);

private:
	unsigned char m_unmodelled00[sizeof(Rva006F2C70Element)];
};

struct Gen006EDEA0;

namespace _STL
{
template <>
inline void _Construct(Rva006F2C70Element *place, const Rva006F2C70Element &value)
{
	new (place) SubtitleEntry((const SubtitleEntry &)value);
}

template <>
Gen006EDEA0 *__copy(Gen006EDEA0 *first, Gen006EDEA0 *last, Gen006EDEA0 *result,
	const random_access_iterator_tag &tag, int *distance);

template <>
inline Rva006F2C70Element *__copy(Rva006F2C70Element *first, Rva006F2C70Element *last,
	Rva006F2C70Element *result, const random_access_iterator_tag &tag, int *distance)
{
	return (Rva006F2C70Element *)__copy((Gen006EDEA0 *)first, (Gen006EDEA0 *)last,
		(Gen006EDEA0 *)result, tag, distance);
}
}

typedef _STL::vector<Rva006F2C70Element> AnimHistory;

class ContainModule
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
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void slotD4();
	virtual void slotD8();
	virtual void slotDC();
	virtual void slotE0();
	virtual void slotE4();
	virtual void slotE8();
	virtual void slotEC();
	virtual void slotF0();
	virtual Object *getContainedObject();
};

class Rva00034045NameAccessor
{
public:
	AsciiString getName() const;
};

class ThingTemplate;

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

class Rva006F2CC0ThingTemplate
{
public:
	const Rva006F2CC0ThingTemplate *getFinalOverride() const
	{
		if (this && m_nextOverride)
			return (const Rva006F2CC0ThingTemplate *)((const Overridable *)m_nextOverride)->getFinalOverride();
		return this;
	}
	const AsciiString &getName() const { return getFinalOverride()->m_nameString; }

	void *m_vtable;
	Rva006F2CC0ThingTemplate *m_nextOverride;
	unsigned char m_unmodelled08[0x18];
	AsciiString m_nameString;
};

enum WeaponSlotType { PRIMARY_WEAPON };
enum WeaponStatus { READY_TO_FIRE };

class Weapon
{
public:
	float getPercentReadyToFire() const;
	WeaponStatus getStatus() const;

	WeaponStatus computeStatus() const { return bfmeComputeStatus(0); }

private:
	WeaponStatus bfmeComputeStatus(bool *cacheStatus) const;

public:
	unsigned int m_unmodelled00;
	Rva00034045NameAccessor *m_template;
	unsigned char m_unmodelled08[0x10];
	UnsignedInt m_whenWeCanFireAgain;
};

class Object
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
	virtual Drawable *getDrawable();
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	void *unidentified_001BFE20() const;
	ContainModule *getContain() const { return (ContainModule *)unidentified_001BFE20(); }
	Int getID() const { return m_id; }

	unsigned char m_unmodelled04[0x70];
	Int m_id;
};

class DrawInterface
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
	virtual Int getAnimationCount();
	virtual AsciiString getAnimationName(Int index);
	virtual void getAnimationDescription(Int index, AsciiString *description, AsciiString *details);
	virtual const char *getModelName();
};

class DrawModule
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
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual DrawInterface *getDrawInterface();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void buildSubObjectDescription(AsciiString *str, Int perLine);
};

class Drawable
{
public:
	void **getDrawModules();

	void *m_vtable;
	const Rva006F2CC0ThingTemplate *m_template;
	unsigned char m_unmodelled008[0xFC - 8];
	Object *m_object;
	unsigned char m_unmodelled100[0x250 - 0x100];
	BitFlags<304> m_conditionFlags;
};

enum { ANIM_DEBUG_LINES = 25 };

class W3DDisplay
{
protected:
	void gatherAnimationDebuggingInfo();

private:
	unsigned char m_unmodelled000[0x1C8];
	DisplayString *m_animDebugStrings[ANIM_DEBUG_LINES];
};

static inline void enterLogic(Rva006F2CC0GameLogic *logic)
{
	Int *depth = &logic->m_logicDepth;
	if (*depth == 0)
		setFPMode();
	++*depth;
}

void W3DDisplay::gatherAnimationDebuggingInfo()
{
	static Int s_mode;
	static Int s_prevID;
	static Int s_lockedID;
	static AnimHistory s_history;
	UnicodeString text;
	AsciiString description;
	Rva006F2C70Element current;
	WeaponSlotType slot;

	if (m_animDebugStrings[0] == 0)
	{
		GameFont *font;
		if (TheGlobalLanguageData && !TheGlobalLanguageData->m_nativeDebugDisplay.name.isEmpty())
		{
			font = TheFontLibrary->getFont(&TheGlobalLanguageData->m_nativeDebugDisplay.name,
				(Real)TheGlobalLanguageData->m_nativeDebugDisplay.size, TheGlobalLanguageData->m_nativeDebugDisplay.bold);
		}
		else
		{
			AsciiString fixedSys("FixedSys");
			font = TheFontLibrary->getFont(&fixedSys, 8.0f, false);
		}
		for (Int i = 0; i < ANIM_DEBUG_LINES; ++i)
		{
			if (m_animDebugStrings[i] == 0)
			{
				m_animDebugStrings[i] = TheDisplayStringManager->newDisplayString();
				m_animDebugStrings[i]->setFont(font);
			}
		}
	}

	text.format(UnicodeString(L"ANIMATION STATE DEBUGGER: History based on %S changes. (shift+w toggles)"),
		g_Va012BAA1C[((Rva006F2CC0GlobalData *)TheWritableGlobalData)->m_animDebugMode]);
	m_animDebugStrings[0]->setText(text);

	Object *object = 0;
	Drawable *drawable;
	if (TheKeyboard->isCtrl() || TheKeyboard->isShift())
	{
		drawable = TheGameClient->findDrawableByID(TheInGameUI->getMousedOverDrawableID());
		if (drawable)
		{
			object = drawable->m_object;
			s_lockedID = 0;
			if (object && TheKeyboard->isCtrl())
				s_lockedID = object->getID();
		}
	}
	if (s_lockedID && TheGameLogic->findObjectByID(s_lockedID))
	{
		object = TheGameLogic->findObjectByID(s_lockedID);
		if (object)
			drawable = object->getDrawable();
	}
	else
	{
		s_lockedID = 0;
		if (TheInGameUI->getSelectCount() != 1)
		{
			drawable = TheGameClient->findDrawableByID(TheInGameUI->getMousedOverDrawableID());
			if (drawable)
				object = drawable->m_object;
		}
		else
		{
			drawable = TheInGameUI->getFirstSelectedDrawable();
			object = drawable->m_object;
			if (object)
			{
				ContainModule *contain = object->getContain();
				if (contain)
				{
					object = contain->getContainedObject();
					if (object)
						drawable = object->getDrawable();
				}
			}
		}
	}
	if (!object || !drawable)
	{
		text.format(UnicodeString(L""));
		for (Int j = 1; j < ANIM_DEBUG_LINES; ++j)
			m_animDebugStrings[j]->setText(text);
		s_prevID = 0;
		s_history.erase(s_history.begin(), s_history.end());
		s_mode = ((Rva006F2CC0GlobalData *)TheWritableGlobalData)->m_animDebugMode;
		return;
	}

	if (TheGameLogic->findObjectByID(s_prevID) != object || s_mode != ((Rva006F2CC0GlobalData *)TheWritableGlobalData)->m_animDebugMode)
	{
		s_prevID = object->getID();
		s_history.clear();
		s_mode = ((Rva006F2CC0GlobalData *)TheWritableGlobalData)->m_animDebugMode;
	}

	{
		DrawModule **module = 0;
		DrawInterface *drawInterface = 0;
		DrawModule **modules = (DrawModule **)drawable->getDrawModules();
		DrawInterface *fallback = 0;
		if (modules)
		{
			DrawModule *drawModule;
			for (module = modules; (drawModule = *module) != 0; ++module)
			{
				drawInterface = (*module)->getDrawInterface();
				if (drawInterface)
				{
					if (drawInterface->getAnimationCount() > 0)
						break;
					fallback = drawInterface;
				}
			}
		}
		if (!drawInterface)
			drawInterface = fallback;
		const char *modelName = 0;
		if (drawInterface)
			modelName = drawInterface->getModelName();
		text.format(UnicodeString(L"LOCKED Object: %S (ID:%d) %S"), drawable->m_template->getName().str(), object->getID(), modelName ? modelName : "n/a");
		if (s_lockedID)
			text.concat(L" -- release by Shift+mousing over any object");
		m_animDebugStrings[1]->setText(text);

		Weapon *weapon = object->getCurrentWeapon(&slot);
		if (weapon)
		{
			UnsignedInt nextShot = weapon->m_whenWeCanFireAgain;
			Int percent = (Int)(weapon->getPercentReadyToFire() * 100.0f);
			WeaponStatus status;
			if (gameLogic()->isInMultiplayerGame())
			{
				status = weapon->computeStatus();
			}
			else
			{
				enterLogic(gameLogic());
				if (TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck, "POTENTIAL DESYNC: Forced into EnterLogic State. (W3DDisplay::gatherAnimationDebuggingInfo)");
				status = weapon->getStatus();
				--gameLogic()->m_logicDepth;
				if (TheCRCParameterCheck)
					bfmeRetailCritterDesyncLog(TheCRCParameterCheck, "LeaveLogic() called.");
			}
			text.format(UnicodeString(L"Weapon: %S(%S), NextShot:%d(%d%%), Status:%S"), weapon->m_template->getName().str(),
				TheWeaponSlotTypeNames[slot], nextShot, percent, g_Va012AD574[status]);
			m_animDebugStrings[2]->setText(text);
		}
		else
		{
			text.format(UnicodeString(L"Weapon: n/a"), drawable->m_template->getName().str(), object->getID());
			m_animDebugStrings[2]->setText(text);
		}

		current.m_firstFrame = current.m_lastFrame = gameLogic()->getFrame();
		text.format(UnicodeString(L"CURRENT Frame: %d"), current.m_firstFrame);
		m_animDebugStrings[3]->setText(text);

		if (drawInterface && *module)
		{
			(*module)->buildSubObjectDescription(&description, 4);
			text.format(UnicodeString(L"SubObject Statii: (%S)"), description.str());
			m_animDebugStrings[4]->setText(text);
			Int count = drawInterface->getAnimationCount();
			if (count >= 1)
			{
				current.m_animationName = drawInterface->getAnimationName(0);
				drawInterface->getAnimationDescription(0, &description, &current.m_animationDetails);
				if (count >= 2)
					text.format(UnicodeString(L"Blending From: %S"), description.str());
				else
					text.format(UnicodeString(L"CURRENT Animation: %S"), description.str());
				m_animDebugStrings[6]->setText(text);
				text.format(UnicodeString(L"%S"), current.m_animationDetails.str());
				m_animDebugStrings[5]->setText(text);
			}
			else
			{
				text.format(UnicodeString(L"CURRENT Animation: Doesn't have one!"));
				m_animDebugStrings[6]->setText(text);
			}
			if (count >= 2)
			{
				current.m_animationName = drawInterface->getAnimationName(1);
				drawInterface->getAnimationDescription(1, &description, &current.m_animationDetails);
				text.format(UnicodeString(L"Blending To: %S"), description.str());
				m_animDebugStrings[7]->setText(text);
				text.format(UnicodeString(L"%S"), current.m_animationDetails.str());
				m_animDebugStrings[5]->setText(text);
			}
			else
			{
				text.format(UnicodeString(L"No blend in progress"));
				m_animDebugStrings[7]->setText(text);
			}
		}
	}

	current.m_conditionFlags = drawable->m_conditionFlags;
	current.m_conditionFlags.buildDescription(&description, 4);
	text.format(UnicodeString(L"CURRENT ModelConditionFlags: (%S)"), description.str());
	m_animDebugStrings[8]->setText(text);

	if (s_history.size() == 0)
	{
		s_history.push_back(current);
	}
	else
	{
		switch (((Rva006F2CC0GlobalData *)TheWritableGlobalData)->m_animDebugMode)
		{
		case 2:
		{
			Rva006F2C70Element &last = s_history[s_history.size() - 1];
			if (last.m_animationDetails.compare(current.m_animationDetails) == 0)
				last.m_lastFrame = current.m_lastFrame;
			else
				s_history.push_back(current);
			break;
		}
		case 1:
		{
			Rva006F2C70Element &last = s_history[s_history.size() - 1];
			if (last.m_conditionFlags == current.m_conditionFlags)
				last.m_lastFrame = current.m_lastFrame;
			else
				s_history.push_back(current);
			break;
		}
		case 0:
		{
			Rva006F2C70Element &last = s_history[s_history.size() - 1];
			if (last.m_animationName.compare(current.m_animationName) == 0)
				last.m_lastFrame = current.m_lastFrame;
			else
				s_history.push_back(current);
			break;
		}
		}
	}

	{
		Int size = s_history.size();
		if (size > 1)
		{
			Rva006F2C70Element *last = &s_history[size - 1];
			Rva006F2C70Element *previousRecord = &s_history[size - 2];
			last->m_conditionFlags.buildDifference(&description, previousRecord->m_conditionFlags, false, 4);
			text.format(UnicodeString(L"CURRENT Delta ConditionFlags: %S\n"), description.str());
			m_animDebugStrings[9]->setText(text);
			for (Int i = 0; i < 5; ++i)
			{
				Int index = size - i - 2;
				Int previous = size - i - 3;
				if (previous < 0)
				{
					text.format(UnicodeString(L""));
					m_animDebugStrings[10 + 3 * i]->setText(text);
					m_animDebugStrings[11 + 3 * i]->setText(text);
					m_animDebugStrings[12 + 3 * i]->setText(text);
				}
				else
				{
					if (i == 4)
					{
						Rva006F2C70Element &old = s_history[index];
						text.format(UnicodeString(L"OLDEST Frame %d-%d: %S"), old.m_firstFrame, old.m_lastFrame, old.m_animationDetails.str());
						m_animDebugStrings[22]->setText(text);
						text.format(UnicodeString(L"OLDEST Animation: %S"), old.m_animationName.str());
						m_animDebugStrings[23]->setText(text);
						old.m_conditionFlags.buildDescription(&description, 4);
						text.format(UnicodeString(L"OLDEST ModelConditionFlags: (%S)\n"), description.str());
						m_animDebugStrings[24]->setText(text);
					}
					else
					{
						Rva006F2C70Element &old = s_history[index];
						text.format(UnicodeString(L"OLD Frame %d-%d: %S"), old.m_firstFrame, old.m_lastFrame, old.m_animationDetails.str());
						m_animDebugStrings[10 + 3 * i]->setText(text);
						text.format(UnicodeString(L"OLD Animation: %S"), old.m_animationName.str());
						m_animDebugStrings[11 + 3 * i]->setText(text);
						Rva006F2C70Element &older = s_history[previous];
						old.m_conditionFlags.buildDifference(&description, older.m_conditionFlags, false, 4);
						text.format(UnicodeString(L"OLD Delta ConditionFlags: (%S)\n"), description.str());
						m_animDebugStrings[12 + 3 * i]->setText(text);
					}
				}
			}
		}
		else
		{
			text.format(UnicodeString(L"Delta ModelConditions: n/a"));
			m_animDebugStrings[9]->setText(text);
		}
	}
}
