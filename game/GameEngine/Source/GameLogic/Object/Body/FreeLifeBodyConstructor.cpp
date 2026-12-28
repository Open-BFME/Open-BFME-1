// cl: /DNDEBUG /MD /EHsc

// FreeLifeBody's constructor, retail 0x00213390.
//
// The base is RespawnBody, not BodyModule: the call goes to 0x00214650, which
// the ledger already carries under that name. The three module vftable pointers
// still land at +0x00, +0x0C and +0x10, so RespawnBody adds no interface of its
// own - what it adds is state, running to +0xE0 where this class's two flags sit.
//
// Three of the five members are copied out of the module data, which the base
// left at this+0x04. Retail loads that pointer before the vftable stores and
// dereferences it after. The store order is what says which members are in the
// member-init list and which are assigned in the body: an init list runs in
// declaration order, so +0xE0 and +0xE4 coming last means they are statements.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?m@Gen_0020e500@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?attemptDamage@FreeLifeBody@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?attemptHealing@ActiveBody@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0020DF90Part@@QAEMPAX@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0020DFC0Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getMaximumValue@GameClientRandomVariable@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?positiveRatio@Rva0020E150Value@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E190Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E1A0Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E180Owner@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva0020dee0Apply@Rva0020DEE0Inner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?updateBodyParticleSystems@Rva0020FE20ActiveBodyInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onVeterancyLevelChanged@ActiveBody@@UAEXW4VeterancyLevel@@0@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0020FB70@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?clear@Rva0020FB90@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020fac0@@QAE?AUAccessWord@@XZ" )() throw( ... );
extern "C" void __identifier( "?base@Rva0020FA70AllocProxy@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?get_value@RvaA2170Offset140Getter@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020fa90@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?mark@Rva0020FAA0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getValue@Offset94ByteGetterThunk@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020FAF0ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?operation@Rva00212610Owner@@QAEXM_N@Z" )() throw( ... );
extern "C" void __identifier( "?setMaxHealth@ActiveBody@@UAEXMW4MaxHealthChangeType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeRunBO@BfmeHostBO@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setSawCompleteGameList@PeerThreadClass@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?set3DWireFrameMode@W3DView@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?applyDamageScalar@BodyModule@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020DC60Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?rva0020E820@Rva0020E820@@QAE?AVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E850ChainedDword@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020e860@@QAEMXZ" )() throw( ... );
extern "C" void __identifier( "?getPair@Rva0020E870Subobject@@QBE?AVRva0020E870Pair@@XZ" )() throw( ... );
extern "C" void __identifier( "?internalChangeHealth@FreeLifeBody@@UAEXMPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?setIndestructible@ActiveBody@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020FB20@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?getSubdualDamageHealAmount@ActiveBody@@UBEMXZ" )() throw( ... );
extern "C" void __identifier( "?forwardAndFinish@Rva0020E100Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?ret4@Rva0020DC10Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?isCurrentlyPlaying@AudioManager@@UAE_NI@Z" )() throw( ... );
extern "C" void __identifier( "?ret4@Rva0020DC90Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0020DCA0Noop@@YGXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?base@Rva0020FA60AllocProxy@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?setAudioEventInfo@AudioEventRTS@@QBEXPBUAudioEventInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GFreeLifeBody@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002132E0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva002132D0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_00213440@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@FreeLifeBody@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?dispatch00210BA0@Rva00210BA0Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020e520@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva0020EB40ApplyModifiers@Rva0020EB40Owner@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeValue@Gen_0020FB30@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0020FB50@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?validateArmorAndDamageFX@ActiveBody@@MBEXXZ" )() throw( ... );
extern "C" void __identifier( "?doDamageFX@Rva0020F240Body@@IAEXPBVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?createParticleSystems@ActiveBody@@MAEXABVAsciiString@@PBVParticleSystemTemplate@@H@Z" )() throw( ... );
extern "C" void __identifier( "?deleteAllParticleSystems@ActiveBody@@IAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setCorrectDamageState@ActiveBody@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?rva002113a0@Rva002113A0Owner@@QAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;

protected:
	const ModuleData *getModuleData() const { return m_moduleData; }

private:
	const ModuleData *m_moduleData;		// +0x04
	unsigned char m_unmodelled_08[4];
public:
	BFME_TABLE_BASE
	virtual void behaviorModuleSlot01() = 0;
	virtual void behaviorModuleSlot02() = 0;
	virtual void behaviorModuleSlot03() = 0;
	virtual void behaviorModuleSlot04() = 0;
	virtual void behaviorModuleSlot05() = 0;
	virtual void behaviorModuleSlot06() = 0;
	virtual void behaviorModuleSlot07() = 0;
	virtual void behaviorModuleSlot08() = 0;
	virtual void behaviorModuleSlot09() = 0;
	virtual void behaviorModuleSlot10() = 0;
	virtual void behaviorModuleSlot11() = 0;
	virtual void behaviorModuleSlot12() = 0;
	virtual void behaviorModuleSlot13() = 0;
	virtual void behaviorModuleSlot14() = 0;
	virtual void behaviorModuleSlot15() = 0;
	virtual void behaviorModuleSlot16() = 0;
	virtual void behaviorModuleSlot17() = 0;
	virtual void behaviorModuleSlot18() = 0;
	virtual void behaviorModuleSlot19() = 0;
};

