// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x0022A860 (739 B): RiderChangeContain::onContaining, slot 17 of the
// contain interface table 0x010AC870. The receiver is that interface at +0x20, so
// the owning object is at this-0x18 and the module data at this-0x1C.
//
// A rider that is no ally goes straight to the base. Otherwise the container takes
// over a selected rider's selection, finds the rider among its eight rider slots,
// applies that slot's model condition, weapon set, status, command set and
// locomotor set, is marked as detected if stealthed, takes over the rider's
// experience and then calls the base. Zero Hour has the same function; BFME 2's
// is at 0x0047E5D4.
//
// Retail 0x0022AC00 (808 B): RiderChangeContain::onRemoving, the next slot. A dead
// container destroys the rider when its module data asks for that; otherwise the
// rider slot's model condition, weapon set and status are cleared and the
// experience goes back. A container that is not just changing riders hands its
// selection to the rider and scuttles itself. The ledger already gives the plain
// name to another address, so this one carries its own. BFME 2's is at 0x0047E7CF.

#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#include "ascii_string.h"
#include "../../../../Include/Common/ScalarTypes.h"

typedef UnsignedInt ObjectID;

enum Relationship
{
	ENEMIES = 0,
	NEUTRAL = 1,
	ALLIES = 2
};

enum
{
	OBJECT_STATUS_UNSELECTABLE = 3,
	OBJECT_STATUS_IMMOBILE = 48,
	OBJECT_STATUS_RIDER_CONTAINED = 39
};

enum
{
	MODELCONDITION_DOOR_1_CLOSING = 22
};

enum NameKeyType { NAMEKEY_INVALID = 0 };

enum
{
	MAX_RIDERS = 8
};

template <int N> class Rva0022A860Slots : public Rva0022A860Slots<N - 1>
{
public:
	virtual void gap(char (*)[N]);
};
template <> class Rva0022A860Slots<0>
{
};

template <int NUMBITS> class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };

	BitFlags() { }
	BitFlags(BogusInitType, Int bit1, Int bit2) { m_bits.set(bit1); m_bits.set(bit2); }
	BitFlags(BogusInitType, UnsignedInt bit) { m_bits.set(bit); }
	Bool test(Int bit) const { return m_bits[bit]; }
	void set(Int bit) { m_bits.set(bit); }

protected:
	_STL::bitset<NUMBITS> m_bits;
};
typedef BitFlags<86> ObjectStatusMaskType;

class ModelConditionFlags : public BitFlags<320>
{
public:
	ModelConditionFlags() { }
	ModelConditionFlags(BogusInitType, Int bit1, Int bit2) : BitFlags<320>(kInit, bit1, bit2) { }
	Bool test(Int bit) const { return m_bits[bit]; }
	void set(Int bit) { m_bits.set(bit, 1); }
};

class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

private:
	Overridable *m_nextOverride;				// +0x04
};

class ThingTemplate : public Overridable
{
public:
	Bool isEquivalentTo(const ThingTemplate *tmplate) const;
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};
class ThingFactory;
extern ThingFactory *TheThingFactory;

class Drawable
{
public:
	Bool isSelected() const { return m_selected; }

private:
	char m_pad000[0x3ac];
	Bool m_selected;							// +0x3AC
};

class GameMessage
{
public:
	void appendBooleanArgument(Bool arg);
	void appendObjectIDArgument(ObjectID id);
};

class MessageStream : public Rva0022A860Slots<13>
{
public:
	virtual GameMessage *appendMessage(Int type);	// +0x34
};
extern MessageStream *TheMessageStream;

class InGameUI : public Rva0022A860Slots<56>
{
public:
	virtual void selectDrawable(Drawable *draw);	// +0xE0
	virtual void deselectDrawable(Drawable *draw);	// +0xE4
	virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
	virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65();
	virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69();
	virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73();
	virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77();
	virtual void s78(); virtual void s79(); virtual void s80(); virtual void s81();
	virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85();
	virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89();
	virtual void s90(); virtual void s91(); virtual void s92();
	virtual void setDisplayedMaxWarning(Bool show);	// +0x174
};
extern InGameUI *TheInGameUI;

