// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

// ControlBar::processCommandUI, retail 0x004A6E20 (6559 code bytes, then the 34-entry
// jump table and the 50 selector bytes; ret 0xC). It runs a clicked command button:
// checks the selection and the button's state, plays the voice response, and sends the
// game message for the button's command. The statement order follows the BFME 2 version
// of the same method; command numbers, message numbers and offsets are BFME 1's own.
// targets/game/reverse/identity_evidence/rva004a747f_interior.md proves the extent.

#include <list>
#include <map>
#include <vector>

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

class Drawable;
class Object;
class Player;

enum NameKeyType { NAMEKEY_INVALID = 0 };
enum ScienceType { SCIENCE_INVALID = -1 };
enum SpecialPowerType { SPECIAL_INVALID = 0 };
enum KindOfType { KINDOF_FIRST = 0 };
enum EvaMessage { EVA_FIRST = 0 };
enum PathfindLayerEnum { LAYER_INVALID = 0 };
enum ControlBarContext { CB_CONTEXT_NONE = 0, CB_CONTEXT_MULTI_SELECT = 7 };
enum CBCommandStatus { CBC_COMMAND_NOT_USED = 0, CBC_COMMAND_USED };

template <class T> class StringBase
{
protected:
	StringBase(const T *text);
	StringBase(const StringBase &other);
	~StringBase();

public:
	Bool isNotEmpty() const throw();
	Bool isEmpty() const throw();

private:
	T *m_data;
};

// class-gate: allow AsciiString the canonical ascii_string.h gives 6874 bytes with 1120 different lines here; this view, whose string tests cannot throw, gives retail's 6559 exactly
class AsciiString : public StringBase<char>
{
public:
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}
};

class Matrix3D
{
public:
	Real Get_Z_Rotation() const;

private:
	Real m_row[3][4];
};

class Thing
{
public:
	Bool isKindOf(KindOfType kindOf) const;
};

class ThingTemplate
{
public:
	unsigned short getTemplateID() const { return m_templateID; }
	unsigned short getMaxSimultaneousOfType() const { return m_maxSimultaneousOfType; }

private:
	char m_unmodelled000[0x478];
	unsigned short m_templateID;			// +0x478
	char m_unmodelled47A[0x6];
	unsigned short m_maxSimultaneousOfType;			// +0x480, zero when there is no limit
};

class UpgradeTemplate
{
public:
	int getUpgradeID() const { return m_id; }

private:
	char m_unmodelled00[0x20];
	int m_id;								// +0x20
};

class SpecialPowerTemplate
{
public:
	unsigned int getID() const;
	SpecialPowerType getSpecialPowerType() const;
};

class Module
{
public:
	char m_unmodelled00[0x18];
	int m_objectID;							// +0x18, the castle a member belongs to
};

// The auto ability check, under its recorded name.
class Gen_001eda90Arg;
class Gen_001eda90
{
public:
	int bfmeCheck(Gen_001eda90Arg *command);
};

#define SLOTS4(p) virtual void p##0(); virtual void p##4(); virtual void p##8(); virtual void p##C();
#define SLOTS16(p) SLOTS4(p##0) SLOTS4(p##1) SLOTS4(p##2) SLOTS4(p##3)

class GateInterface
{
public:
	SLOTS4(slot0)
	virtual void slot10();
	virtual void slot14();
	virtual Bool isOpen();					// +0x18
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual Bool isUsable();				// +0x28
};

class GateModule : public GateInterface, public Module
{
};

class ProductionUpdateInterface
{
public:
	virtual void slot00();
	virtual int canQueueUpgrade(const UpgradeTemplate *upgrade);	// +0x04
};

class ObjectState200
{
public:
	SLOTS4(slot0)
	SLOTS4(slot1)
	virtual int getState();					// +0x20
};

class ObjectInterface1BFE20
{
public:
	SLOTS16(a)
	SLOTS4(b0)
	virtual void b10();
	virtual const ThingTemplate *getThingTemplate();	// +0x54
};

class Object
{
public:
	Player *getControllingPlayer() const;
	ProductionUpdateInterface *getProductionUpdateInterface();
	Bool hasUpgrade(const UpgradeTemplate *upgrade) const;
	PathfindLayerEnum getDestinationLayer() const;
	void *unidentified_001BFE20() const;
	Module *module(NameKeyType key) const { return findModule(key); }
	Bool isKindOf(int kindOf) const { return ((const Thing *)this)->isKindOf((KindOfType)kindOf); }
	unsigned int getID() const { return m_id; }
	const Coord3D *getPosition() const { return &m_position; }
	Real getOrientation() const { return m_transform.Get_Z_Rotation(); }

protected:
	Module *findModule(NameKeyType key) const;

public:
	char m_unmodelled000[0x8];
	Matrix3D m_transform;					// +0x08
	Coord3D m_position;						// +0x38
	char m_unmodelled044[0x30];
	unsigned int m_id;						// +0x74
	char m_unmodelled078[0x188];
	ObjectState200 *m_state200;				// +0x200
	char m_unmodelled204[0x143];
	Bool m_singleUseUsed;					// +0x347
};

