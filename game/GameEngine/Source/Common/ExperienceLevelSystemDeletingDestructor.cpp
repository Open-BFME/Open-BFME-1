// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ExperienceLevelSystem scalar-deleting destructor at retail RVA
// 0x00381610 (30 bytes).  The exact constructor at 0x00381480 installs the
// ExperienceLevelSystem vtable 0x010EA948, whose complete virtual destructor
// is the matched 340-byte body at 0x00380D30.  The existing destructor owns
// the default level, scalar-table vector, pending list, level map, and base.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?cleanup@ExperienceLevelSystem@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@ExperienceLevelSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@ExperienceLevelSystem@@UAEXXZ")() throw(...);

class ExperienceLevelSystem
{
public:
	virtual ~ExperienceLevelSystem();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ExperienceLevelSystem, "?init@ExperienceLevelSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ExperienceLevelSystem, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, ExperienceLevelSystem, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, ExperienceLevelSystem, "?cleanup@ExperienceLevelSystem@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, ExperienceLevelSystem, "?update@ExperienceLevelSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, ExperienceLevelSystem, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, ExperienceLevelSystem, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, ExperienceLevelSystem, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceExperienceLevelSystemDeletingDestructor(const ExperienceLevelSystem &that)
{
	ExperienceLevelSystem value(that);
}
