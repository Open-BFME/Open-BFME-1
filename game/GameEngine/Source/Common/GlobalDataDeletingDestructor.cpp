// cl: /O2
//
// GlobalData scalar-deleting destructor, retail 0x000844E0 (30 bytes).
// The GlobalData constructor at 0x00084510 installs vtable 0x0107C68C;
// slot zero routes here through ILT 0x00028853. This wrapper calls the
// 939-byte GlobalData destructor at 0x00084030 through ILT 0x0000564B.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?d_000844d0@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@GlobalData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva00083100@@YAXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class GlobalData
{
public:
	virtual ~GlobalData();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GlobalData, "?rva00083100@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, GlobalData, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, GlobalData, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, GlobalData, "?reset@GlobalData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, GlobalData, "?d_000844d0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot06, GlobalData, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, GlobalData, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, GlobalData, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceGlobalDataDeletingDestructor(const GlobalData &that)
{
	GlobalData value(that);
}
