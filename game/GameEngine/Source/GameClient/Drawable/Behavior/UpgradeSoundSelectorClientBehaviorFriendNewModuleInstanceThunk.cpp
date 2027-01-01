// cl: /DNDEBUG /MD /EHsc

// Allocate sixteen bytes, construct, return the pointer.
//
// The constructor is inlined into the factory rather than called: what is called
// is the base's, and the three vptr stores after it are the inlined body -- the
// second base's own vptr at +0xC, then this class's two, overwriting both. The
// object is returned unadjusted, so Module is the base at offset zero.
//
// The static's mangling is SA, which is cdecl, so the caller cleans and the
// function ends in a bare ret despite taking two arguments.
class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getIndexedSound@Rva00608530SoundSelector@@UAEPAURva00608530Sound@@I@Z" )() throw( ... );
extern "C" void __identifier( "?findMappedSound@UpgradeSoundSelectorClientBehavior@@UAEPAUBfmeSlotSD@@PAUBfmeKeySD@@@Z" )() throw( ... );
extern "C" void __identifier( "?getSelectedValue@Rva00608530SoundSelector@@UAE_NPAI@Z" )() throw( ... );
extern "C" void __identifier( "??_GUpgradeSoundSelectorClientBehavior@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00607F40Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00122030Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00607F10CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@UpgradeSoundSelectorClientBehavior@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00121CD0Ret12@@YGXPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00121CE0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class Module
{
public:
	virtual void unknownVirtual() = 0;

private:
	int m_04;
	int m_08;
public:
	BFME_TABLE_BASE
	virtual void moduleSlot01() = 0;
	virtual void moduleSlot02() = 0;
	virtual void moduleSlot03() = 0;
	virtual void moduleSlot04() = 0;
	virtual void moduleSlot05() = 0;
	virtual void moduleSlot06() = 0;
	virtual void moduleSlot07() = 0;
	virtual void moduleSlot08() = 0;
	virtual void moduleSlot09() = 0;
	virtual void moduleSlot10() = 0;
	virtual void moduleSlot11() = 0;
	virtual void moduleSlot12() = 0;
};

// ClientUpdateModule forwards to DrawableModule through ILT 0x00002874.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ClientUpdateModule.h
class DrawableModule : public Module
{
public:
	DrawableModule(Thing *thing, const ModuleData *moduleData);
};

class __declspec(novtable) ClientUpdateModule : public DrawableModule
{
public:
	template <class T>
	__forceinline ClientUpdateModule(T *thing, const ModuleData *moduleData)
		: DrawableModule(thing, moduleData) {}
};

class SoundSelectorInterface
{
public:
	virtual void unknownInterfaceVirtual() = 0;
public:
	BFME_TABLE_BASE
	virtual void soundSelectorInterfaceSlot01() = 0;
	virtual void soundSelectorInterfaceSlot02() = 0;
};

class UpgradeSoundSelectorClientBehavior : public ClientUpdateModule, public SoundSelectorInterface
{
public:
	UpgradeSoundSelectorClientBehavior(Thing *thing, const ModuleData *moduleData)
		: ClientUpdateModule(thing, moduleData) {}

	static Module *friend_newModuleInstance(Thing *thing, const ModuleData *moduleData);
public:
	BFME_TABLE_SLOT( unknownVirtual, Module, "??_GUpgradeSoundSelectorClientBehavior@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, Module, "?Rva00607F40Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, Module, "?name@Rva00122030Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Module, "?invoke@Rva00607F10CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Module, "?getModuleNameKey@UpgradeSoundSelectorClientBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, Module, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, Module, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, Module, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, Module, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, Module, "?Rva00121CD0Ret12@@YGXPAX00@Z" )
	BFME_TABLE_SLOT( moduleSlot10, Module, "?Rva00121CE0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( moduleSlot11, Module, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot12, Module, "?getRopeDrawInterface@W3DRopeDraw@@UAEPAVRopeDrawInterface@@XZ" )
public:
	BFME_TABLE_SLOT( unknownInterfaceVirtual, SoundSelectorInterface, "?getIndexedSound@Rva00608530SoundSelector@@UAEPAURva00608530Sound@@I@Z" )
	BFME_TABLE_SLOT( soundSelectorInterfaceSlot01, SoundSelectorInterface, "?findMappedSound@UpgradeSoundSelectorClientBehavior@@UAEPAUBfmeSlotSD@@PAUBfmeKeySD@@@Z" )
	BFME_TABLE_SLOT( soundSelectorInterfaceSlot02, SoundSelectorInterface, "?getSelectedValue@Rva00608530SoundSelector@@UAE_NPAI@Z" )
};

// ?friend_newModuleInstance@UpgradeSoundSelectorClientBehavior@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z
Module *UpgradeSoundSelectorClientBehavior::friend_newModuleInstance(Thing *thing, const ModuleData *moduleData)
{
	return new UpgradeSoundSelectorClientBehavior(thing, moduleData);
}