class ControlBar
{
public:
	void markUIDirty() { m_UIDirty = true; }

private:
	char m_pad00[0x24];
	Bool m_UIDirty;								// +0x24
};
extern ControlBar *TheControlBar;

class AIUpdateInterface : public Rva0022A860Slots<127>
{
public:
	Bool bfmeBlocksFormationRefresh();
	virtual void chooseLocomotorSet(Int set);	// +0x1FC
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

class Module;

class StealthUpdate
{
public:
	void markAsDetected(UnsignedInt numFrames, Bool forceFriendly);
};

class Rva001B2040
{
public:
	void copyFields(void *from);
};

class ExperienceTracker
{
public:
	void setExperienceAndLevel(Real experience, Bool provideFeedback);
};

class Gen001C9AC0
{
public:
	void handle(Int weaponSetFlag);
};

class Player;

class PlayerList
{
public:
	Player *getLocalPlayer() const { return m_local; }

private:
	char m_pad00[0x0c];
	Player *m_local;							// +0x0C
};
extern PlayerList *ThePlayerList;

class Object;

class GameLogic
{
public:
	void destroyObject(Object *obj);
	UnsignedInt getFrame() const { return m_frame; }

private:
	char m_pad00[0x3c];
	UnsignedInt m_frame;						// +0x3C
};
extern GameLogic *TheGameLogic;

class Gen001C9A10
{
public:
	void handle(Int weaponSetFlag);
};

class Object;

class BFMEObjectStealthQuery
{
public:
	Bool isStealthedAndUndetected(const Object *viewer) const;
};

class Object : public Rva0022A860Slots<10>
{
	friend class RiderChangeContain;
public:
	virtual Drawable *getDrawable() const;		// +0x28

	Relationship getRelationship(const Object *that) const;
	void notifyModelConditionChanged();
	Player *getControllingPlayer() const;
	void clearAndSetModelConditionFlags(const BitFlags<320> &clear, const BitFlags<320> &set);
	void clearModelConditionFlags(const ModelConditionFlags &clear)
	{
		ModelConditionFlags empty;
		clearAndSetModelConditionFlags(clear, empty);
	}
	Bool isEffectivelyDead() const { return (m_privateStatus & 1) != 0; }
	void clearWeaponSetFlag(const Int &wst) { ((Gen001C9AC0 *)this)->handle(wst); }
	void setStatus(const ObjectStatusMaskType &objectStatus, Bool set);
	__forceinline void setStatusBit(Int status, Bool set) { setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, status), set); }

	const ThingTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->getFinalOverride();
	}
	ObjectID getID() const { return m_id; }
	AIUpdateInterface *getAI() const { return m_ai; }

	__forceinline void setModelConditionState(Int mc)
	{
		if (m_modelConditionFlags.test(mc) == 0)
		{
			m_modelConditionFlags.set(mc);
			notifyModelConditionChanged();
		}
	}
	void setWeaponSetFlag(const Int &wst) { ((Gen001C9A10 *)this)->handle(wst); }
	__forceinline void setCommandSetStringOverride(AsciiString newCommandSet)
	{
		m_commandSetStringOverride = newCommandSet;
	}

protected:
	Module *findModule(NameKeyType key) const;

private:
	const ThingTemplate *m_template;			// +0x04
	char m_pad008[0x74 - 0x08];
	ObjectID m_id;								// +0x74
	char m_pad078[0x110 - 0x78];
	ModelConditionFlags m_modelConditionFlags;	// +0x110
	char m_pad138[0x204 - 0x138];
	AIUpdateInterface *m_ai;					// +0x204
	char m_pad208[0x210 - 0x208];
	ExperienceTracker *m_experienceTracker;		// +0x210
	char m_pad214[0x328 - 0x214];
	AsciiString m_commandSetStringOverride;		// +0x328
	char m_pad32C[0x344 - 0x32c];
	UnsignedByte m_privateStatus;				// +0x344
};

