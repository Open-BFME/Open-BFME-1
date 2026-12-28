// cl: /DNDEBUG /MD /EHsc
// SpecialPowerUpdateModule::SpecialPowerUpdateModule, retail 0x0026AE90, 263 bytes.
//
// In BFME this module is an update module and a special power module at once, so
// its constructor repeats the timer set-up of SpecialPowerModule's. The retail
// thunk table confirms the name, and the constructors of DeflectSpecialPower,
// SiegeDeploySpecialPower, SiegeDeployHordeSpecialPower and
// WeaponModeSpecialPowerUpdate call it. The BFME 2 reference has the same body in
// WeaponModeSpecialPowerUpdateBaseCtor.cpp.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"

typedef unsigned int UnsignedInt;
typedef int Int;
typedef bool Bool;
typedef float Real;

class Thing;
class Object;
class ModuleData;

// friend_getFinalOverride is recursive and inline in the header; retail unrolls
// the walk twice and calls the out-of-line copy for the rest.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	Overridable *friend_getFinalOverride(void)
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

	// Retail unrolls the walk twice in its callers. Spelling the first step here
	// leaves the out-of-line copy above as the plain retail loop.
	__forceinline Overridable *walkFinalOverride(void)
	{
		if (m_nextOverride)
			return m_nextOverride->friend_getFinalOverride();
		return this;
	}

protected:
	Overridable *m_nextOverride;		// +0x04
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SpecialPower.h
class SpecialPowerTemplate : public Overridable
{
public:
	Bool isSharedNSync(void) const
	{
		const SpecialPowerTemplate *self = (const SpecialPowerTemplate *)
			const_cast<SpecialPowerTemplate *>(this)->walkFinalOverride();
		return self->m_sharedNSync;
	}

private:
	char m_unreconstructed_08[0x115 - 8];
	Bool m_sharedNSync;		// +0x115
};

class SpecialPowerUpdateModuleData
{
public:
	char m_unreconstructed_00[8];
	SpecialPowerTemplate *m_specialPowerTemplate;	// +0x08
	char m_unreconstructed_0C[0x1cc - 0x0c];
	Bool m_startsPaused;				// +0x1CC
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	UnsignedInt getFrame(void) const { return m_frame; }

private:
	char m_unreconstructed_00[0x3c];
	UnsignedInt m_frame;
};

extern GameLogic *TheGameLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class Module
{
public:
	virtual ~Module();

protected:
	const ModuleData *m_moduleData;		// +0x04
};

class ObjectModule : public Module
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();

protected:
	Object *m_object;			// +0x08
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

class __declspec(novtable) BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModule(Thing *thing, const ModuleData *moduleData) : ObjectModule(thing, moduleData) {}
	BFME_BEHAVIOR_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
enum UpdateSleepTime
{
	UPDATE_SLEEP_FOREVER = 0x3fffffff
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update(void) = 0;
};

class __declspec(novtable) UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_unreconstructed_1C(-1)
	{
	}

protected:
	void setWakeFrame(Object *object, UpdateSleepTime wakeDelay);

private:
	UnsignedInt m_nextCallFrameAndPhase;	// +0x14
	Int m_indexInLogic;			// +0x18
	Int m_unreconstructed_1C;		// +0x1C, BFME
public:
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerUpdateModule.h
// Its vtable is recorded under the address-derived name.
class Rva0026A700
{
public:
	virtual void updateInterfaceSlot00(void) = 0;
};
typedef Rva0026A700 SpecialPowerUpdateInterface;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerModule.h
// Its vtable is recorded under the address-derived name.
class Rva00267FC0
{
public:
	virtual void slot00(void) const = 0;
	virtual void slot01(void) const = 0;
	virtual Real getPercentReady(void) const = 0;			// +0x08
	virtual void slot03(void) const = 0;
	virtual void slot04(void) const = 0;
	virtual void slot05(void) const = 0;
	virtual const SpecialPowerTemplate *getSpecialPowerTemplate(void) const = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot09(void) = 0;
	virtual void pauseCountdown(Bool pause) = 0;			// +0x28
	virtual void slot11(void) = 0;
	virtual void slot12(void) = 0;
	virtual void slot13(void) = 0;
	virtual void slot14(void) = 0;
	virtual void slot15(void) = 0;
	virtual void startPowerRecharge(void) = 0;			// +0x40
};
typedef Rva00267FC0 SpecialPowerModuleInterface;

