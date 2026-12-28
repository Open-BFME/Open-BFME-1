// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")

// The base is retail's SpecialPowerModuleData. Its constructor is called through
// ILT 0x00015C44 (body 0x00268120), and the unwind funclet of this constructor
// (0x00C10180) jumps through ILT 0x0001D7B4 to the matched destructor 0x00258730.
// ElvenWoodSpecialPowerModuleDataBase is the stand-in for that class whose
// constructor and destructor are both pinned at those thunks. The real name waits
// on 0x00268120, which is still rowed as RiderChangeContainModuleData's constructor.
#pragma comment(linker, "/alternatename:??0ElvenWoodSpecialPowerModuleDataBase@@QAE@XZ=?j_00015c44@@YAXXZ")
#pragma comment(linker, "/alternatename:??1ElvenWoodSpecialPowerModuleDataBase@@UAE@XZ=??1SpecialPowerModuleData@@UAE@XZ")

class BFMERetailAsciiString
{
public:
	void clear(void)
	{
		releaseBuffer();
	}

private:
	void releaseBuffer(void);

protected:
	char *m_data;
};

// Holds the inline constructor and destructor, so this unit emits no second
// ??1BFMERetailAsciiString@@QAE@XZ beside the one that owns the name (same
// device as WeaponChangeSpecialPowerModuleModuleDataDestructorThunk.cpp).
class WeaponChangeModifierName : public BFMERetailAsciiString
{
public:
	WeaponChangeModifierName() { m_data = 0; }
	~WeaponChangeModifierName() { clear(); }
};

class ZeroWord
{
public:
	ZeroWord()
	{
		m_value = 0;
	}

	void clear(void)
	{
		m_value = 0;
	}

private:
	volatile unsigned int m_value;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ElvenWoodSpecialPowerModuleDataBase
{
public:
	ElvenWoodSpecialPowerModuleDataBase();
	virtual ~ElvenWoodSpecialPowerModuleDataBase();

private:
	unsigned char m_pad[0x20c];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ElvenWoodSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ElvenWoodSpecialPowerModuleDataBase )
};

class WeaponChangeSpecialPowerModuleModuleData
	: public ElvenWoodSpecialPowerModuleDataBase
{
public:
	WeaponChangeSpecialPowerModuleModuleData();
	// Declared so this unit does not emit an implicit inline copy beside the
	// matched body (0x0026CF10, WeaponChangeSpecialPowerModuleModuleDataDestructorThunk.cpp).
	virtual ~WeaponChangeSpecialPowerModuleModuleData();

private:
	ZeroWord m_flagsUsedForToggle;
	unsigned int m_toggleOnSleepFrames;
	unsigned int m_toggleOffSleepFrames;
	WeaponChangeModifierName m_toggleOnAttributeModifier;
	WeaponChangeModifierName m_toggleOffAttributeModifier;
};

// ??0WeaponChangeSpecialPowerModuleModuleData@@QAE@XZ
WeaponChangeSpecialPowerModuleModuleData::WeaponChangeSpecialPowerModuleModuleData()
	: ElvenWoodSpecialPowerModuleDataBase(), m_flagsUsedForToggle(), m_toggleOnSleepFrames(0), m_toggleOffSleepFrames(0)
{
	m_flagsUsedForToggle.clear();
	m_toggleOnAttributeModifier.clear();
	m_toggleOffAttributeModifier.clear();
}
