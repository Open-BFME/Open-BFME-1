// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for CreateObjectDie.
// Vtable 0x00CB2B2C slots name this class (?getClassMemoryPool@CreateObjectDie@@CAPAVMemoryPool@@XZ); its slot zero routes
// through ILT 0x0000523B to this 30-byte wrapper, whose complete destructor
// route ILT 0x00025B1C reaches cleanup body 0x002545E0.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?j_00254600@@YAXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@CreateObjectDie@@MAEPBDXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002547A0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@CreateObjectDie@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113D10@@YGXHH@Z")() throw(...);

// Match retail 0x010B2B2C (10 slots).
class CreateObjectDie
{
protected:
	virtual ~CreateObjectDie();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( moduleSlot01, CreateObjectDie, "?j_00254600@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, CreateObjectDie, "?GetSnapshotName@CreateObjectDie@@MAEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, CreateObjectDie, "?invoke@Rva002547A0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, CreateObjectDie, "?getClassMemoryPool@CreateObjectDie@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, CreateObjectDie, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, CreateObjectDie, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, CreateObjectDie, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, CreateObjectDie, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, CreateObjectDie, "?Rva00113D10@@YGXHH@Z" )
private:
	friend void forceCreateObjectDieDeletingDestructor();
};

void forceCreateObjectDieDeletingDestructor()
{
	CreateObjectDie value;
}
