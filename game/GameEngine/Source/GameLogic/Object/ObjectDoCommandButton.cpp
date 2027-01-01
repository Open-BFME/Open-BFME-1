// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

// BFME Object::doCommandButton (0x001D1020, 2650 bytes with its switch tables, ret 0xC). The third argument
// asks for a voice response; the switch follows the BFME 2 version of the same method
// with BFME 1's command numbers. The class views below model only what the body reads.

#include <list>

#include "../../../Include/Common/ScalarTypes.h"

class Drawable;
class Module;
class Object;
class Player;
class SpecialPowerTemplate;

class CommandOptions
{
public:
	Bool isClear(unsigned int bit) const
	{
		return ((~(m_bits >> bit)) & 1) != 0;
	}

	unsigned int m_bits;
};

#include "../command_source_type.h"

class ThingTemplate
{
public:
	unsigned short getTemplateID() const { return m_templateID; }

private:
	char m_unmodelled000[0x478];
	unsigned short m_templateID;
};

class UpgradeTemplate
{
public:
	int getUpgradeType() const { return m_type; }

private:
	int m_unmodelled00;
	int m_type;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ControlBar.h
class CommandButton
{
public:
	int m_unmodelled00[4];
	int m_commandType;
	int m_unmodelled14;
	CommandOptions m_options;
	int m_unmodelled1C;
	const UpgradeTemplate *m_upgradeTemplate;
	int m_unmodelled24[4];
	const SpecialPowerTemplate *m_specialPowerTemplate;
	int m_unmodelled38[13];
	int m_weaponSlot;
	int m_unmodelled70[12];
	int m_productionIndex;
};

// The two CommandButton helpers this body calls, under their pinned view names.
class Rva0049B2A0
{
public:
	const ThingTemplate *method() const;
};

class Rva0049AEB0
{
public:
	int pick(int currentSlot);
};

#include "../../../../Libraries/Source/math/MathCoord3D.h"

typedef _STL::list<Drawable *> DrawableList;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/CommandXlat.h
class PickAndPlayInfo
{
public:
	PickAndPlayInfo();

	Bool m_air;
	Drawable *m_drawTarget;
	void *m_weaponSlot;
	int m_specialPowerType;
	Coord3D m_position;
	unsigned int m_commandButton;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MessageStream.h
class GameMessage
{
public:
	enum Type
	{
	};

	void appendObjectIDArgument(unsigned int id);
	void appendIntegerArgument(int value);
};

bool pickAndPlayUnitVoiceResponse(const DrawableList *list, GameMessage::Type messageType,
	PickAndPlayInfo *info);

class MessageStream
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
	virtual GameMessage *appendMessage(GameMessage::Type type);
};

extern MessageStream *TheMessageStream;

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
	virtual void slotB8(int unknown);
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
	virtual void slotF4();
	virtual void slotF8();
	virtual const DrawableList *getAllSelectedDrawables() const;
};

extern InGameUI *TheInGameUI;

enum NameKeyType
{
	NAMEKEY_INVALID = 0
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AI.h
class AICommandInterface
{
public:
	void aiIdle(CommandSourceType source);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface
{
private:
	char m_unmodelled00[0x20];

public:
	AICommandInterface m_commandInterface;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	char m_unmodelled00[0x3C];
	unsigned int m_frame;
};

extern GameLogic *TheGameLogic;

class WeaponTemplate
{
public:
	char m_unmodelled000[0x532];
	Bool m_sharesReloadTime;
};

enum WeaponStatus
{
	WEAPON_STATUS_00 = 0
};

class Rva001E1880
{
public:
	void set(unsigned int status);
};

class Weapon
{
public:
	int m_unmodelled00;
	const WeaponTemplate *m_template;
	int m_unmodelled08[4];
	mutable int m_whenWeCanFireAgain;

	friend class Object;

private:
	WeaponStatus bfmeComputeStatus(bool *changed) const;
};

class FiringTracker
{
	friend class Object;

private:
	void coolDown(bool force);
};

class BodyModuleInterface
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
	virtual int getDamageState() const;
};

class ProductionUpdateInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual int requestUniqueUnitID(int productionIndex, int unknown);
	virtual Bool queueUpgrade(const UpgradeTemplate *upgrade, const ThingTemplate *thing);
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual Bool queueCreateUnit(const ThingTemplate *unitType, int productionIndex, int productionID);
};

