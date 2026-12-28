// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for ExperienceLevelCreateModuleData.
// Constructor 0x0024F7A0 installs dedicated vtable 0x00CB15F8; its slot
// zero routes through ILT 0x0003179B to this 30-byte wrapper, whose complete
// destructor route ILT 0x0003FFF8 reaches cleanup body 0x0024F800.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_0024f7c0@@QAE_NXZ" )() throw( ... );

class ExperienceLevelCreateModuleData
{
public:
	virtual ~ExperienceLevelCreateModuleData();
private:
	friend void forceExperienceLevelCreateModuleDataDeletingDestructor(const ExperienceLevelCreateModuleData &);

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ExperienceLevelCreateModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, ExperienceLevelCreateModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, ExperienceLevelCreateModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, ExperienceLevelCreateModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, ExperienceLevelCreateModuleData, "?m@Gen_0024f7c0@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, ExperienceLevelCreateModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, ExperienceLevelCreateModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, ExperienceLevelCreateModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, ExperienceLevelCreateModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, ExperienceLevelCreateModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, ExperienceLevelCreateModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, ExperienceLevelCreateModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, ExperienceLevelCreateModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, ExperienceLevelCreateModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceExperienceLevelCreateModuleDataDeletingDestructor(const ExperienceLevelCreateModuleData &that)
{
	ExperienceLevelCreateModuleData value(that);
}
