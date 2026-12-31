// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: DockUpdate scalar-deleting destructor at retail RVA 0x002CD180
// (30 bytes).  Its exact complete destructor is ??1DockUpdate@@MAE@XZ at
// 0x002CCD10, reached through ILT 0x0004418E.  The matched base constructor at
// 0x002CD4B0 installs vtable 0x010CA934, whose slot zero reaches this wrapper
// through ILT 0x00046EDE; the recovered DockUpdate interface methods corroborate
// the class identity.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?loadPostProcess@DockUpdate@@MAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DockUpdate@@MAEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@DockUpdate@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113D10@@YGXHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0011a120@@QAEIXZ")() throw(...);

// Match retail 0x010CA934 (11 slots).
struct DockUpdateViewTag {};

class DockUpdate
{
protected:
	__forceinline DockUpdate(DockUpdateViewTag) {}
	virtual ~DockUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( moduleSlot01, DockUpdate, "?loadPostProcess@DockUpdate@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, DockUpdate, "?GetSnapshotName@DockUpdate@@MAEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DockUpdate, "?xfer@DockUpdate@@MAEXPAVXfer@@@Z" )
	virtual void moduleSlot04() = 0;
	BFME_TABLE_SLOT( moduleSlot05, DockUpdate, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, DockUpdate, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, DockUpdate, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, DockUpdate, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, DockUpdate, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( moduleSlot10, DockUpdate, "?m@Gen_0011a120@@QAEIXZ" )

private:
	friend void forceDockUpdateDeletingDestructor(DockUpdateViewTag);
};

struct DockUpdateForcer : public DockUpdate
{
	__forceinline DockUpdateForcer(DockUpdateViewTag tag) : DockUpdate(tag) {}
	virtual void moduleSlot04() {}
};

void forceDockUpdateDeletingDestructor(DockUpdateViewTag tag)
{
	DockUpdateForcer value(tag);
}