class CountermeasuresBehaviorInterface;
class StructureCompletionInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10(int unknown);
	virtual void slot14();
	virtual Bool slot18(Player *player);
	virtual Bool slot1C();
};

class Module
{
public:
	virtual ~Module();
};

class CastleBehavior
{
public:
	// Retail passes the caller's command source here unconverted; only its low byte is read.
	Bool isPlayerAllowedToPackOrUnpack(Player *player, Bool fromScript);
	void initiatePack();
	Bool canPlayerAffordUnpack(Player *player) const;
	void initiateUnpack(Bool instant, const ThingTemplate *thing);
};

class Rva0036BA40
{
public:
	bool is();
};

class Rva0036E420Castle
{
public:
	bool canUnpack(bool unknown);
};

class Rva0036BA60Cost;

class Rva0036BA60PurchaseContext
{
public:
	bool canAfford(Player *player, const Rva0036BA60Cost *cost) const;
};

// The gate interface sits in front of the Module base of the gate behaviours.
class GateInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual Bool isOpen();
	virtual void close();
	virtual void open();
	virtual void slot24();
	virtual Bool canBeUsed();
};

class GateBehaviorView : public GateInterface, public Module
{
};

enum ObjectStatusTypes
{
	OBJECT_STATUS_00 = 0
};

enum KindOfType
{
	KINDOF_00 = 0
};

class Thing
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

	Bool isKindOf(KindOfType kind) const;
};

class Rva001CE940Object
{
public:
	void rva001CE940(int flag);
};

class Gen001C9AC0
{
public:
	void handle(int flag);
};

class Rva001CE830Object
{
public:
	void rva001CE830(int flag);
};

class Gen001C9A10
{
public:
	void handle(int flag);
};

