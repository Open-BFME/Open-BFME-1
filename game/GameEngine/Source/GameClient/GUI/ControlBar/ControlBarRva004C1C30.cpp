// cl: /DNDEBUG /DWIN32 /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail 0x004C1C30, 4,289 bytes, ret 16: slot 3 (+0x0C) of the adapter table
// 0x010FD964 whose constructor call is in ControlBarRva004C1B60.cpp. The caller
// 0x004C1320 passes four empty strings and the body fills the title, the cost,
// the command point cost and the description of a command button's help box.
// BFME 2 returns the same four strings from one content object; the statement
// order here follows its reconstruction. The method keeps its address.
#include <wchar.h>
#include <vector>
#include <list>
#include "ascii_string.h"
#include "unicode_string.h"

template <> inline bool StringBase<unsigned short>::isEmpty() const
{
	return !m_data || m_data->length == 0;
}
template <> inline bool StringBase<char>::isEmpty() const
{
	return !m_data || m_data->length == 0;
}
template <> inline void StringBase<unsigned short>::concat(const unsigned short *s)
{
	concat(s, s ? wcslen(s) : 0);
}
template <> inline void StringBase<unsigned short>::concat(const StringBase<unsigned short> &s)
{
	concat(s.str(), s.getLength());
}

inline UnicodeString::UnicodeString()
{
	m_text = 0;
}
inline UnicodeString::UnicodeString(const wchar_t *s)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(s);
}
inline UnicodeString::UnicodeString(const UnicodeString &s)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&s);
}
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}
inline UnicodeString &UnicodeString::operator+=(const UnicodeString &s)
{
	((StringBase<unsigned short> *)this)->concat(*(const StringBase<unsigned short> *)&s);
	return *this;
}
inline UnicodeString &UnicodeString::operator+=(const wchar_t *s)
{
	((StringBase<unsigned short> *)this)->concat(s);
	return *this;
}
inline bool operator!=(const UnicodeString &a, const UnicodeString &b)
{
	return a.compare(b) != 0;
}
inline UnicodeString &UnicodeString::operator=(const UnicodeString &s)
{
	((StringBase<unsigned short> *)this)->set(*(const StringBase<unsigned short> *)&s);
	return *this;
}