// Only the three fields this constructor reads.
struct FreeLifeBodyModuleData
{
	unsigned char m_unmodelled_00[0x64];
	int m_unmodelled_64;				// +0x64
	int m_unmodelled_68;				// +0x68
	bool m_unmodelled_6C;				// +0x6C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BodyModule.h
class BodyModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef BodyModuleInterface BehaviorModuleInterface;

class ModuleInterface
{
public:
	virtual void moduleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void moduleInterfaceSlot01() = 0;
	virtual void moduleInterfaceSlot02() = 0;
	virtual void moduleInterfaceSlot03() = 0;
	virtual void moduleInterfaceSlot04() = 0;
	virtual void moduleInterfaceSlot05() = 0;
	virtual void moduleInterfaceSlot06() = 0;
	virtual void moduleInterfaceSlot07() = 0;
	virtual void moduleInterfaceSlot08() = 0;
	virtual void moduleInterfaceSlot09() = 0;
	virtual void moduleInterfaceSlot10() = 0;
	virtual void moduleInterfaceSlot11() = 0;
	virtual void moduleInterfaceSlot12() = 0;
	virtual void moduleInterfaceSlot13() = 0;
	virtual void moduleInterfaceSlot14() = 0;
	virtual void moduleInterfaceSlot15() = 0;
	virtual void moduleInterfaceSlot16() = 0;
	virtual void moduleInterfaceSlot17() = 0;
	virtual void moduleInterfaceSlot18() = 0;
	virtual void moduleInterfaceSlot19() = 0;
	virtual void moduleInterfaceSlot20() = 0;
	virtual void moduleInterfaceSlot21() = 0;
	virtual void moduleInterfaceSlot22() = 0;
	virtual void moduleInterfaceSlot23() = 0;
	virtual void moduleInterfaceSlot24() = 0;
	virtual void moduleInterfaceSlot25() = 0;
	virtual void moduleInterfaceSlot26() = 0;
	virtual void moduleInterfaceSlot27() = 0;
	virtual void moduleInterfaceSlot28() = 0;
	virtual void moduleInterfaceSlot29() = 0;
	virtual void moduleInterfaceSlot30() = 0;
	virtual void moduleInterfaceSlot31() = 0;
	virtual void moduleInterfaceSlot32() = 0;
	virtual void moduleInterfaceSlot33() = 0;
	virtual void moduleInterfaceSlot34() = 0;
	virtual void moduleInterfaceSlot35() = 0;
	virtual void moduleInterfaceSlot36() = 0;
	virtual void moduleInterfaceSlot37() = 0;
	virtual void moduleInterfaceSlot38() = 0;
	virtual void moduleInterfaceSlot39() = 0;
	virtual void moduleInterfaceSlot40() = 0;
	virtual void moduleInterfaceSlot41() = 0;
	virtual void moduleInterfaceSlot42() = 0;
};

class RespawnBody : public BehaviorModule,
	public BodyModuleInterface,
	public ModuleInterface
{
public:
	RespawnBody( Thing *thing, const ModuleData *moduleData );
protected:
	virtual ~RespawnBody();

private:
	unsigned char m_unmodelled_14[ 0xE0 - 0x14 ];
public:
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?m@Gen_0020e500@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
};

class FreeLifeBody : public RespawnBody
{
public:
	FreeLifeBody( Thing *thing, const ModuleData *moduleData );
protected:
	virtual ~FreeLifeBody();

private:
	bool m_unmodelled_E0;			// +0xE0
	int m_unmodelled_E4;			// +0xE4
	bool m_unmodelled_E8;			// +0xE8
	int m_unmodelled_EC;			// +0xEC
	int m_unmodelled_F0;			// +0xF0
public:
	BFME_TABLE_SLOT( behaviorModuleAnchor, BehaviorModule, "??_GFreeLifeBody@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot01, BehaviorModule, "?Rva002132E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot02, BehaviorModule, "?name@Rva002132D0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot03, BehaviorModule, "?bfmeSeed@Gen_00213440@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot04, BehaviorModule, "?getModuleNameKey@FreeLifeBody@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot05, BehaviorModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot06, BehaviorModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot07, BehaviorModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot08, BehaviorModule, "?dispatch00210BA0@Rva00210BA0Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot09, BehaviorModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot10, BehaviorModule, "?m@Gen_0020e520@@QAE_NXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot11, BehaviorModule, "?rva0020EB40ApplyModifiers@Rva0020EB40Owner@@UAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot12, BehaviorModule, "?bfmeValue@Gen_0020FB30@@QBEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot13, BehaviorModule, "?apply@Rva0020FB50@@QAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot14, BehaviorModule, "?validateArmorAndDamageFX@ActiveBody@@MBEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot15, BehaviorModule, "?doDamageFX@Rva0020F240Body@@IAEXPBVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot16, BehaviorModule, "?createParticleSystems@ActiveBody@@MAEXABVAsciiString@@PBVParticleSystemTemplate@@H@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot17, BehaviorModule, "?deleteAllParticleSystems@ActiveBody@@IAEXXZ" )
	BFME_TABLE_SLOT( behaviorModuleSlot18, BehaviorModule, "?setCorrectDamageState@ActiveBody@@QAEX_N@Z" )
	BFME_TABLE_SLOT( behaviorModuleSlot19, BehaviorModule, "?rva002113a0@Rva002113A0Owner@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( moduleInterfaceAnchor, ModuleInterface, "?attemptDamage@FreeLifeBody@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot01, ModuleInterface, "?attemptHealing@ActiveBody@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot02, ModuleInterface, "?invoke@Rva0020DF90Part@@QAEMPAX@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot03, ModuleInterface, "?invoke@Rva0020DFC0Object@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot04, ModuleInterface, "?getMaximumValue@GameClientRandomVariable@@QBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot05, ModuleInterface, "?positiveRatio@Rva0020E150Value@@QBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot06, ModuleInterface, "?get@Rva0020E190Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot07, ModuleInterface, "?get@Rva0020E1A0Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot08, ModuleInterface, "?get@Rva0020E180Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot09, ModuleInterface, "?rva0020dee0Apply@Rva0020DEE0Inner@@QAEXH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot10, ModuleInterface, "?updateBodyParticleSystems@Rva0020FE20ActiveBodyInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot11, ModuleInterface, "?onVeterancyLevelChanged@ActiveBody@@UAEXW4VeterancyLevel@@0@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot12, ModuleInterface, "?set@Rva0020FB70@@QAEXI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot13, ModuleInterface, "?clear@Rva0020FB90@@QAEXI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot14, ModuleInterface, "?m@Gen_0020fac0@@QAE?AUAccessWord@@XZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot15, ModuleInterface, "?base@Rva0020FA70AllocProxy@@QBEPAXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot16, ModuleInterface, "?get_value@RvaA2170Offset140Getter@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot17, ModuleInterface, "?m@Gen_0020fa90@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot18, ModuleInterface, "?mark@Rva0020FAA0@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot19, ModuleInterface, "?getValue@Offset94ByteGetterThunk@@QBEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot20, ModuleInterface, "?get@Rva0020FAF0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot21, ModuleInterface, "?operation@Rva00212610Owner@@QAEXM_N@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot22, ModuleInterface, "?setMaxHealth@ActiveBody@@UAEXMW4MaxHealthChangeType@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot23, ModuleInterface, "?bfmeRunBO@BfmeHostBO@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot24, ModuleInterface, "?setSawCompleteGameList@PeerThreadClass@@QAEX_N@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot25, ModuleInterface, "?set3DWireFrameMode@W3DView@@UAEX_N@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot26, ModuleInterface, "?applyDamageScalar@BodyModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot27, ModuleInterface, "?get@Rva0020DC60Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot28, ModuleInterface, "?rva0020E820@Rva0020E820@@QAE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot29, ModuleInterface, "?get@Rva0020E850ChainedDword@@QBEHXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot30, ModuleInterface, "?m@Gen_0020e860@@QAEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot31, ModuleInterface, "?getPair@Rva0020E870Subobject@@QBE?AVRva0020E870Pair@@XZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot32, ModuleInterface, "?internalChangeHealth@FreeLifeBody@@UAEXMPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot33, ModuleInterface, "?setIndestructible@ActiveBody@@UAEX_N@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot34, ModuleInterface, "?get@Rva0020FB20@@QBEEXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot35, ModuleInterface, "?getSubdualDamageHealAmount@ActiveBody@@UBEMXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot36, ModuleInterface, "?forwardAndFinish@Rva0020E100Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot37, ModuleInterface, "?ret4@Rva0020DC10Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot38, ModuleInterface, "?isCurrentlyPlaying@AudioManager@@UAE_NI@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot39, ModuleInterface, "?ret4@Rva0020DC90Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot40, ModuleInterface, "?Rva0020DCA0Noop@@YGXPAX0@Z" )
	BFME_TABLE_SLOT( moduleInterfaceSlot41, ModuleInterface, "?base@Rva0020FA60AllocProxy@@QAEPAXXZ" )
	BFME_TABLE_SLOT( moduleInterfaceSlot42, ModuleInterface, "?setAudioEventInfo@AudioEventRTS@@QBEXPBUAudioEventInfo@@@Z" )
};

FreeLifeBody::FreeLifeBody( Thing *thing, const ModuleData *moduleData )
	: RespawnBody( thing, moduleData ),
	  m_unmodelled_E8( false ),
	  m_unmodelled_EC( -1 ),
	  m_unmodelled_F0( ((const FreeLifeBodyModuleData *)getModuleData())->m_unmodelled_68 )
{
	// Assigned in the body, not the member-init list. Retail writes these two
	// AFTER the three above, and an init list runs in declaration order - which
	// would put +0xE0 and +0xE4 first, since that is where they sit.
	m_unmodelled_E0 = ((const FreeLifeBodyModuleData *)getModuleData())->m_unmodelled_6C;
	m_unmodelled_E4 = ((const FreeLifeBodyModuleData *)getModuleData())->m_unmodelled_64;
}

FreeLifeBody::~FreeLifeBody()
{
}

// The carved retail body at 0x002132E0 contains only ret.
void Rva002132E0Noop(void)
{
}
