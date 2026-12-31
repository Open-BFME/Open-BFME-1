// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: Keyboard scalar-deleting destructor at retail RVA 0x005A3D80
// (30 bytes). The matched constructor at 0x005A3AC0 and complete destructor
// at 0x005A3B20 both install vtable 0x0110CD60. The matched DirectInputKeyboard
// destructor also calls this base destructor through ILT 0x0002208E, which is
// the same callee used by this wrapper before scalar operator delete.

// The complete destructor 0x005A3B20 is matched as ??1Rva005A3B20 (reached
// through ILT 0x0002208E, where ??1Keyboard is pinned).
#pragma comment(linker, "/alternatename:??1Keyboard@@UAE@XZ=??1Rva005A3B20@@UAE@XZ")

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva005A3180Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?advance@Rva005A41F0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?createStreamMessages@Keyboard@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@Rva005A3160@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// novtable: do not emit a rival ??_7SubsystemInterface@@6B@.
class __declspec(novtable) SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// Match KeyboardCtor.cpp and retail 0x0110CD60 (12 slots).
struct KeyboardViewTag {};

class Keyboard : public SubsystemInterface
{
public:
	__forceinline Keyboard(KeyboardViewTag) : SubsystemInterface() {}
	virtual ~Keyboard();
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?reset@Rva005A3160@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?Rva005A3180Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?advance@Rva005A41F0@@QAEXXZ" )
	virtual void tableSlot09() = 0;
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?createStreamMessages@Keyboard@@UAEXXZ" )
	virtual void tableSlot11() = 0;
};

struct KeyboardForcer : public Keyboard
{
	__forceinline KeyboardForcer(KeyboardViewTag tag) : Keyboard(tag) {}
	virtual void tableSlot09() {}
	virtual void tableSlot11() {}
};

// The forcer emits Keyboard's vftable and with it ??_G without a second,
// non-retail copy of Keyboard's constructor.
void forceKeyboardDeletingDestructor(KeyboardViewTag tag)
{
	KeyboardForcer value(tag);
}