class Player;
class ThingTemplate;
class UpgradeTemplate;
class Object;
class GameWindow;
class CommandButton;
enum ScienceType { SCIENCE_INVALID = -1 };
typedef std::vector<ScienceType> Rva004C1C30Vector;
class CountermeasuresBehaviorInterface;
class StructureCompletionInterface {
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
    virtual float slot2C(Player *);
};
class Rva004C1C30Body {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual float slot14();
};
class ProductionUpdateInterface {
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
    virtual int getProductionCount();
};
struct Rva004C1C30Drawable {
    Object *getObject() const { return object; }
    char prefix[0xFC]; Object *object;
};
struct Rva004C1C30Node { Rva004C1C30Node *next, *previous; Rva004C1C30Drawable *drawable; };
struct Rva004C1C30List { Rva004C1C30Node *sentinel; };
struct Rva004C1C30UI {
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
    virtual int slotF0();
    virtual void slotF4();
    virtual void slotF8();
    virtual const std::list<Rva004C1C30Drawable *> *slotFC();
    virtual void slot100();
    virtual Rva004C1C30Drawable *slot104();
};
class InGameUI;
extern InGameUI *TheInGameUI;
struct Energy { int getProduction() const { return production; } int getConsumption() const { return consumption; } int prefix, production, consumption; };
class Player {
public:
    bool hasScience(ScienceType) const;
    bool isScienceDisabled(ScienceType) const;
    bool isScienceHidden(ScienceType) const;
    bool hasUpgradeComplete(const UpgradeTemplate *) const;
    bool hasUpgradeInProduction(const UpgradeTemplate *);
    char prefix[0xA4]; Energy energy;
    Energy *getEnergy() { return &energy; }
};
extern "C" void __identifier("?bfmePickRV@BfmeThingRV@@QAEPAVBfmeMemberRV@@XZ")() throw(...);
class PlayerList {
public:
    __forceinline Player *rva000DF860()
    {
        union { void (*symbol)(); Player * (PlayerList::*member)(); } call;
        call.symbol = &__identifier("?bfmePickRV@BfmeThingRV@@QAEPAVBfmeMemberRV@@XZ");
        return (this->*call.member)();
    }
    Player *peekLocalPlayer() const { return localPlayer; }
    void *vtable; char prefix[8]; Player *localPlayer;
};
extern PlayerList *ThePlayerList;
extern "C" void __identifier("?bfmeGo980A@BfmeA980@@QAEPAXH@Z")() throw(...);
class Rva000F9450Value {
public:
    void *rva000F9450(int);
    __forceinline int rva000F9570(int a1)
    {
        union { void (*symbol)(); int (Rva000F9450Value::*member)(int); } call;
        call.symbol = &__identifier("?bfmeGo980A@BfmeA980@@QAEPAXH@Z");
        return (this->*call.member)(a1);
    }
};
struct Rva004C1C30PlayerView { char prefix[0x684]; Rva000F9450Value values; };
struct Rva004C1C30Hero {
    const AsciiString &getName() const { return templateName; }
    AsciiString templateName; char prefix[8]; int valueC; char middle[0x28]; bool byte38; bool isByte38() const { return byte38; } int getValueC() const { return valueC; }
};
class ThingFactory {
public:
    const ThingTemplate *findTemplate(const AsciiString &);
};
extern ThingFactory *TheThingFactory;
class ProductionPrerequisite {
public:
    UnicodeString getRequiresList(const Player *) const;
    char prefix[0x24];
};
extern "C" void __identifier("?take@Rva0013E470@@QAE_NAAVRva00630D00UStr@@@Z")() throw(...);
extern "C" void __identifier("?take@Rva0013E4A0@@QAE_NAAVRva00630D00UStr@@@Z")() throw(...);
extern "C" void __identifier("?take@Rva0013E4D0@@QAE_NAAVRva0036CA00Str@@@Z")() throw(...);
class ThingTemplate {
public:
    int calcCostToBuild(const Player *, int) const;
    __forceinline bool rva0013E4D0(AsciiString &a1) const
    {
        union { void (*symbol)(); bool (ThingTemplate::*member)(AsciiString &) const; } call;
        call.symbol = &__identifier("?take@Rva0013E4D0@@QAE_NAAVRva0036CA00Str@@@Z");
        return (this->*call.member)(a1);
    }
    __forceinline bool rva0013E470(UnicodeString &a1) const
    {
        union { void (*symbol)(); bool (ThingTemplate::*member)(UnicodeString &) const; } call;
        call.symbol = &__identifier("?take@Rva0013E470@@QAE_NAAVRva00630D00UStr@@@Z");
        return (this->*call.member)(a1);
    }
    __forceinline bool rva0013E4A0(UnicodeString &a1) const
    {
        union { void (*symbol)(); bool (ThingTemplate::*member)(UnicodeString &) const; } call;
        call.symbol = &__identifier("?take@Rva0013E4A0@@QAE_NAAVRva00630D00UStr@@@Z");
        return (this->*call.member)(a1);
    }
    const UnicodeString &getDisplayName() const { return m_displayName; }
    char prefix[0xC]; UnicodeString m_displayName;
    char middle10[0xD8 - 0x10]; unsigned fieldD8; char middle[0x2C4 - 0xDC];
    std::vector<ProductionPrerequisite> m_prereqInfo;
    char suffix[0x4B4 - 0x2D0]; int commandPoints;
    int getPrereqCount() const { return m_prereqInfo.size(); }
    const ProductionPrerequisite *getNthPrereq(int index) const { return m_prereqInfo.begin() + index; }
};
class UpgradeTemplate {
public:
    int calcCostToBuild(Player *, const ThingTemplate *) const;
};

