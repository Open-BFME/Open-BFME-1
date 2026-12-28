// cl: /O2
// Open-BFME: ScienceStore scalar-deleting destructor wrapper, retail
// 0x00076E90 (30 bytes). ScienceStore vtable 0x01075F14 slot zero routes
// here through ILT 0x0002CDC2; the matched constructor at 0x00076E50
// installs that vtable and the wrapper calls destructor ILT 0x00004BEC.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@ScienceStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@ScienceStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@ScienceStore@@UAEXXZ")() throw(...);

class ScienceStore
{
public:
    __declspec(noinline) virtual ~ScienceStore();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ScienceStore, "?init@ScienceStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, ScienceStore, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, ScienceStore, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, ScienceStore, "?reset@ScienceStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, ScienceStore, "?update@ScienceStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, ScienceStore, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, ScienceStore, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, ScienceStore, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// ~ScienceStore is matched out of line (Science.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceScienceStoreDeletingDestructorCopy(const ScienceStore &that)
{
	ScienceStore value(that);
}
