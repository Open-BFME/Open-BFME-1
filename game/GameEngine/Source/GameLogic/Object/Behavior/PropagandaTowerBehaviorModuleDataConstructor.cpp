// cl: /DNDEBUG /MD /EHsc
// readable body of ??0PropagandaTowerBehaviorModuleData@@: game/GameEngine/Source/GameLogic/Object/Behavior/PropagandaTowerBehavior.cpp
// Field names come from retail's own INI field table joined to upstream's
// parse table on the key: retail supplies every offset, upstream only the
// word. The offsets were derived from this class's declaration sequence and
// type sizes, never read out of the old placeholder names.

// PropagandaTowerBehaviorModuleData's constructor, retail 0x0028DC60. The name
// used to sit on its five-byte incremental-link thunk, lifted naked; a thunk is
// not the constructor.
//
// There is no call to a base constructor at all - the derived class writes the
// vftable pointer at +0x00 itself and the base's one word at +0x04 is left
// alone, which is what an implicit base constructor looks like. Everything from
// +0x08 is zeroed, seven dwords and two flags, in one run off a zeroed register.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GPropagandaTowerBehaviorModuleData@@UAEPAXI@Z" )() throw( ... );

class PropagandaTowerBehaviorModuleDataBase
{
public:
	virtual void moduleDataSlot00() = 0;

private:
	unsigned char m_unmodelled_04[4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( PropagandaTowerBehaviorModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( PropagandaTowerBehaviorModuleDataBase )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/PropagandaTowerBehavior.h
class PropagandaTowerBehaviorModuleData : public PropagandaTowerBehaviorModuleDataBase
{
public:
	PropagandaTowerBehaviorModuleData();

private:
	int m_scanRadius;
	int m_scanDelayInFrames;
	int m_autoHealPercentPerSecond;
	int m_pulseFX;
	int m_upgradeRequired;
	int m_upgradedAutoHealPercentPerSecond;
	int m_upgradedPulseFX;
	bool m_unmodelled_24;
	bool m_unmodelled_25;

public:
	BFME_TABLE_SLOT( moduleDataSlot00, PropagandaTowerBehaviorModuleDataBase, "??_GPropagandaTowerBehaviorModuleData@@UAEPAXI@Z" )
};

PropagandaTowerBehaviorModuleData::PropagandaTowerBehaviorModuleData()
	: m_scanRadius( 0 ),
	  m_scanDelayInFrames( 0 ),
	  m_autoHealPercentPerSecond( 0 ),
	  m_pulseFX( 0 ),
	  m_upgradeRequired( 0 ),
	  m_upgradedAutoHealPercentPerSecond( 0 ),
	  m_upgradedPulseFX( 0 ),
	  m_unmodelled_24( false ),
	  m_unmodelled_25( false )
{
}
