// cl: /DNDEBUG /MD /EHsc
// Vtable 0x01075AD8 slot 0 reaches 0x0006B110; its call targets 0x0006B140.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@Rva0006B140TailDtor@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@Rva0006B140TailDtor@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva0006B140TailDtor@@UAEXXZ")() throw(...);

class Rva0006B140TailDtor
{
public:
	virtual ~Rva0006B140TailDtor();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva0006B140TailDtor, "?init@Rva0006B140TailDtor@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva0006B140TailDtor, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva0006B140TailDtor, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva0006B140TailDtor, "?reset@Rva0006B140TailDtor@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, Rva0006B140TailDtor, "?update@Rva0006B140TailDtor@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva0006B140TailDtor, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, Rva0006B140TailDtor, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva0006B140TailDtor, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

void Force_Rva0006B140TailDtor_Deleting_Destructor(Rva0006B140TailDtor *value)
{
	Rva0006B140TailDtor local;
	(void)value;
}