class Overridable {
public:
    Overridable *friend_getFinalOverride();
    const Overridable *getFinalOverride() const { if (m_nextOverride) return m_nextOverride->getInner(); return this; }
    const Overridable *getInner() const { if (m_nextOverride) return m_nextOverride->friend_getFinalOverride(); return this; }
    void *vtable; Overridable *m_nextOverride;
};
class Rva004C1C30PowerData : public Overridable {
public:
    ScienceType getRequiredScience() const { return ((const Rva004C1C30PowerData *)getFinalOverride())->science; }
    char middle[0x14]; ScienceType science;
};
typedef Rva004C1C30PowerData Rva004C1C30SpecialPower;
struct CommandButton {
    const UpgradeTemplate *getNeededUpgrade() const { return neededUpgrade; }
    const Rva004C1C30SpecialPower *getSpecialPowerTemplate() const { return specialPower; }
    const Rva004C1C30Vector &getScienceVec() const { return science; }
    const ThingTemplate *getThingTemplate() const;
    int getCommandType() const { return command; }
    unsigned getOptions() const { return options; }
    const UpgradeTemplate *getUpgradeTemplate() const { return upgradeTemplate; }
    const AsciiString &getPurchasedLabel() const { return purchasedLabel; }
    const AsciiString &getConflictingLabel() const { return conflictingLabel; }
    const AsciiString &getTextLabel() const;
    const AsciiString &getDescriptionLabel() const;
    char prefix[0x10]; int command; int next; unsigned options;
    ThingTemplate *thingTemplate; UpgradeTemplate *upgradeTemplate; UpgradeTemplate *neededUpgrade;
    char middle24[0x34 - 0x28]; Rva004C1C30SpecialPower *specialPower;
    char middle38[0x5C - 0x38]; AsciiString purchasedLabel, conflictingLabel, lacksPrerequisiteLabel;
    char middle68[0x84 - 0x68]; Rva004C1C30Vector science;
    char middle90[0xA0 - 0x90]; int heroIndex;
};
class Rva0036E420Castle {
public:
    bool canUnpack(bool);
};
class CastleBehavior {
public:
    unsigned getUnpackCost(Player *) const;
};
class Module;
class NameKeyGenerator {
public:
    int nameToKey(const char *);
};
extern NameKeyGenerator *TheNameKeyGenerator;
class Object {
public:
    Player *getControllingPlayer() const;
    // 0x001BF670; the interface it returns is viewed as StructureCompletionInterface here.
    const CountermeasuresBehaviorInterface *getCountermeasuresBehaviorInterface() const;
    bool isFactionStructure() const;
    ProductionUpdateInterface *getProductionUpdateInterface();
    bool hasUpgrade(const UpgradeTemplate *) const;
    bool affectedByUpgrade(const UpgradeTemplate *) const;
    Module *findModule(int) const;
    char prefix[0x200]; Rva004C1C30Body *body;
    Rva004C1C30Body *getBodyModule() const { return body; }
};
class UpgradeCenter {
public:
    bool canAffordUpgrade(Player *, const UpgradeTemplate *, const ThingTemplate *, bool) const;
};
extern UpgradeCenter *TheUpgradeCenter;
class ScienceStore {
public:
    bool playerHasRootPrereqsForScience(const Player *, ScienceType) const;
    int getSciencePurchaseCost(ScienceType) const;
};
extern ScienceStore *TheScienceStore;
class GameTextInterface {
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
    virtual UnicodeString fetch(const char *, bool * = 0);
    virtual UnicodeString fetch(AsciiString, bool * = 0);
};
extern GameTextInterface *TheGameText;
class GameWindowManager {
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
    virtual GameWindow *winGetWindowFromId(GameWindow *, int);
};
extern GameWindowManager *TheWindowManager;
struct Rva004C1C30Layout { GameWindow *getFirstWindow() const { return first; } char prefix[8]; GameWindow *first; };
class ControlBar {
public:
    char prefix[0x278]; Rva004C1C30Layout *m_buildToolTipLayout;
};
class Rva004C1B60Adapter {
public:
    virtual ~Rva004C1B60Adapter();
    virtual void slot04();
    virtual void slot08();
    virtual void rva004C1C30(UnicodeString &, UnicodeString &, UnicodeString &, UnicodeString &);
    ControlBar *m_owner; GameWindow *m_window; CommandButton *m_data;
};

// Both checks compile to nothing. They stand for retail's empty release checks:
// the compiler orders the operands of one address in the prerequisite loop by
// how much of the function it has read, and needs these two calls for that.
static inline void checkHelpText(const UnicodeString &text)
{
	text.isEmpty();
	text.str();
}
static inline void checkHelpText(const UnicodeString &title, const UnicodeString &cost, const UnicodeString &time, const UnicodeString &description)
{
	checkHelpText(title);
	checkHelpText(cost);
	checkHelpText(time);
	checkHelpText(description);
}

