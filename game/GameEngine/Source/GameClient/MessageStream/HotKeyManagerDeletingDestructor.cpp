// cl: /DNDEBUG /MD /EHsc

// Open-BFME: HotKeyManager scalar-deleting destructor at retail RVA
// 0x005B3AA0 (30 bytes). The exact constructor at 0x005B39E0 installs the
// 0x0110DE08 vtable, whose slot-zero ILT 0x00046F1A routes here. The class
// header, existing HotKeyManager methods, and the complete destructor body at
// 0x005B37C0 corroborate the identity: it restores that vtable, destroys the
// two map members at +0x08 and +0x14, and then destroys SubsystemInterface.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva005B3840Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?clear@Rva005B3850Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@HotKeyManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class HotKeyManager
{
public:
	virtual ~HotKeyManager();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, HotKeyManager, "?clear@Rva005B3850Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, HotKeyManager, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, HotKeyManager, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, HotKeyManager, "?init@HotKeyManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, HotKeyManager, "?Rva005B3840Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot06, HotKeyManager, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, HotKeyManager, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, HotKeyManager, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceHotKeyManagerDeletingDestructor(const HotKeyManager &that)
{
	HotKeyManager value(that);
}
