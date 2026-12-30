// cl: /DNDEBUG /MD /EHsc
// readable body of ??0BaikonurLaunchPowerModuleData@@: game/GameEngine/Source/GameLogic/Object/SpecialPower/BaikonurLaunchPower.cpp

// BaikonurLaunchPowerModuleData's constructor, retail 0x00212C10.
//
// The base constructor is 0x002149D0, byte-identical to and folded with
// RespawnBodyModuleData's, so the address cannot name the class; it is pinned
// under a stand-in and runs to +0x64.
//
// Five fields, three zero and two true, and retail emits them grouped by value
// rather than by offset - the three zeroes off a cleared register, then the
// vftable pointer, then the two flags off a register holding 1. That is the
// scheduler, and declaring them in offset order reproduces it.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_00212c40@@UAEPAXI@Z" )() throw( ... );

// 0x002149D0 (via ILT 0x0003C556) is ??0RespawnBodyModuleData@@QAE@XZ
// (RespawnBodyModuleDataCtorThunk.cpp). RespawnBodyModuleData is only the
// ledger name of the shared (folded) constructor body and does not prove the
// original base class.
class RespawnBodyModuleData
{
public:
	RespawnBodyModuleData();

	virtual void moduleDataSlot00() = 0;

private:
	unsigned char m_unmodelled_04[ 0x64 - 4 ];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( RespawnBodyModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( RespawnBodyModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BaikonurLaunchPower.h
class BaikonurLaunchPowerModuleData : public RespawnBodyModuleData
{
public:
	BaikonurLaunchPowerModuleData();

private:
	int m_unmodelled_64;					// +0x64
	bool m_unmodelled_68;					// +0x68
	int m_unmodelled_6C;					// +0x6C
	bool m_unmodelled_70;					// +0x70
	int m_unmodelled_74;					// +0x74

public:
	BFME_TABLE_SLOT( moduleDataSlot00, RespawnBodyModuleData, "??_GGen_dtor_00212c40@@UAEPAXI@Z" )
};

BaikonurLaunchPowerModuleData::BaikonurLaunchPowerModuleData()
	: m_unmodelled_64( 0 ),
	  m_unmodelled_68( true ),
	  m_unmodelled_6C( 0 ),
	  m_unmodelled_70( true ),
	  m_unmodelled_74( 0 )
{
}
