// ?onObjectCreated@BattlePlanUpdate@@UAEXXZ
// BFME stores the module data at +0x04, its object at +0x08, and the audio
// members at the offsets used below. The local views keep those retail offsets
// while the method body follows the Zero Hour implementation.

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug
// stlport

#include "../../../../../inputs/reference/shims/stringinline/StringInline.h"

#include "../../../../Include/Common/ScalarTypes.h"


enum
{
	WEAPONSET_VETERAN = 0,
	PRIMARY_WEAPON = 0,
	LOCKED_TEMPORARILY = 1,
	TURRET_INVALID = -1
};

enum WhichTurretType
{
	WHICH_TURRET_INVALID = -1
};

class SpecialPowerTemplate;
class SpecialPowerModuleInterface;
class AIUpdateInterface;

class Object
{
public:
	SpecialPowerModuleInterface *getSpecialPowerModule(const SpecialPowerTemplate *specialPowerTemplate) const;
	void setWeaponLock(Int weapon, Int lock);

	AIUpdateInterface *getAI(void) const
	{
		return *(AIUpdateInterface **)((unsigned char *)this + 0x204);
	}
};

class AudioEventRTS
{
public:
	void setEventName(AsciiString eventName);
};

class AIUpdateInterface
{
public:
	WhichTurretType getWhichTurretForCurWeapon(void) const;
	void setTurretEnabled(WhichTurretType turret, Bool enable);
};

// Retail reaches these three members through incremental-link thunks; call the
// thunk directly instead of aliasing a stand-in name to it.
extern void j_000401bf();
extern void j_000346a3();
extern void j_0002abbc();

class BattlePlanUpdateModuleData
{
public:
	unsigned char m_pad00[8];
	SpecialPowerTemplate *m_specialPowerTemplate;
	unsigned char m_pad0c[0x10];
	AsciiString m_bombardmentUnpackName;
	AsciiString m_bombardmentPackName;
	AsciiString m_bombardmentMessageLabel;
	AsciiString m_bombardmentAnnouncementName;
	AsciiString m_searchAndDestroyUnpackName;
	AsciiString m_searchAndDestroyIdleName;
	AsciiString m_searchAndDestroyPackName;
	AsciiString m_searchAndDestroyMessageLabel;
	AsciiString m_searchAndDestroyAnnouncementName;
	AsciiString m_holdTheLineUnpackName;
	AsciiString m_holdTheLinePackName;
	AsciiString m_holdTheLineMessageLabel;
	AsciiString m_holdTheLineAnnouncementName;
};

class BattlePlanUpdate
{
public:
	virtual void onObjectCreated(void);

	BattlePlanUpdateModuleData *m_moduleData;
	Object *m_object;
	unsigned char m_pad0c[0x2c];
	SpecialPowerModuleInterface *m_specialPowerModule;
	Bool m_invalidSettings;
};

extern "C" void __identifier("?handle@Gen001C9A10@@QAEXH@Z")() throw(...);
class BfmeObjE10
{
public:
	__forceinline void actionA(Int flag)
	{
		union { void (*symbol)(); void (BfmeObjE10::*member)(Int); } call;
		call.symbol = &__identifier("?handle@Gen001C9A10@@QAEXH@Z");
		(this->*call.member)(flag);
	}
// Nothing defines this name; its pin is the five-byte ILT ?j_000348ec@@YAXXZ
// (game/gen_small/thunks_025.cpp, matched gen-thunk, target 0x005c9a10), so bind it there.

};

void BattlePlanUpdate::onObjectCreated(void)
{
	Object *obj = m_object;
	const BattlePlanUpdateModuleData *data = m_moduleData;

	if (!data->m_specialPowerTemplate)
	{
		m_invalidSettings = true;
		return;
	}

	typedef SpecialPowerModuleInterface *(Object::*GetSpecialPowerModule)(const SpecialPowerTemplate *);
	union { void (*fn)(); GetSpecialPowerModule call; } getSpecialPowerModule = { j_000401bf };
	m_specialPowerModule = (obj->*getSpecialPowerModule.call)(data->m_specialPowerTemplate);

	((AudioEventRTS *)((unsigned char *)this + 0xb4))->setEventName(data->m_bombardmentUnpackName);
	((AudioEventRTS *)((unsigned char *)this + 0x274))->setEventName(data->m_bombardmentPackName);
	((AudioEventRTS *)((unsigned char *)this + 0x434))->setEventName(data->m_bombardmentAnnouncementName);
	((AudioEventRTS *)((unsigned char *)this + 0x194))->setEventName(data->m_searchAndDestroyUnpackName);
	((AudioEventRTS *)((unsigned char *)this + 0x354))->setEventName(data->m_searchAndDestroyPackName);
	((AudioEventRTS *)((unsigned char *)this + 0x6d4))->setEventName(data->m_searchAndDestroyIdleName);
	((AudioEventRTS *)((unsigned char *)this + 0x514))->setEventName(data->m_searchAndDestroyAnnouncementName);
	((AudioEventRTS *)((unsigned char *)this + 0x124))->setEventName(data->m_holdTheLineUnpackName);
	((AudioEventRTS *)((unsigned char *)this + 0x2e4))->setEventName(data->m_holdTheLinePackName);
	((AudioEventRTS *)((unsigned char *)this + 0x4a4))->setEventName(data->m_holdTheLineAnnouncementName);

	((BfmeObjE10 *)m_object)->actionA(WEAPONSET_VETERAN);
	AIUpdateInterface *ai = obj->getAI();
	if (ai)
	{
		obj->setWeaponLock(PRIMARY_WEAPON, LOCKED_TEMPORARILY);
	}

	ai = m_object->getAI();
	if (ai)
	{
		typedef WhichTurretType (AIUpdateInterface::*GetWhichTurret)() const;
		union { void (*fn)(); GetWhichTurret call; } getWhichTurret = { j_000346a3 };
		WhichTurretType tur = (ai->*getWhichTurret.call)();
		if (tur != TURRET_INVALID)
		{
			typedef void (AIUpdateInterface::*SetTurretEnabled)(WhichTurretType, Bool);
			union { void (*fn)(); SetTurretEnabled call; } setTurretEnabled = { j_0002abbc };
			(ai->*setTurretEnabled.call)(tur, false);
		}
	}
}