struct RiderInfo
{
	AsciiString m_templateName;					// +0x00
	Int m_weaponSetFlag;						// +0x04
	Int m_modelConditionFlagType;				// +0x08
	UnsignedInt m_objectStatusType;				// +0x0C
	AsciiString m_commandSet;					// +0x10
	Int m_locomotorSetType;						// +0x14
};

class RiderChangeContainModuleData
{
public:
	char m_pad000[0x24c];
	RiderInfo m_riders[MAX_RIDERS];				// +0x24C
	UnsignedInt m_scuttleDelay;					// +0x30C
	Int m_scuttleState;							// +0x310
	Bool m_destroyRiderWithVehicle;				// +0x314
};

class RiderChangeContainModuleBase
{
public:
	virtual void s00();

protected:
	const RiderChangeContainModuleData *m_moduleData;	// +0x04
	Object *m_object;							// +0x08
	char m_pad0C[0x20 - 0x0C];
};

// The base onRemoving at 0x0022BDE0 is rowed under this address-named view of
// the same interface.
class Rva0022BDE0Obj
{
public:
	void apply(Object *rider);
};

// Contain interface entered at +0x20; the base onContaining at 0x0022B3E0
// is rowed under SiegeEngineContain with the same receiver.
class SiegeEngineContain : public Rva0022A860Slots<17>
{
public:
	virtual void onContaining(Object *rider, Bool wasSelected);
	virtual void onRemovingRva0022AC00(Object *rider);

protected:
	void baseOnRemoving(Object *rider) { ((Rva0022BDE0Obj *)this)->apply(rider); }
};

class RiderChangeContain : public RiderChangeContainModuleBase, public SiegeEngineContain
{
public:
	virtual void onContaining(Object *rider, Bool wasSelected);
	virtual void onRemovingRva0022AC00(Object *rider);

private:
	Object *getObject() const { return m_object; }
	const RiderChangeContainModuleData *getRiderChangeContainModuleData() const { return m_moduleData; }

	char m_pad24[0x108 - 0x24];
	UnsignedInt m_scuttledOnFrame;				// +0x108
	Bool m_containing;							// +0x10C
};

void RiderChangeContain::onContaining(Object *rider, Bool wasSelected)
{
	Object *obj = getObject();
	if (obj->getRelationship(rider) != ALLIES)
	{
		SiegeEngineContain::onContaining(rider, wasSelected);
		return;
	}

	m_containing = true;

	Drawable *containDraw = getObject()->getDrawable();
	if (containDraw && wasSelected && !containDraw->isSelected())
	{
		GameMessage *teamMsg = TheMessageStream->appendMessage(0x3E9);
		teamMsg->appendBooleanArgument(false);
		teamMsg->appendObjectIDArgument(getObject()->getID());
		TheInGameUI->selectDrawable(containDraw);
		TheInGameUI->setDisplayedMaxWarning(false);
	}

	const RiderChangeContainModuleData *data = getRiderChangeContainModuleData();
	for (Int i = 0; i < MAX_RIDERS; i++)
	{
		const ThingTemplate *thing = ((BfmeThingFactory *)TheThingFactory)->findTemplate(data->m_riders[i].m_templateName);
		if (thing->isEquivalentTo(rider->getTemplate()))
		{
			obj->setModelConditionState(data->m_riders[i].m_modelConditionFlagType);
			obj->setWeaponSetFlag(data->m_riders[i].m_weaponSetFlag);
			obj->setStatusBit(data->m_riders[i].m_objectStatusType, true);
			rider->setStatusBit(OBJECT_STATUS_RIDER_CONTAINED, true);
			obj->setCommandSetStringOverride(data->m_riders[i].m_commandSet);
			TheControlBar->markUIDirty();

			AIUpdateInterface *ai = obj->getAI();
			if (ai)
				ai->chooseLocomotorSet(data->m_riders[i].m_locomotorSetType);

			if (((BFMEObjectStealthQuery *)obj)->isStealthedAndUndetected(0))
			{
				static const NameKeyType key = TheNameKeyGenerator->nameToKey("StealthUpdate");
				StealthUpdate *stealth = (StealthUpdate *)obj->findModule(key);
				if (stealth)
					stealth->markAsDetected(0, true);
			}

			ExperienceTracker *bikeTracker = obj->m_experienceTracker;
			ExperienceTracker *riderTracker = rider->m_experienceTracker;
			((Rva001B2040 *)bikeTracker)->copyFields(rider);
			riderTracker->setExperienceAndLevel(0.0f, true);
			break;
		}
	}

	SiegeEngineContain::onContaining(rider, wasSelected);
	m_containing = false;
}

