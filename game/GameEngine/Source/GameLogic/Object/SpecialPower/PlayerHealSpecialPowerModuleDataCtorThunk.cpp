// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: PlayerHealSpecialPower module-data constructor.
//
// The named friend_newModuleData factory at retail 0x00121480 allocates 0x238
// bytes and calls this constructor.  The shared SpecialPower module-data base
// occupies the first 0x210 bytes.  Retail then initializes the scalar healing
// parameters and the six-word object filter at +0x218.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GGen_dtor_00263c60@@UAEPAXI@Z" )() throw( ... );

// 0x00268120 (via ILT 0x00015C44) is ??0RiderChangeContainModuleData@@QAE@XZ
// (RiderChangeContainModuleData_ctor_Thunk.cpp). RiderChangeContainModuleData
// is only the ledger name of the shared (folded) constructor body and does not
// prove the original base class.
class RiderChangeContainModuleData
{
public:
	RiderChangeContainModuleData();
	virtual void moduleDataSlot00() = 0;

private:
	unsigned char m_unmodelled_04[ 0x210 - 4 ];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( RiderChangeContainModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( RiderChangeContainModuleData )
};

struct PlayerHealObjectFilter
{
	unsigned int m_words[ 6 ];

	PlayerHealObjectFilter()
	{
		for ( int i = 0; i != 6; ++i )
			m_words[ i ] = 0;
	}

	void clear()
	{
		for ( int i = 0; i != 6; ++i )
			m_words[ i ] = 0;
	}
};

class PlayerHealSpecialPowerModuleData : public RiderChangeContainModuleData
{
public:
	PlayerHealSpecialPowerModuleData();

private:
	unsigned int m_healAmount;       // +0x210
	float m_healRadius;               // +0x214
	PlayerHealObjectFilter m_filter;  // +0x218
	unsigned int m_affectsAllies;     // +0x230
	unsigned int m_affectsSelf;       // +0x234

public:
	BFME_TABLE_SLOT( moduleDataSlot00, RiderChangeContainModuleData, "??_GGen_dtor_00263c60@@UAEPAXI@Z" )
};

// ??0PlayerHealSpecialPowerModuleData@@QAE@XZ
PlayerHealSpecialPowerModuleData::PlayerHealSpecialPowerModuleData()
{
	m_healAmount = 0;
	m_healRadius = 100.0f;
	m_filter.clear();
	m_affectsAllies = 0;
	m_affectsSelf = 0;
}
