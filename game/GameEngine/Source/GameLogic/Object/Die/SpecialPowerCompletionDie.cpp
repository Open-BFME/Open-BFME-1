// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getClassMemoryPool@SpecialPowerCompletionDie@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00255F60@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00255E90Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;
class DamageInfo;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual void objectModuleAnchor();
	ObjectModule( Thing *, const ModuleData * );

protected:
	// The eight bytes this class used to carry unnamed. onDie reads both:
	// getObject() is [this-8] off the DieModuleInterface subobject, which is
	// object+0x08, and the module data is object+0x04.
	Object *getObject( void ) const { return m_obj; }
	const ModuleData *getModuleData( void ) const { return m_moduleData; }

private:
	const ModuleData *m_moduleData;			///< retail this+0x04
	Object *m_obj;							///< retail this+0x08
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleInterface
{
public:
	virtual void dieModuleInterfaceAnchor();
	virtual void onDie( const DamageInfo *damageInfo ) = 0;
};



// Reached as moduleData+0x08. Only the one member function is named; the
// DieModule::isDieApplicable wrapper below is inlined into onDie, which is why
// the receiver arrives as an `add ecx,8` on the module data rather than a call.
class DieMuxData
{
public:
	bool isDieApplicable( const Object *obj, const DamageInfo *damageInfo ) const;	///< ILT 0x000357D8
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleData
{
public:
	unsigned char m_unreconstructed_00[8];
	DieMuxData m_dieMuxData;				///< retail moduleData+0x08
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModule : public ObjectModule,
	public BehaviorModuleInterface,
	public DieModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	const DieModuleData *getDieModuleData( void ) const
	{
		return (const DieModuleData *)getModuleData();
	}

	// Not a separate body in retail -- it inlines into onDie, and it is what
	// makes onDie materialise the object base in a register instead of indexing
	// off the DieModuleInterface subobject it is entered with.
protected:
	bool isDieApplicable( const DamageInfo *damageInfo ) const
	{
		return getDieModuleData()->m_dieMuxData.isDieApplicable(getObject(), damageInfo);
	}
public:

	DieModule( Thing *thing, const ModuleData *moduleData )
		: ObjectModule( thing, moduleData ),
		  m_deathType( 0 ),
		  m_isActive( false )
	{
	}

private:
	unsigned int m_deathType;
	bool m_isActive;
public:
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerCompletionDie.h
class SpecialPowerCompletionDie : public DieModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	SpecialPowerCompletionDie( Thing *, const ModuleData * );

	virtual ~SpecialPowerCompletionDie();	///< ILT 0x00017981

	virtual void onDie( const DamageInfo *damageInfo );
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00255E90Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00255F60@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@SpecialPowerCompletionDie@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, ObjectModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, ObjectModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, ObjectModule, "?Rva00113D10@@YGXHH@Z" )
};

SpecialPowerCompletionDie::SpecialPowerCompletionDie(
	Thing *thing, const ModuleData *moduleData )
	: DieModule( thing, moduleData )
{
}

// ?onDie@SpecialPowerCompletionDie@@UAEXPBVDamageInfo@@@Z
// Retail 0x00256070. `this` arrives as the DieModuleInterface subobject at
// object+0x10 -- the body opens `lea esi,[ecx-0x10]` -- and DieModule's
// isDieApplicable wrapper is inlined away into the one call it makes.
void SpecialPowerCompletionDie::onDie( const DamageInfo *damageInfo )
{
	if (!isDieApplicable(damageInfo))
		return;
	this->SpecialPowerCompletionDie::~SpecialPowerCompletionDie();
}
