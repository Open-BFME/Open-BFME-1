// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )() throw( ... );

// Retail @0x00123140: AnimalAIUpdateModuleData scalar-deleting destructor.
// The named complete destructor is recovered at 0x0027E4E0; declaring the
// authentic class here and forcing a local instance lets MSVC emit the small
// wrapper while the existing TU owns the complete body.
//
// The factory at 0x00116A10 returns this exact module-data type and its
// companion TU installs the pinned AnimalAIUpdateModuleData vtable at
// 0x010899F0.  This is the class evidence for the wrapper; the shared module
// constructor body is ICF-folded with neighboring ModuleData constructors.
class AnimalAIUpdateModuleData
{
public:
	virtual ~AnimalAIUpdateModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( AnimalAIUpdateModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, AnimalAIUpdateModuleData, "?Rva00116950Slot4@AnimalAIUpdateModuleData@@UAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, AnimalAIUpdateModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, AnimalAIUpdateModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, AnimalAIUpdateModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, AnimalAIUpdateModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, AnimalAIUpdateModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, AnimalAIUpdateModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, AnimalAIUpdateModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, AnimalAIUpdateModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, AnimalAIUpdateModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, AnimalAIUpdateModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, AnimalAIUpdateModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, AnimalAIUpdateModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceAnimalAIUpdateModuleDataDeletingDestructor(const AnimalAIUpdateModuleData &that)
{
	AnimalAIUpdateModuleData value(that);
}
