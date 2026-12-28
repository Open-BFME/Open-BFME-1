// cl: /DNDEBUG /MD /EHsc
//
// WeaponStore's shipped declaration exposes its destructor publicly. The
// exact constructor at 0x001E5290 installs vtable 0x010A13C8; slot-zero ILT
// 0x000327DB reaches the retail scalar wrapper at 0x001E7F20, which calls
// complete-destructor ILT 0x0000D7AB.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001E52C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?notifyAll@Rva001E4350@@QAEXXZ")() throw(...);
extern "C" void __identifier("?reset@WeaponStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@WeaponStore@@UAEXXZ")() throw(...);

class WeaponStore
{
public:
	virtual ~WeaponStore();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, WeaponStore, "?Rva001E52C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, WeaponStore, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, WeaponStore, "?notifyAll@Rva001E4350@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, WeaponStore, "?reset@WeaponStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, WeaponStore, "?update@WeaponStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, WeaponStore, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, WeaponStore, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, WeaponStore, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceWeaponStoreDeletingDestructor(const WeaponStore &that)
{
	WeaponStore value(that);
}