void RiderChangeContain::onRemovingRva0022AC00(Object *rider)
{
	Object *bike = getObject();
	const RiderChangeContainModuleData *data = getRiderChangeContainModuleData();
	if (bike->getRelationship(rider) != ALLIES)
	{
		baseOnRemoving(rider);
		return;
	}

	if (data->m_destroyRiderWithVehicle && bike->isEffectivelyDead())
	{
		TheGameLogic->destroyObject(rider);
		return;
	}

	baseOnRemoving(rider);

	for (Int i = 0; i < MAX_RIDERS; i++)
	{
		const ThingTemplate *thing = ((BfmeThingFactory *)TheThingFactory)->findTemplate(data->m_riders[i].m_templateName);
		if (thing->isEquivalentTo(rider->getTemplate()))
		{
			bike->clearModelConditionFlags(ModelConditionFlags(ModelConditionFlags::kInit, data->m_riders[i].m_modelConditionFlagType, MODELCONDITION_DOOR_1_CLOSING));
			bike->clearWeaponSetFlag(data->m_riders[i].m_weaponSetFlag);
			bike->setStatusBit(data->m_riders[i].m_objectStatusType, false);

			if (rider->getControllingPlayer() != 0)
			{
				ExperienceTracker *riderTracker = rider->m_experienceTracker;
				ExperienceTracker *bikeTracker = bike->m_experienceTracker;
				((Rva001B2040 *)riderTracker)->copyFields(rider);
				bikeTracker->setExperienceAndLevel(0.0f, true);
			}
			break;
		}
	}

	if (!m_containing)
	{
		Drawable *containDraw = bike->getDrawable();
		Drawable *riderDraw = rider->getDrawable();
		if (containDraw && riderDraw)
		{
			if (bike->getControllingPlayer() == ThePlayerList->getLocalPlayer() && containDraw->isSelected())
			{
				GameMessage *teamMsg = TheMessageStream->appendMessage(0x3E9);
				teamMsg->appendBooleanArgument(false);
				teamMsg->appendObjectIDArgument(rider->getID());
				TheInGameUI->selectDrawable(riderDraw);
				TheInGameUI->setDisplayedMaxWarning(false);

				teamMsg = TheMessageStream->appendMessage(0x3EC);
				teamMsg->appendObjectIDArgument(bike->getID());
				TheInGameUI->deselectDrawable(containDraw);
			}

			m_scuttledOnFrame = TheGameLogic->getFrame();
			bike->setStatusBit(OBJECT_STATUS_UNSELECTABLE, true);
			bike->setModelConditionState(data->m_scuttleState);
			if (!bike->getAI()->bfmeBlocksFormationRefresh())
				bike->setStatusBit(OBJECT_STATUS_IMMOBILE, true);
		}
	}
}
