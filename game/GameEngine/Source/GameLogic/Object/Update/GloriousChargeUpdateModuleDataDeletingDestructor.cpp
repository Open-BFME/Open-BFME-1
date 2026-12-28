// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: GloriousChargeUpdateModuleData scalar deleting destructor.
// The matched constructor at 0x0025E7C0 installs vtable 0x010B5428;
// slot zero reaches the wrapper at 0x0025E850 through ILT 0x00049FF8.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) SpecialAbilityUpdateModuleData
{
protected:
	// TU-local force constructor, see below
	explicit SpecialAbilityUpdateModuleData(int) {}

public:
	virtual ~SpecialAbilityUpdateModuleData();

private:
	unsigned char m_data[ 0x250 ];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialAbilityUpdateModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialAbilityUpdateModuleData )
};

class GloriousChargeUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	// TU-local force constructor: emits the vftable and ??_G here
	explicit GloriousChargeUpdateModuleData(int value)
		: SpecialAbilityUpdateModuleData(value) {}
	virtual ~GloriousChargeUpdateModuleData();

private:
	unsigned int m_field254;
	unsigned int m_field258;
	unsigned int m_field25c;
};

void Force_GloriousChargeUpdateModuleData_Deleting_Destructor()
{
	GloriousChargeUpdateModuleData value(0);
}