class Drawable
{
public:
	Object *getObject() const { return m_object; }

private:
	char m_unmodelled000[0xfc];
	Object *m_object;						// +0xfc
};

class Player
{
public:
	Bool canBuild(const ThingTemplate *what) const;
	Bool hasScience(ScienceType science) const;
	Object *findNaturalCommandCenter();
	int getPlayerIndex() const { return m_playerIndex; }
	int getSciencePurchasePoints() const { return m_sciencePurchasePoints; }

private:
	char m_unmodelled000[0x24];
	int m_playerIndex;						// +0x24
	char m_unmodelled028[0x23c];
	int m_sciencePurchasePoints;			// +0x264
};

class PlayerList
{
public:
	Player *getLocalPlayer() { return m_local; }

private:
	int m_unmodelled00[3];
	Player *m_local;						// +0x0c
};
extern PlayerList *ThePlayerList;

// The CommandButton helpers this body calls, under their recorded view names.
class Rva0049B2A0 { public: const ThingTemplate *method() const; };
class Rva0049BA80 { public: void call(Object *obj, bool flag) const; };
class Rva0049AEB0 { public: int pick(int current); };
class Rva0049C2E0 { public: void method(int current, bool flag); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ControlBar.h
class CommandButton
{
public:
	Bool isReady(const Object *source) const;
	int getCommandType() const { return m_commandType; }
	unsigned int getOptions() const { return m_options; }
	const UpgradeTemplate *getUpgradeTemplate() const { return m_upgradeTemplate; }
	const SpecialPowerTemplate *getSpecialPowerTemplate() const { return m_specialPowerTemplate; }
	int getWeaponSlot() const { return m_weaponSlot; }
	int getMaxShotsToFire() const { return m_maxShotsToFire; }
	const _STL::vector<ScienceType> &getScienceVec() const { return m_science; }
	const _STL::vector<AsciiString> &getBuildUpgrades() const { return m_buildUpgrades; }
	void setFlashCount(int count) const { m_flashCount = count; }
	const ThingTemplate *getThingTemplate() const { return ((const Rva0049B2A0 *)this)->method(); }
	AsciiString getCommandTrigger() const;
	void markUsed(Object *obj, Bool flag) const { ((const Rva0049BA80 *)this)->call(obj, flag); }
	int pick(int current) const { return ((Rva0049AEB0 *)this)->pick(current); }
	void select(int current, Bool flag) const { ((Rva0049C2E0 *)this)->method(current, flag); }

	int m_unmodelled00[4];
	int m_commandType;						// +0x10
	int m_unmodelled14;
	unsigned int m_options;					// +0x18
	int m_unmodelled1C;
	const UpgradeTemplate *m_upgradeTemplate;	// +0x20
	int m_unmodelled24;
	_STL::vector<AsciiString> m_buildUpgrades;	// +0x28
	const SpecialPowerTemplate *m_specialPowerTemplate;	// +0x34
	int m_unmodelled38[13];
	int m_weaponSlot;						// +0x6c
	int m_unmodelled70[4];
	int m_maxShotsToFire;					// +0x80
	_STL::vector<ScienceType> m_science;	// +0x84
	int m_unmodelled90[4];
	int m_revivalID;						// +0xa0
	int m_window;							// +0xa4
	int m_unmodelledA8[39];
	mutable int m_flashCount;				// +0x144
	char m_unmodelled148[0x9];
	Bool m_isClickable;						// +0x151
	char m_unmodelled152[0x6];
	Bool m_autoAbility;						// +0x158
};

typedef _STL::list<Drawable *> DrawableList;

// How many selected units share one thing template, keyed by the template's ID.
typedef _STL::map<int, int> CommandUnitCountMap;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/CommandXlat.h
class PickAndPlayInfo
{
public:
	PickAndPlayInfo();

	Bool m_air;
	Drawable *m_drawTarget;
	int *m_weaponSlot;
	int m_specialPowerType;
	Coord3D m_position;
	const CommandButton *m_commandButton;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MessageStream.h
class GameMessage
{
public:
	enum Type
	{
	};