void Rva004C1B60Adapter::rva004C1C30(UnicodeString &title, UnicodeString &cost, UnicodeString &time, UnicodeString &description)
{
	Rva004C1C30Drawable *draw = ((Rva004C1C30UI *)TheInGameUI)->slot104();
	Object *obj = draw ? draw->object : 0;
	Player *localPlayer = ThePlayerList->rva000DF860();
	Player *player = obj ? obj->getControllingPlayer() : localPlayer;

	UnicodeString requiresList = UnicodeString::TheEmptyString;
	UnicodeString requiresString;
	bool firstRequirement = true;
	bool fireScienceButton = false;
	checkHelpText(title, cost, time, description);

	if (m_data)
	{
		const ThingTemplate *thing = m_data->getThingTemplate();
		const UpgradeTemplate *upgrade = m_data->getUpgradeTemplate();
		ScienceType science = SCIENCE_INVALID;

		if (m_data->getScienceVec().size() > 1)
		{
			for (int i = 0; i < m_data->getScienceVec().size(); ++i)
			{
				science = m_data->getScienceVec()[i];

				if (m_data->getCommandType() != 0x18)
				{
					if (player && !player->hasScience(science) && i > 0)
					{
						//If we're not looking at a command button that purchases a science, then
						//it means we are looking at a command button that can USE the science. This
						//means we want to get the description for the previous science -- the one
						//we can use, not purchase!
						science = m_data->getScienceVec()[i - 1];
					}

					//Now that we got the science for the button that executes the science, we need
					//to generate a simpler help text!
					fireScienceButton = true;

					break;
				}
				else if (player && !player->hasScience(science))
				{
					//Purchase science case. The first science we run into that we don't have, that's the
					//one we'll want to show!
					break;
				}
			}
		}
		else if (m_data->getScienceVec().size() == 1)
		{
			science = m_data->getScienceVec()[0];
		}
		bool isUnitBuild = m_data->getCommandType() == 5 || m_data->getCommandType() == 6 || m_data->getCommandType() == 7;

		if (m_data->getCommandType() == 0x31 && obj)
		{
			StructureCompletionInterface *production = (StructureCompletionInterface *)obj->getCountermeasuresBehaviorInterface();
			if (production)
			{
				float costValue = production->slot2C(player);
				bool fullHealth = obj->getBodyModule()->slot14() == 1.0f;
				bool notBusy = !obj->isFactionStructure();
				if (notBusy)
				{
					if (!fullHealth)
						cost.format(TheGameText->fetch("TOOLTIP:Cost", 0), (int)costValue);
				}
				else if (obj->getBodyModule()->slot14() == 0.0f)
				{
					cost.format(TheGameText->fetch("TOOLTIP:Cost", 0), (int)costValue);
				}
			}
		}

		((StringBase<unsigned short> *)&description)->clear();

		if (localPlayer && m_data->getCommandType() == 0x24 && m_data->getSpecialPowerTemplate())
		{
			ScienceType powerScience = m_data->getSpecialPowerTemplate()->getRequiredScience();
			if (powerScience != SCIENCE_INVALID)
			{
				if (localPlayer->isScienceDisabled(powerScience)
					|| localPlayer->isScienceHidden(powerScience)
					|| !TheScienceStore->playerHasRootPrereqsForScience(localPlayer, powerScience))
				{
					description = TheGameText->fetch("TOOLTIP:ScienceDisabled", 0);
				}
			}
		}

		if (description.isEmpty() && !m_data->getDescriptionLabel().isEmpty())
		{
			description = TheGameText->fetch(m_data->getDescriptionLabel(), 0);
			if (obj && upgrade && !player->hasUpgradeInProduction(upgrade) && isUnitBuild)
			{
				ProductionUpdateInterface *queue = obj->getProductionUpdateInterface();
				if (queue && queue->getProductionCount() == 0x14)
				{
					((StringBase<unsigned short> *)&description)->concat(L"\n\n");
					((StringBase<unsigned short> *)&description)->concat(*(const StringBase<unsigned short> *)&TheGameText->fetch("TOOLTIP:TooltipCannotPurchaseBecauseQueueFull", 0));
				}
				else if (!TheUpgradeCenter->canAffordUpgrade(ThePlayerList->peekLocalPlayer(), upgrade, thing, false))
				{
					((StringBase<unsigned short> *)&description)->concat(L"\n\n");
					((StringBase<unsigned short> *)&description)->concat(*(const StringBase<unsigned short> *)&TheGameText->fetch("TOOLTIP:TooltipNotEnoughMoneyToBuild", 0));
				}
			}
		}

		title = TheGameText->fetch(m_data->getTextLabel().str(), 0);

		if (thing && !(upgrade && isUnitBuild) && m_data->getCommandType() != 0x18 && m_data->getCommandType() != 0x32)
		{
			int buildCost = (thing->fieldD8 & 0x10000000) ? 0 : thing->calcCostToBuild(player, -1);
			if (buildCost <= 0)
				cost = TheGameText->fetch("TOOLTIP:CostFree", 0);
			else
				cost.format(TheGameText->fetch("TOOLTIP:Cost", 0), buildCost);

			int buildPoints = thing->commandPoints;
			if (buildPoints > 0)
				time.format(TheGameText->fetch("TOOLTIP:CommandPoints", 0), buildPoints);

			for (int p = 0; p < thing->getPrereqCount(); ++p)
			{
				const ProductionPrerequisite *prereq = thing->getNthPrereq(p);
				requiresString = prereq->getRequiresList(player);
				if (requiresString != UnicodeString::TheEmptyString)
				{
					if (firstRequirement)
						firstRequirement = false;
					else
						requiresList += L", ";
				}
				requiresList += requiresString;
			}

			if (!requiresList.isEmpty())
			{
				UnicodeString requiresFormat = TheGameText->fetch("CONTROLBAR:Requirements", 0);
				requiresList.format(UnicodeString(requiresFormat.str()), requiresList.str());
				if (!description.isEmpty())
					description += L"\n";
				description += requiresList;
			}
		}
		else if (upgrade)
		{
			bool hasUpgrade = false;
			bool canUpgrade = false;
			bool lacksPrereq = false;
			bool isType5 = m_data->getCommandType() == 5;
			bool isType6 = m_data->getCommandType() == 6;
			bool isType7 = m_data->getCommandType() == 7;
			hasUpgrade = player->hasUpgradeComplete(upgrade);

			if (!hasUpgrade && obj)
			{
				if ((m_data->getOptions() & 0x40) && !obj->hasUpgrade(upgrade)
					&& !obj->getControllingPlayer()->hasUpgradeComplete(m_data->getNeededUpgrade()))
				{
					lacksPrereq = true;
				}
				else if (((Rva004C1C30UI *)TheInGameUI)->slotF0() == 1)
				{
					hasUpgrade = obj->hasUpgrade(upgrade);
					if (isType6)
						canUpgrade = !obj->affectedByUpgrade(upgrade);
				}
				else
				{
					hasUpgrade = true;
					canUpgrade = true;
					const std::list<Rva004C1C30Drawable *> *selected = ((Rva004C1C30UI *)TheInGameUI)->slotFC();
					for (std::list<Rva004C1C30Drawable *>::const_iterator it = selected->begin(); it != selected->end(); ++it)
					{
						Rva004C1C30Drawable *selDraw = *it;
						if (selDraw)
						{
							Object *selObj = selDraw->object;
							if (selObj)
							{
								hasUpgrade = hasUpgrade && selObj->hasUpgrade(upgrade);
								canUpgrade = canUpgrade && !selObj->affectedByUpgrade(upgrade);
							}
						}
						if (!hasUpgrade && !canUpgrade)
							break;
					}
				}
			}

			if (lacksPrereq)
			{
				if (!m_data->lacksPrerequisiteLabel.isEmpty())
					description = TheGameText->fetch(m_data->lacksPrerequisiteLabel, 0);
				else
					description = TheGameText->fetch("TOOLTIP:LacksPrerequisiteUpgradeDefault", 0);
			}
			else if (canUpgrade && !hasUpgrade)
			{
				if (!m_data->getConflictingLabel().isEmpty())
					description = TheGameText->fetch(m_data->getConflictingLabel(), 0);
				else
					description = TheGameText->fetch("TOOLTIP:HasConflictingUpgradeDefault", 0);
			}
			else if (hasUpgrade && (isType5 || isType6 || isType7))
			{
				if (!m_data->getPurchasedLabel().isEmpty())
					description = TheGameText->fetch(m_data->getPurchasedLabel(), 0);
				else
					description = TheGameText->fetch("TOOLTIP:AlreadyUpgradedDefault", 0);
			}

			if (!hasUpgrade)
			{
				unsigned int upgradeCost = upgrade->calcCostToBuild(player, thing);
				if (upgradeCost > 0)
					cost.format(TheGameText->fetch("TOOLTIP:Cost", 0), upgradeCost);
			}
		}
		else if (science != SCIENCE_INVALID && !fireScienceButton)
		{
			cost.format(TheGameText->fetch("TOOLTIP:ScienceCost", 0), TheScienceStore->getSciencePurchaseCost(science));
		}
		else if (m_data->getCommandType() == 0x2C)
		{
			int index = m_data->heroIndex;
			Rva000F9450Value *revival = &((Rva004C1C30PlayerView *)player)->values;
			Rva004C1C30Hero *entry = (Rva004C1C30Hero *)revival->rva000F9450(index);
			if (!entry)
				return;

			thing = TheThingFactory->findTemplate(entry->templateName);
			if (thing)
			{
				AsciiString label;
				if (entry->isByte38())
				{
					if (thing->rva0013E4D0(label))
						title.format(TheGameText->fetch("CONTROLBAR:GenericReviveHero", 0), TheGameText->fetch(label, 0).str());
					else
						title.format(TheGameText->fetch("CONTROLBAR:GenericReviveHero", 0), thing->getDisplayName().str());
					if (!thing->rva0013E470(description))
						description = TheGameText->fetch("CONTROLBAR:ToolTipGenericReviveHero", 0);
				}
				else
				{
					if (thing->rva0013E4D0(label))
						title.format(TheGameText->fetch("CONTROLBAR:GenericRecruitHero", 0), TheGameText->fetch(label, 0).str());
					else
						title.format(TheGameText->fetch("CONTROLBAR:GenericRecruitHero", 0), thing->getDisplayName().str());
					if (!thing->rva0013E4A0(description))
						description = TheGameText->fetch("CONTROLBAR:ToolTipGenericRecruitHero", 0);
				}

				((StringBase<unsigned short> *)&description)->concat(L"\n");
				UnicodeString rank;
				rank.format(TheGameText->fetch("APT:RankLabel", 0), entry->valueC);
				((StringBase<unsigned short> *)&description)->concat(*(const StringBase<unsigned short> *)&rank);

				cost.format(TheGameText->fetch("TOOLTIP:Cost", 0), revival->rva000F9570(index));
			}
		}
		else if (m_data->getCommandType() == 0x20 && obj)
		{
			static int castleKey = TheNameKeyGenerator->nameToKey("CastleBehavior");
			Rva0036E420Castle *castle = (Rva0036E420Castle *)obj->findModule(castleKey);
			if (castle && castle->canUnpack(false))
				cost.format(TheGameText->fetch("TOOLTIP:Cost", 0), ((const CastleBehavior *)castle)->getUnpackCost(player));
		}
	}
	else if (m_window)
	{
		if (m_window == TheWindowManager->winGetWindowFromId(m_owner->m_buildToolTipLayout->getFirstWindow(), TheNameKeyGenerator->nameToKey("ControlBar.wnd:MoneyDisplay")))
		{
			title = TheGameText->fetch("CONTROLBAR:Money", 0);
			description = TheGameText->fetch("CONTROLBAR:MoneyDescription", 0);
		}
		else if (m_window == TheWindowManager->winGetWindowFromId(m_owner->m_buildToolTipLayout->getFirstWindow(), TheNameKeyGenerator->nameToKey("ControlBar.wnd:PowerWindow")))
		{
			title = TheGameText->fetch("CONTROLBAR:Power", 0);
			description = TheGameText->fetch("CONTROLBAR:PowerDescription", 0);

			Player *playerToDisplay = ThePlayerList->rva000DF860();
			if (playerToDisplay && playerToDisplay->getEnergy())
			{
				Energy *energy = playerToDisplay->getEnergy();
				description.format(description, energy->getProduction(), energy->getConsumption());
			}
			else
			{
				description.format(description, 0, 0);
			}
		}
		else if (m_window == TheWindowManager->winGetWindowFromId(m_owner->m_buildToolTipLayout->getFirstWindow(), TheNameKeyGenerator->nameToKey("ControlBar.wnd:GeneralsExp")))
		{
			title = TheGameText->fetch("CONTROLBAR:GeneralsExp", 0);
			description = TheGameText->fetch("CONTROLBAR:GeneralsExpDescription", 0);
		}
	}
	checkHelpText(title, cost, time, description);
}