extern "C" void __identifier("?bfmeGo916D@BfmeThing916D@@QAEXPAX@Z")() throw(...);
class BfmeX1027
{
public:
	__forceinline void bfmePause1027(int lockType)
	{
		union { void (*symbol)(); void (BfmeX1027::*member)(int); } call;
		call.symbol = &__identifier("?bfmeGo916D@BfmeThing916D@@QAEXPAX@Z");
		(this->*call.member)(lockType);
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public Thing
{
public:
	void doCommandButton(const CommandButton *commandButton, CommandSourceType source,
		Bool playVoiceResponse);
	void doSpecialPower(const SpecialPowerTemplate *specialPower, unsigned int options,
		Bool fromScript);
	void setWeaponLock(int slot, int lockType);
	void bfmeWakeAutoPickup(int stance);
	Object *bfmeResolveMeleeTarget(int unknown);
	Bool testStatusRva001CC880(ObjectStatusTypes status) const;
	Bool hasUpgrade(const UpgradeTemplate *upgrade) const;
	Bool affectedByUpgrade(const UpgradeTemplate *upgrade) const;
	ProductionUpdateInterface *getProductionUpdateInterface();
	// 0x001BF670; the interface it returns is viewed as StructureCompletionInterface here.
	const CountermeasuresBehaviorInterface *getCountermeasuresBehaviorInterface() const;
	Player *getControllingPlayer() const;
	unsigned int getID() const { return m_id; }
	__forceinline Weapon *getCurrentWeapon(int *slot) const
	{
		if (!m_weaponTemplateSet)
			return 0;
		if (slot)
			*slot = m_currentWeapon;
		return m_weapons[m_currentWeapon];
	}

protected:
	Module *findModule(NameKeyType key) const;

private:
	char m_unmodelled004[0x70];
	unsigned int m_id;
	char m_unmodelled078[0x12C];
	int m_disabledMask;
	char m_unmodelled1A8[0x44];
	FiringTracker *m_firingTracker;
	char m_unmodelled1F0[0x10];
	BodyModuleInterface *m_body;
	AIUpdateInterface *m_ai;
	char m_unmodelled208[0x64];
	Weapon *m_weapons[4];
	int m_currentWeapon;
	int m_unmodelled280;
	const void *m_weaponTemplateSet;
	char m_unmodelled288[0x14];
	unsigned int m_weaponSetFlags;
	char m_unmodelled2A0[0xCC];
	unsigned int m_weaponLockExpirationFrame;
};

void Object::doCommandButton(const CommandButton *commandButton, CommandSourceType source,
	Bool playVoiceResponse)
{
	if (m_disabledMask)
		return;

	if (playVoiceResponse && getDrawable() && commandButton &&
		commandButton->m_options.isClear(3))
	{
		PickAndPlayInfo info;
		info.m_commandButton = (unsigned int)commandButton;

		DrawableList list;
		list.push_back(getDrawable());
		pickAndPlayUnitVoiceResponse(&list, (GameMessage::Type)0x7E4, &info);
	}

	AIUpdateInterface *ai = m_ai;
	if (!commandButton)
		return;

	switch (commandButton->m_commandType)
	{
		case 23:
		case 36:
			if (commandButton->m_specialPowerTemplate)
			{
				unsigned int options = commandButton->m_options.m_bits | 0x40000;
				if (playVoiceResponse)
					options |= 0x20000000;
				doSpecialPower(commandButton->m_specialPowerTemplate, options,
					source == CMD_FROM_SCRIPT);
			}
			break;

		case 13:
			if (ai)
				ai->m_commandInterface.aiIdle(source);
			break;

		case 26:
			setWeaponLock(commandButton->m_weaponSlot, 2);
			break;

		case 47:
		{
			int stance = 0;
			unsigned int options = commandButton->m_options.m_bits;
			if (options & 0x2000)
				stance = 1;
			else if (options & 0x4000)
				stance = 2;
			else if (options & 0x8000)
				stance = 3;
			bfmeWakeAutoPickup(stance);
			break;
		}

		case 34:
		{
			const Weapon *weapon = getCurrentWeapon(0);
			int slot = ((Rva0049AEB0 *)commandButton)->pick(m_currentWeapon);
			((BfmeX1027 *)this)->bfmePause1027(2);
			setWeaponLock(slot, 2);
			const WeaponTemplate *weaponTemplate = weapon ? weapon->m_template : 0;
			if (weapon && weaponTemplate->m_sharesReloadTime && weapon->bfmeComputeStatus(0))
			{
				const Weapon *current = getCurrentWeapon(0);
				current->m_whenWeCanFireAgain = weapon->m_whenWeCanFireAgain;
				((Rva001E1880 *)current)->set(1);
			}
			break;
		}

		case 43:
		{
			Object *horde = bfmeResolveMeleeTarget(0);
			if (m_weaponSetFlags & (1 << 24))
			{
				if (horde)
					((Rva001CE940Object *)this)->rva001CE940(24);
				else
					((Gen001C9AC0 *)this)->handle(24);
			}
			else
			{
				if (horde)
					((Rva001CE830Object *)this)->rva001CE830(24);
				else
					((Gen001C9A10 *)this)->handle(24);
			}
			if (ai)
			{
				if (testStatusRva001CC880((ObjectStatusTypes)0x25))
					ai->m_commandInterface.aiIdle(CMD_FROM_AI);
				m_firingTracker->coolDown(true);
			}
			break;
		}

		case 22:
			m_weaponLockExpirationFrame = TheGameLogic->m_frame + 50;
			setWeaponLock(commandButton->m_weaponSlot, 1);
			break;

		case 6:
			if (isKindOf((KindOfType)0x95) && m_body->getDamageState() == 3)
				break;
			// fall through

		case 5:
		case 7:
		{
			const UpgradeTemplate *upgrade = commandButton->m_upgradeTemplate;
			if (!upgrade)
				break;
			if (upgrade->getUpgradeType() == 1 && (hasUpgrade(upgrade) || !affectedByUpgrade(upgrade)))
				break;
			ProductionUpdateInterface *production = getProductionUpdateInterface();
			if (production)
				production->queueUpgrade(upgrade, ((const Rva0049B2A0 *)commandButton)->method());
			break;
		}

		case 1:
		case 3:
		{
			const ThingTemplate *thing = ((const Rva0049B2A0 *)commandButton)->method();
			ProductionUpdateInterface *production = getProductionUpdateInterface();
			if (production && thing)
				production->queueCreateUnit(thing, -1, production->requestUniqueUnitID(-1, 0));
			break;
		}

		case 44:
		{
			ProductionUpdateInterface *production = getProductionUpdateInterface();
			int index = commandButton->m_productionIndex;
			if (production && index != -1)
				production->queueCreateUnit(0, index, production->requestUniqueUnitID(-1, 0));
			break;
		}

		case 33:
		{
			static NameKeyType castleKey = TheNameKeyGenerator->nameToKey("CastleBehavior");
			Module *castle = findModule(castleKey);
			if (castle && ((Rva0036BA40 *)castle)->is())
			{
				if (((CastleBehavior *)castle)->isPlayerAllowedToPackOrUnpack(getControllingPlayer(), *(const Bool *)&source) == 1)
					((CastleBehavior *)castle)->initiatePack();
			}
			break;
		}

		case 32:
		{
			static NameKeyType castleKey = TheNameKeyGenerator->nameToKey("CastleBehavior");
			Module *castle = findModule(castleKey);
			if (castle && ((Rva0036E420Castle *)castle)->canUnpack(true))
			{
				if (((CastleBehavior *)castle)->isPlayerAllowedToPackOrUnpack(getControllingPlayer(), *(const Bool *)&source)
					&& ((CastleBehavior *)castle)->canPlayerAffordUnpack(getControllingPlayer()))
					((CastleBehavior *)castle)->initiateUnpack(false, 0);
			}
			break;
		}

		case 48:
		{
			const ThingTemplate *thing = ((const Rva0049B2A0 *)commandButton)->method();
			static NameKeyType castleKey = TheNameKeyGenerator->nameToKey("CastleBehavior");
			Module *castle = findModule(castleKey);
			if (thing && castle && ((Rva0036E420Castle *)castle)->canUnpack(true))
			{
				if (((CastleBehavior *)castle)->isPlayerAllowedToPackOrUnpack(getControllingPlayer(), *(const Bool *)&source)
					&& ((Rva0036BA60PurchaseContext *)castle)->canAfford(getControllingPlayer(),
						(const Rva0036BA60Cost *)thing))
					((CastleBehavior *)castle)->initiateUnpack(false, thing);
			}
			break;
		}

		case 49:
		{
			StructureCompletionInterface *completion = (StructureCompletionInterface *)getCountermeasuresBehaviorInterface();
			if (completion && completion->slot1C() && completion->slot18(getControllingPlayer()))
				completion->slot10(0);
			break;
		}

		case 40:
		{
			pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)0x438, 0);
			GameMessage *message = TheMessageStream->appendMessage((GameMessage::Type)0x438);
			message->appendObjectIDArgument(getID());
			break;
		}

		case 41:
		{
			pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)0x436, 0);
			GameMessage *message = TheMessageStream->appendMessage((GameMessage::Type)0x436);
			message->appendObjectIDArgument(getID());
			break;
		}

		case 42:
		{
			static NameKeyType gateKey = TheNameKeyGenerator->nameToKey("GateOpenAndCloseBehavior");
			GateBehaviorView *gate = static_cast<GateBehaviorView *>(findModule(gateKey));
			if (!gate)
				gate = static_cast<GateBehaviorView *>(findModule(TheNameKeyGenerator->nameToKey("GateProxyBehavior")));
			if (gate && gate->canBeUsed())
			{
				if (gate->isOpen())
				{
					pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)0x438, 0);
					gate->open();
				}
				else
				{
					pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)0x436, 0);
					gate->close();
				}
			}
			break;
		}

		case 16:
			TheInGameUI->slotB8(0);
			if (!(commandButton->m_options.m_bits & 0x20))
			{
				pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)0x41D, 0);
				TheMessageStream->appendMessage((GameMessage::Type)0x41D);
			}
			break;

		case 38:
			TheInGameUI->slotB8(0);
			if (!(commandButton->m_options.m_bits & 0x20))
			{
				pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)0x454, 0);
				TheMessageStream->appendMessage((GameMessage::Type)0x454);
			}
			break;

		case 35:
		{
			GameMessage *message = TheMessageStream->appendMessage((GameMessage::Type)0x452);
			message->appendObjectIDArgument(getID());
			break;
		}

		case 50:
			if (((const Rva0049B2A0 *)commandButton)->method())
			{
				GameMessage *message = TheMessageStream->appendMessage((GameMessage::Type)0x45F);
				message->appendObjectIDArgument(getID());
				message->appendIntegerArgument(((const Rva0049B2A0 *)commandButton)->method()->getTemplateID());
			}
			break;

		case 37:
			TheMessageStream->appendMessage((GameMessage::Type)0x453);
			break;
	}
}

// @?doCommandButton@Object@@QAEXPBVCommandButton@@W4CommandSourceType@@_N@Z 0x001D1020