// SpecialPowerUpdateModule's five retail vtables. Two of them are recorded under the
// names of the address-derived class that its destructor at 0x0026A710 is filed under.
extern const void *g_Va010B7F24[];		// ObjectModule
extern const void *g_Va010B7E60[];		// BehaviorModuleInterface
extern const void *g_Va010B7E50[];		// UpdateModuleInterface
extern "C" const void *__identifier("??_7Rva0026A710DeepDtor@@6BRva0026A710DeepDtorL2M0@@@")[];	// SpecialPowerUpdateInterface
extern "C" const void *__identifier("??_7Rva0026A710DeepDtor@@6BRva0026A710DeepDtorL2M1@@@")[];	// SpecialPowerModuleInterface

class __declspec(novtable) SpecialPowerUpdateModule : public UpdateModule,
	public SpecialPowerUpdateInterface,
	public SpecialPowerModuleInterface
{
public:
	SpecialPowerUpdateModule(Thing *thing, const ModuleData *moduleData);

	virtual Real getPercentReady(void) const;
	virtual const SpecialPowerTemplate *getSpecialPowerTemplate(void) const
	{
		return getSpecialPowerModuleData()->m_specialPowerTemplate;
	}
	virtual void pauseCountdown(Bool pause)
	{
		if (pause)
		{
			if (m_pausedCount == 0)
			{
				m_pausedOnFrame = TheGameLogic->getFrame();
				m_pausedPercent = getPercentReady();
			}
			++m_pausedCount;
		}
	}
	virtual void startPowerRecharge(void);

protected:
	virtual ~SpecialPowerUpdateModule();

	const SpecialPowerUpdateModuleData *getSpecialPowerModuleData(void) const
	{
		return (const SpecialPowerUpdateModuleData *)m_moduleData;
	}
	Object *getObject(void) const { return m_object; }

	UnsignedInt m_availableOnFrame;		// +0x28
	Int m_pausedCount;			// +0x2C
	UnsignedInt m_pausedOnFrame;		// +0x30
	Real m_pausedPercent;			// +0x34
};

// ??0SpecialPowerUpdateModule@@QAE@PAVThing@@PBVModuleData@@@Z
SpecialPowerUpdateModule::SpecialPowerUpdateModule(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	// ObjectModule, BehaviorModuleInterface, UpdateModuleInterface,
	// SpecialPowerUpdateInterface and SpecialPowerModuleInterface in turn.
	((const void ***)this)[0] = g_Va010B7F24;
	((const void ***)this)[3] = g_Va010B7E60;
	((const void ***)this)[4] = g_Va010B7E50;
	((const void ***)this)[8] = __identifier("??_7Rva0026A710DeepDtor@@6BRva0026A710DeepDtorL2M0@@@");
	((const void ***)this)[9] = __identifier("??_7Rva0026A710DeepDtor@@6BRva0026A710DeepDtorL2M1@@@");

	m_availableOnFrame = 0;
	m_pausedCount = 0;
	m_pausedOnFrame = 0;
	m_pausedPercent = 0.0f;

	if (!getSpecialPowerTemplate()->isSharedNSync())
		startPowerRecharge();

	// Some special powers have to be activated by an upgrade first, so keep the timer
	// from running until then.
	if (getSpecialPowerModuleData()->m_startsPaused)
		pauseCountdown(true);

	setWakeFrame(getObject(), UPDATE_SLEEP_FOREVER);
}
