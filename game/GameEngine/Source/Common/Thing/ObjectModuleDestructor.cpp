// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ObjectModule::~ObjectModule, retail 0x00113D40 (7 bytes), reached
// through ILT 0x00047C53. The scalar-deleting destructor at 0x00113F20, slot
// zero of the vtable the matched ObjectModule constructor installs, calls that
// ILT, and so do the destructors and constructor unwinds of the object modules
// built on this class. ilt_oracle.py places this exact protected spelling at
// the ILT. Every store but the last is dead, so only the innermost base's table
// (0x01073744) is written; its name is the one the address record holds.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113D10@@YGXHH@Z")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00113D50Caller@@QAEXPAVRva00113D50Target@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);

class BfmeSnapshotBase
{
public:
	~BfmeSnapshotBase() {}

protected:
	virtual void crc() = 0;
	virtual void xfer() = 0;
	virtual void loadPostProcess() = 0;
public:
	BFME_TABLE_BASE
	virtual void tableSlot03() = 0;
};

class Module : public BfmeSnapshotBase
{
protected:
	virtual ~Module() {}
};

class ObjectModule : public Module
{
protected:
	virtual ~ObjectModule();
public:
	BFME_TABLE_SLOT( tableSlot03, BfmeSnapshotBase, "?invoke@Rva00113D50Caller@@QAEXPAVRva00113D50Target@@@Z" )
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeSnapshotBase, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeSnapshotBase, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeSnapshotBase, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeSnapshotBase, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot09, BfmeSnapshotBase, "?Rva00113D10@@YGXHH@Z" )
};

// ??1ObjectModule@@MAE@XZ
ObjectModule::~ObjectModule()
{
}