	void appendIntegerArgument(int value);
	void appendRealArgument(Real value);
	void appendBooleanArgument(bool value);
	void appendObjectIDArgument(unsigned int id);
	void appendLocationArgument(const Coord3D &location);
};

bool pickAndPlayUnitVoiceResponse(const DrawableList *list, GameMessage::Type messageType,
	PickAndPlayInfo *info);

class MessageStream
{
public:
	SLOTS4(slot0)
	SLOTS4(slot1)
	SLOTS4(slot2)
	virtual void slot30();
	virtual GameMessage *appendMessage(GameMessage::Type type);	// +0x34
};
extern MessageStream *TheMessageStream;

class InGameUI
{
public:
	SLOTS4(slot0)
	SLOTS4(slot1)
	SLOTS4(slot2)
	virtual void message(AsciiString text, ...);			// +0x30
	virtual void slot34();
	virtual void slot38();
	virtual void errorMessage(AsciiString text, ...);		// +0x3c
	SLOTS16(b)
	SLOTS4(slot8)
	SLOTS4(slot9)
	SLOTS4(slotA)
	virtual void slotB0();
	virtual void slotB4();
	virtual void setGUICommand(const CommandButton *command);		// +0xb8
	virtual const CommandButton *getGUICommand() const;				// +0xbc
	virtual void placeBuildAvailable(const ThingTemplate *build, Drawable *buildDrawable);	// +0xc0
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	SLOTS4(slotD)
	virtual void slotE0();
	virtual void slotE4();
	virtual void deselectAllDrawables();							// +0xe8
	virtual void slotEC();
	virtual void slotF0();
	virtual void slotF4();
	virtual void slotF8();
	virtual const DrawableList *getAllSelectedDrawables() const;	// +0xfc
};
extern InGameUI *TheInGameUI;

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

class Keyboard
{
public:
	Bool isShift();
};
extern Keyboard *TheKeyboard;

class Eva
{
public:
	Bool setShouldPlay(EvaMessage message, const Coord3D *position);
};
extern Eva *TheEva;

class GameLogic
{
public:
	Object *findObjectByID(int id);
};
extern GameLogic *TheGameLogic;

class UpgradeCenter
{
public:
	const UpgradeTemplate *findUpgrade(const AsciiString &name) const;
	Bool canAffordUpgrade(Player *player, const UpgradeTemplate *upgrade, const ThingTemplate *what,
		Bool displayReason) const;
};
extern UpgradeCenter *TheUpgradeCenter;

class ScienceStore
{
public:
	Bool playerHasPrereqsForScience(const Player *player, ScienceType science) const;
	int getSciencePurchaseCost(ScienceType science) const;
};
extern ScienceStore *TheScienceStore;

class BuildAssistant
{
public:
	SLOTS16(a)
	virtual int canMakeUnit(Object *builder, const ThingTemplate *what, int revivalID);	// +0x40
};
extern BuildAssistant *TheBuildAssistant;

class GameWindow;

class BfmeRva004A4240CommandAvailabilityView
{
public:
	int call(const CommandButton *command, GameWindow *window, Object *obj, float *percent, bool flag) const;
};

struct ContainEntry
{
	int control;
	int objectID;
};

enum { MAX_CONTAIN_DATA = 20 };

class ControlBar
{
public:
	CBCommandStatus processCommandUI(const CommandButton *commandButton, Bool primary, Bool repeated);
	const CommandButton *findCommandButton(const AsciiString &name);

protected:
	void switchToContext(ControlBarContext context, Drawable *draw);
	char m_unmodelled00[0x24];
	Bool m_uiDirty;							// +0x24
	char m_unmodelled25[0x37];
	Drawable *m_currentSelectedDrawable;	// +0x5c
	ControlBarContext m_currContext;		// +0x60

