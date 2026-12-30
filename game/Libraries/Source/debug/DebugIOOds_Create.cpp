// cl: /DNDEBUG /MD /EHa /Oy-

// The inline placement operator new/delete in <new> are emitted as COMDATs; they
// must be frameless like every other TU's copy (retail has no address for them),
// so /Oy- is lifted only while the header is compiled.
#pragma optimize("y", on)
#include <new>
#pragma optimize("y", off)

extern void *DebugAllocMemory(unsigned size);

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?value@Rva0088F920False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Read@DebugIOOds@@UAEHPADH@Z" )() throw( ... );
extern "C" void __identifier( "?Write@DebugIOOds@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )() throw( ... );
extern "C" void __identifier( "?EmergencyFlush@DebugIOOds@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Execute@DebugIOOds@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )() throw( ... );
extern "C" void __identifier( "?Delete@DebugIOOds@@UAEXXZ" )() throw( ... );

class DebugIOInterface
{
protected:
    virtual ~DebugIOInterface(void) {}

public:
    DebugIOInterface(void) {}
public:
	BFME_TABLE_BASE
	virtual void debugIOInterfaceSlot01() = 0;
	BFME_TABLE_SLOT( debugIOInterfaceSlot02, DebugIOInterface, "?value@Rva0088F920False@@QBE_NXZ" )
	virtual void debugIOInterfaceSlot03() = 0;
	virtual void debugIOInterfaceSlot04() = 0;
	virtual void debugIOInterfaceSlot05() = 0;
	virtual void debugIOInterfaceSlot06() = 0;
};

class DebugIOOds : public DebugIOInterface
{
public:
    DebugIOOds(void) {}
    static DebugIOInterface *Create(void);
public:
	BFME_TABLE_SLOT( debugIOInterfaceSlot01, DebugIOInterface, "?Read@DebugIOOds@@UAEHPADH@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot03, DebugIOInterface, "?Write@DebugIOOds@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot04, DebugIOInterface, "?EmergencyFlush@DebugIOOds@@UAEXXZ" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot05, DebugIOInterface, "?Execute@DebugIOOds@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot06, DebugIOInterface, "?Delete@DebugIOOds@@UAEXXZ" )
};

// ?Create@DebugIOOds@@SAPAVDebugIOInterface@@XZ
DebugIOInterface *DebugIOOds::Create(void)
{
    return new (DebugAllocMemory(sizeof(DebugIOOds))) DebugIOOds();
}