	static ContainEntry m_containData[MAX_CONTAIN_DATA];
};
extern ControlBar *TheControlBar;

#define APPEND_MESSAGE(n) TheMessageStream->appendMessage((GameMessage::Type)(n))
#define VOICE(n, info) pickAndPlayUnitVoiceResponse(TheInGameUI->getAllSelectedDrawables(), (GameMessage::Type)(n), info)

CBCommandStatus ControlBar::processCommandUI(const CommandButton *commandButton, Bool primary, Bool repeated)
{
	if (m_currContext != CB_CONTEXT_MULTI_SELECT && commandButton->getCommandType() != 0x18
		&& commandButton->getCommandType() != 0x1f && commandButton->getCommandType() != 0x24
		&& (!m_currentSelectedDrawable || !m_currentSelectedDrawable->getObject()))
	{
		if (m_currContext != CB_CONTEXT_NONE)
			switchToContext(CB_CONTEXT_NONE, 0);
		return CBC_COMMAND_NOT_USED;
	}
	if (!commandButton->m_isClickable)
		return CBC_COMMAND_NOT_USED;
	if (repeated && commandButton->getCommandType() != 3)
		return CBC_COMMAND_NOT_USED;

	Object *obj = 0;
	if (commandButton->getCommandType() != 0x18 && commandButton->getCommandType() != 0x1f
		&& commandButton->getCommandType() != 0x24)
	{
		if (m_currentSelectedDrawable)
			obj = m_currentSelectedDrawable->getObject();
		else if (m_currContext == CB_CONTEXT_MULTI_SELECT)
		{
			const DrawableList *list = TheInGameUI->getAllSelectedDrawables();
			DrawableList::const_iterator end = list->end();
			for (DrawableList::const_iterator it = list->begin(); it != end; ++it)
			{
				Drawable *draw = *it;
				if (draw)
				{
					Object *selected = draw->getObject();
					if (selected && !selected->isKindOf(0x2f))
					{
						obj = selected;
						break;
					}
				}
			}
		}
	}

	Bool cancellable = commandButton->m_autoAbility || (commandButton->getOptions() & 0x80000000);
	Bool ready = true;
	if (commandButton->getCommandType() == 0x16 || commandButton->getCommandType() == 0x17)
	{
		if (obj)
		{
			if (!commandButton->isReady(obj))
				ready = false;
		}
		else if (m_currContext == CB_CONTEXT_MULTI_SELECT)
		{
			ready = false;
			const DrawableList *list = TheInGameUI->getAllSelectedDrawables();
			if (list && !list->empty())
			{
				for (DrawableList::const_iterator it = list->begin();; ++it)
				{
					if (it == list->end())
					{
						ready = true;
						break;
					}
					if (!commandButton->isReady((*it)->getObject()))
						break;
				}
			}
		}
	}
	else if ((!cancellable || primary) && obj)
	{
		ready = false;
		Bool noPoints = false;
		if (m_currContext == CB_CONTEXT_MULTI_SELECT)
		{
			const DrawableList *list = TheInGameUI->getAllSelectedDrawables();
			for (DrawableList::const_iterator it = list->begin(); it != list->end(); ++it)
			{
				Drawable *draw = *it;
				if (draw)
				{
					Object *selected = draw->getObject();
					if (selected && !selected->isKindOf(0x2f))
					{
						float percent;
						int state = ((const BfmeRva004A4240CommandAvailabilityView *)this)->call(commandButton, 0, selected, &percent, false);
						if (state == 1 || state == 2)
						{
							ready = true;
							break;
						}
						if (state == 6)
							noPoints = true;
					}
				}
			}
		}
		else
		{
			float percent;
			int state = ((const BfmeRva004A4240CommandAvailabilityView *)this)->call(commandButton, 0, obj, &percent, false);
			if (state == 1 || state == 2)
				ready = true;
			else if (state == 6)
				noPoints = true;
		}
		if (!ready)
		{
			if (noPoints)
			{
				TheInGameUI->errorMessage(AsciiString("GUI:ErrorNoMoreCommandPoints"));
				TheEva->setShouldPlay((EvaMessage)0xe, 0);
			}
		}
	}

	if (ready || (cancellable && !primary))
		commandButton->setFlashCount(0);
	else if (!cancellable || primary)
		return CBC_COMMAND_NOT_USED;

	if (obj && (commandButton->getOptions() & 0x20000))
		obj->m_singleUseUsed = true;

	TheInGameUI->placeBuildAvailable(0, 0);

	Player *player = ThePlayerList->getLocalPlayer();
	if (player)
	{
		const DrawableList *list = TheInGameUI->getAllSelectedDrawables();
		if (list)
		{
			PickAndPlayInfo info;
			info.m_commandButton = commandButton;
			if (primary)
				pickAndPlayUnitVoiceResponse(list, (GameMessage::Type)0x7e4, &info);
			else if (commandButton->m_autoAbility && obj)
			{
				static NameKeyType autoAbilityKey = TheNameKeyGenerator->nameToKey("AutoAbilityBehavior");
				Gen_001eda90 *autoAbility = (Gen_001eda90 *)obj->module(autoAbilityKey);
				if (autoAbility)
				{
					if ((unsigned char)autoAbility->bfmeCheck((Gen_001eda90Arg *)commandButton))
						pickAndPlayUnitVoiceResponse(list, (GameMessage::Type)0x7e6, &info);
					else
						pickAndPlayUnitVoiceResponse(list, (GameMessage::Type)0x7e5, &info);
				}
			}
		}
	}

	unsigned int options = commandButton->getOptions();
	if ((options & 0x227) && (primary || !cancellable))
	{
		if (TheInGameUI->getGUICommand() != commandButton)
			TheInGameUI->setGUICommand(commandButton);
		else
			TheInGameUI->setGUICommand(0);
	}
	else switch (commandButton->getCommandType())
	{
		case 1:
		{
			if (!m_currentSelectedDrawable || !obj || !primary)
				break;
			const ThingTemplate *what = commandButton->getThingTemplate();
			if (!what || !obj->getControllingPlayer() || !obj->getControllingPlayer()->canBuild(what))
				break;
			if (!obj->isKindOf(0x67))
				break;
			GameMessage *msg = APPEND_MESSAGE(0x418);
			msg->appendIntegerArgument(what->getTemplateID());
			msg->appendLocationArgument(*obj->getPosition());
			msg->appendRealArgument(obj->getOrientation());
			GameMessage *clear = APPEND_MESSAGE(0x3eb);
			clear->appendBooleanArgument(true);
			TheInGameUI->deselectAllDrawables();
			break;
		}
		case 2:
			if (primary && obj)
			{
				Player *local = ThePlayerList->getLocalPlayer();
				if (obj->getControllingPlayer() == local)
					APPEND_MESSAGE(0x41a);
			}
			break;
		case 0x21:
			APPEND_MESSAGE(0x43d);
			break;
		case 0x20:
			APPEND_MESSAGE(0x43c);
			break;
		case 0x30:
		{
			const ThingTemplate *what = commandButton->getThingTemplate();
			if (what)
			{
				GameMessage *msg = APPEND_MESSAGE(0x43e);
				msg->appendIntegerArgument(what->getTemplateID());
			}
			break;
		}
		case 0x31:
			APPEND_MESSAGE(0x45c);
			break;
		case 3:
		case 0x2c:
		{
			Bool revival = commandButton->getCommandType() == 0x2c;
			const ThingTemplate *what = revival ? 0 : commandButton->getThingTemplate();
			int revivalID = revival ? commandButton->m_revivalID : -1;
			if (!obj)
				break;
			if (!revival)
			{
				if (!what)
					break;
			}
			else
			{
				if (revivalID == -1)
					break;
			}
			if (!obj->getProductionUpdateInterface())
				break;
			if (primary)
			{
				if (TheBuildAssistant->canMakeUnit(obj, what, revivalID) == 7)
					break;
				int upgradeID = -1;
				for (_STL::vector<AsciiString>::const_iterator i = commandButton->getBuildUpgrades().begin();
					i != commandButton->getBuildUpgrades().end(); ++i)
				{
					const UpgradeTemplate *upgrade = TheUpgradeCenter->findUpgrade(*i);
					if (upgrade)
						upgradeID = upgrade->getUpgradeID();
				}
				Bool multiple = TheKeyboard->isShift() && !revival && what && what->getMaxSimultaneousOfType() == 0;
				if (repeated && !multiple)
					return CBC_COMMAND_NOT_USED;
				GameMessage *msg = APPEND_MESSAGE(0x416);
				msg->appendBooleanArgument(revival);
				if (revival)
					msg->appendIntegerArgument(revivalID);
				else
					msg->appendIntegerArgument(what->getTemplateID());
				msg->appendIntegerArgument(upgradeID);
				msg->appendBooleanArgument(multiple);
			}
			else if (commandButton->getOptions() & 0x80000000)
			{
				Player *local = ThePlayerList->getLocalPlayer();
				if (obj->getControllingPlayer() != local)
					break;
				GameMessage *msg = APPEND_MESSAGE(0x417);
				msg->appendBooleanArgument(revival);
				if (revival)
					msg->appendIntegerArgument(revivalID);
				else
					msg->appendIntegerArgument(what->getTemplateID());
				Bool multiple = TheKeyboard->isShift() && !revival && what && what->getMaxSimultaneousOfType() == 0;
				msg->appendBooleanArgument(multiple);
			}
			break;
		}
		case 5:
		{
			const UpgradeTemplate *upgrade = commandButton->getUpgradeTemplate();
			if (!obj || !upgrade)
				break;
			if (primary)
			{
				Player *payer = ThePlayerList->getLocalPlayer();
				if (!TheUpgradeCenter->canAffordUpgrade(payer, upgrade, commandButton->getThingTemplate(), true))
					break;
				ProductionUpdateInterface *production = obj->getProductionUpdateInterface();
				if (production && production->canQueueUpgrade(upgrade) == 4)
				{
					TheInGameUI->message(AsciiString("GUI:ProductionQueueFull"));
					break;
				}
				GameMessage *msg = APPEND_MESSAGE(0x414);
				msg->appendObjectIDArgument(obj->getID());
				msg->appendIntegerArgument(upgrade->getUpgradeID());
				const ThingTemplate *what = commandButton->getThingTemplate();
				if (what)
					msg->appendIntegerArgument(what->getTemplateID());
				else
					msg->appendIntegerArgument(0);
			}
			else if (options & 0x80000000)
			{
				Player *local = ThePlayerList->getLocalPlayer();
				if (obj->getControllingPlayer() == local)
				{
					GameMessage *msg = APPEND_MESSAGE(0x415);
					msg->appendIntegerArgument(upgrade->getUpgradeID());
				}
			}
			break;
		}
		case 6:
		{
			const UpgradeTemplate *upgrade = commandButton->getUpgradeTemplate();
			if (!upgrade)
				break;
			if (primary)
			{
				Bool valid = true;
				if (m_currContext == CB_CONTEXT_MULTI_SELECT)
				{
					const DrawableList *list = TheInGameUI->getAllSelectedDrawables();
					for (DrawableList::const_iterator it = list->begin(); it != list->end(); ++it)
					{
						Drawable *draw = *it;
						if (draw)
						{
							Object *selected = draw->getObject();
							if (selected && !selected->isKindOf(0x2f))
							{
								Player *local = ThePlayerList->getLocalPlayer();
								if (selected->getControllingPlayer() != local)
									return CBC_COMMAND_USED;
								if (obj->isKindOf(0x95) && obj->m_state200->getState() == 3)
									return CBC_COMMAND_USED;
							}
						}
					}
				}
				else if (obj)
				{
					Player *local = ThePlayerList->getLocalPlayer();
					if (obj->getControllingPlayer() != local)
						valid = false;
					if (obj->isKindOf(0x95) && obj->m_state200->getState() == 3)
						valid = false;
					if (!valid)
						break;
				}
				Player *payer = ThePlayerList->getLocalPlayer();
				if (!TheUpgradeCenter->canAffordUpgrade(payer, upgrade, commandButton->getThingTemplate(), true))
					break;
				GameMessage *msg = APPEND_MESSAGE(0x414);
				msg->appendObjectIDArgument(0);
				msg->appendIntegerArgument(upgrade->getUpgradeID());
				const ThingTemplate *what = commandButton->getThingTemplate();
				if (what)
					msg->appendIntegerArgument(what->getTemplateID());
				else
					msg->appendIntegerArgument(0);
			}
			else if (options & 0x80000000)
			{
				Player *local = ThePlayerList->getLocalPlayer();
				if (obj->getControllingPlayer() == local)
				{
					GameMessage *msg = APPEND_MESSAGE(0x415);
					msg->appendIntegerArgument(upgrade->getUpgradeID());
				}
			}
			break;
		}
		case 7:
		{
			const UpgradeTemplate *upgrade = commandButton->getUpgradeTemplate();
			if (!obj || !upgrade)
				break;
			if (primary)
			{
				Player *payer = ThePlayerList->getLocalPlayer();
				if (!TheUpgradeCenter->canAffordUpgrade(payer, upgrade, commandButton->getThingTemplate(), true))
					break;
				ProductionUpdateInterface *production = obj->getProductionUpdateInterface();
				if (production && production->canQueueUpgrade(upgrade) == 4)
				{
					TheInGameUI->message(AsciiString("GUI:ProductionQueueFull"));
					break;
				}
				if (obj->hasUpgrade(upgrade))
					break;
				static NameKeyType castleMemberKey = TheNameKeyGenerator->nameToKey("CastleMemberBehavior");
				Module *member = obj->module(castleMemberKey);
				if (!member || !TheGameLogic->findObjectByID(member->m_objectID))
					break;
				GameMessage *msg = APPEND_MESSAGE(0x414);
				msg->appendObjectIDArgument(obj->getID());
				msg->appendIntegerArgument(upgrade->getUpgradeID());
				msg->appendIntegerArgument(0);
			}
			else if (options & 0x80000000)
			{
				Player *local = ThePlayerList->getLocalPlayer();
				if (obj->getControllingPlayer() == local)
				{
					GameMessage *msg = APPEND_MESSAGE(0x415);
					msg->appendIntegerArgument(upgrade->getUpgradeID());
				}
			}
			break;
		}
		case 0xd:
			APPEND_MESSAGE(0x434);
			break;
		case 0xe:
			break;
		case 0xf:
		{
			int control = commandButton->m_window;
			int id = 0;
			if (!control)
				break;
			for (int i = 0; i < MAX_CONTAIN_DATA; ++i)
				if (m_containData[i].control == control)
					id = m_containData[i].objectID;
			Object *contained = TheGameLogic->findObjectByID(id);
			if (!contained)
				break;
			GameMessage *msg = APPEND_MESSAGE(0x41c);
			msg->appendObjectIDArgument(contained->getID());
			break;
		}
		case 0x10:
			TheInGameUI->setGUICommand(0);
			if (!(commandButton->getOptions() & 0x20))
			{
				VOICE(0x41d, 0);
				APPEND_MESSAGE(0x41d);
			}
			break;
		case 0x26:
			TheInGameUI->setGUICommand(0);
			if (!(commandButton->getOptions() & 0x20))
			{
				VOICE(0x454, 0);
				APPEND_MESSAGE(0x454);
			}
			break;
		case 0x28:
		{
			if (!obj)
				break;
			if (TheInGameUI)
			{
				TheInGameUI->setGUICommand(0);
				VOICE(0x438, 0);
			}
			GameMessage *msg = APPEND_MESSAGE(0x438);
			msg->appendObjectIDArgument(obj->getID());
			break;
		}
		case 0x29:
		{
			if (!obj)
				break;
			if (TheInGameUI)
			{
				TheInGameUI->setGUICommand(0);
				VOICE(0x436, 0);
			}
			GameMessage *msg = APPEND_MESSAGE(0x436);
			msg->appendObjectIDArgument(obj->getID());
			break;
		}
		case 0x2a:
		{
			if (!obj)
				break;
			static NameKeyType gateKey = TheNameKeyGenerator->nameToKey("GateOpenAndCloseBehavior");
			GateInterface *gate = static_cast<GateModule *>(obj->module(gateKey));
			if (!gate)
			{
				gate = static_cast<GateModule *>(obj->module(TheNameKeyGenerator->nameToKey("GateProxyBehavior")));
				if (!gate)
					break;
			}
			if (gate->isUsable())
			{
				GameMessage *msg;
				TheInGameUI->setGUICommand(0);
				if (gate->isOpen())
				{
					VOICE(0x438, 0);
					msg = APPEND_MESSAGE(0x438);
				}
				else
				{
					VOICE(0x436, 0);
					msg = APPEND_MESSAGE(0x436);
				}
				msg->appendObjectIDArgument(obj->getID());
			}
			break;
		}
		case 0x11:
			TheInGameUI->setGUICommand(0);
			if (!(commandButton->getOptions() & 0x20))
			{
				VOICE(0x41e, 0);
				APPEND_MESSAGE(0x41e);
			}
			break;
		case 0x14:
			break;
		case 0x15:
			if (primary)
				APPEND_MESSAGE(0x41b);
			break;
		case 0x13:
			break;
		case 0xa:
		case 0xb:
		case 0xc:
		case 0x19:
			break;
		case 0x1a:
		{
			GameMessage *msg = APPEND_MESSAGE(0x439);
			PickAndPlayInfo info;
			int weapon = commandButton->getWeaponSlot();
			info.m_weaponSlot = &weapon;
			VOICE(0x439, &info);
			msg->appendIntegerArgument(commandButton->getWeaponSlot());
			break;
		}
		case 0x22:
		{
			if (!obj)
				break;
			GameMessage *msg = APPEND_MESSAGE(0x439);
			PickAndPlayInfo info;
			int weapon = commandButton->getWeaponSlot();
			info.m_weaponSlot = &weapon;
			VOICE(0x439, &info);
			int current = obj->getDestinationLayer();
			msg->appendIntegerArgument(commandButton->pick(current));
			commandButton->select(current, false);
			break;
		}
		case 0x2b:
		{
			GameMessage *msg = APPEND_MESSAGE(0x456);
			msg->appendObjectIDArgument(obj ? obj->getID() : 0);
			if (obj)
				commandButton->markUsed(obj, true);
			break;
		}
		case 0x2f:
		{
			GameMessage *msg = APPEND_MESSAGE(0x45b);
			int value = 0;
			if (commandButton->getOptions() & 0x2000)
				value = 1;
			else if (commandButton->getOptions() & 0x4000)
				value = 2;
			else if (commandButton->getOptions() & 0x8000)
				value = 3;
			msg->appendIntegerArgument(value);
			break;
		}
		case 0x2e:
		{
			GameMessage *msg = APPEND_MESSAGE(0x45a);
			msg->appendObjectIDArgument(obj ? obj->getID() : 0);
			if (obj)
				commandButton->select(obj->getID(), true);
			break;
		}
		case 0x16:
		{
			if (cancellable && !primary && obj)
			{
				GameMessage *msg = APPEND_MESSAGE(0x458);
				msg->appendIntegerArgument(commandButton->getWeaponSlot());
				msg->appendObjectIDArgument(obj->getID());
			}
			else
			{
				GameMessage *msg = APPEND_MESSAGE(0x40c);
				msg->appendIntegerArgument(commandButton->getWeaponSlot());
				msg->appendIntegerArgument(commandButton->getMaxShotsToFire());
			}
			break;
		}
		case 0x1f:
		{
			Object *center = ThePlayerList->getLocalPlayer()->findNaturalCommandCenter();
			if (!center)
				break;
			GameMessage *msg = APPEND_MESSAGE(0x40f);
			msg->appendIntegerArgument(commandButton->getSpecialPowerTemplate()->getID());
			msg->appendIntegerArgument(commandButton->getOptions());
			msg->appendObjectIDArgument(center->getID());
			break;
		}
		case 0x24:
		{
			GameMessage *msg = APPEND_MESSAGE(0x455);
			msg->appendIntegerArgument(commandButton->getSpecialPowerTemplate()->getID());
			msg->appendIntegerArgument(commandButton->getOptions());
			msg->appendObjectIDArgument(0);
			if (commandButton->getCommandTrigger().isNotEmpty())
			{
				const CommandButton *extra = TheControlBar->findCommandButton(commandButton->getCommandTrigger());
				GameMessage *extraMsg = APPEND_MESSAGE(0x455);
				extraMsg->appendIntegerArgument(extra->getSpecialPowerTemplate()->getID());
				extraMsg->appendIntegerArgument(extra->getOptions());
				extraMsg->appendObjectIDArgument(0);
			}
			break;
		}
		case 0x17:
		{
			commandButton->markUsed(obj, true);
			if (cancellable && !primary && obj)
			{
				GameMessage *msg = APPEND_MESSAGE(0x457);
				msg->appendIntegerArgument(commandButton->getSpecialPowerTemplate()->getSpecialPowerType());
				msg->appendObjectIDArgument(obj->getID());
			}
			else
			{
				GameMessage *msg = APPEND_MESSAGE(0x40f);
				msg->appendIntegerArgument(commandButton->getSpecialPowerTemplate()->getID());
				msg->appendIntegerArgument(commandButton->getOptions());
				msg->appendObjectIDArgument(0);
				if (!commandButton->getCommandTrigger().isEmpty())
				{
					const CommandButton *extra = TheControlBar->findCommandButton(commandButton->getCommandTrigger());
					if ((extra ? extra->getCommandType() : 0) == 0x17)
					{
						GameMessage *extraMsg = APPEND_MESSAGE(0x40f);
						extraMsg->appendIntegerArgument(extra->getSpecialPowerTemplate()->getID());
						extraMsg->appendIntegerArgument(extra->getOptions());
						extraMsg->appendObjectIDArgument(0);
					}
				}
			}
			break;
		}
		case 0x18:
		{
			if (!player)
				break;
			ScienceType science = SCIENCE_INVALID;
			for (unsigned int i = 0; i < commandButton->getScienceVec().size(); ++i)
			{
				science = commandButton->getScienceVec()[i];
				if (!player->hasScience(science) && TheScienceStore->playerHasPrereqsForScience(player, science))
				{
					int points = player->getSciencePurchasePoints();
					if (TheScienceStore->getSciencePurchaseCost(science) <= points)
						break;
				}
			}
			if (science == SCIENCE_INVALID)
			{
				switchToContext(CB_CONTEXT_NONE, 0);
				break;
			}
			GameMessage *msg = APPEND_MESSAGE(0x413);
			msg->appendIntegerArgument(player->getPlayerIndex());
			msg->appendIntegerArgument(science);
			m_uiDirty = true;
			if (commandButton->getCommandTrigger().isNotEmpty())
			{
				const CommandButton *extra = TheControlBar->findCommandButton(commandButton->getCommandTrigger());
				GameMessage *extraMsg = APPEND_MESSAGE(0x455);
				extraMsg->appendIntegerArgument(extra->getSpecialPowerTemplate()->getID());
				extraMsg->appendIntegerArgument(extra->getOptions());
				extraMsg->appendObjectIDArgument(0);
			}
			break;
		}
		case 0x23:
		{
			if (m_currContext == CB_CONTEXT_MULTI_SELECT)
			{
				const DrawableList *list = TheInGameUI->getAllSelectedDrawables();
				Bool found = false;
				CommandUnitCountMap counts;
				int chosen = -1;
				for (DrawableList::const_iterator it = list->begin(); it != list->end(); ++it)
				{
					Drawable *draw = *it;
					if (!draw || !draw->getObject())
						continue;
					ObjectInterface1BFE20 *change = (ObjectInterface1BFE20 *)draw->getObject()->unidentified_001BFE20();
					if (!change)
						continue;
					const ThingTemplate *what = change->getThingTemplate();
					if (!what)
						continue;
					int key = what->getTemplateID();
					CommandUnitCountMap::iterator existing = counts.find(key);
					if (existing != counts.end())
						++existing->second;
					else
						counts.insert(_STL::make_pair(key, 1));
					found = true;
				}
				int highest = 0;
				for (CommandUnitCountMap::iterator count = counts.begin(); count != counts.end(); ++count)
				{
					if (highest < count->second)
					{
						chosen = count->first;
						highest = count->second;
					}
				}
				if (found && chosen != -1)
				{
					for (DrawableList::const_iterator it = list->begin(); it != list->end(); ++it)
					{
						Drawable *draw = *it;
						if (draw)
						{
							Object *selected = draw->getObject();
							if (selected)
							{
								if (selected->unidentified_001BFE20())
								{
									GameMessage *msg = APPEND_MESSAGE(0x45f);
									msg->appendObjectIDArgument(selected->getID());
									msg->appendIntegerArgument(chosen);
								}
							}
						}
					}
				}
			}
			else
			{
				if (!obj)
					break;
				GameMessage *msg = APPEND_MESSAGE(0x452);
				msg->appendObjectIDArgument(obj->getID());
			}
			if (obj)
				commandButton->markUsed(obj, true);
			break;
		}
		case 0x32:
			if (commandButton->getThingTemplate())
			{
				GameMessage *msg = APPEND_MESSAGE(0x45f);
				msg->appendIntegerArgument(0);
				msg->appendIntegerArgument(commandButton->getThingTemplate()->getTemplateID());
			}
			break;
		case 0x25:
			APPEND_MESSAGE(0x453);
			break;
		default:
			return CBC_COMMAND_NOT_USED;
	}
	return CBC_COMMAND_USED;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?getCommandTrigger@CommandButton@@QBE?AVAsciiString@@XZ=?copyStringAt184@Rva004A3C00Host@@QAE?AV?$BFMERetailStringBase@D@@XZ")
#pragma comment(linker, "/alternatename:?m_containData@ControlBar@@1PAUContainEntry@@A=?m_containData@ControlBar@@1PAUContainEntry@1@A")
