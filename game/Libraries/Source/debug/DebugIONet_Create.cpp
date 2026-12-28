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
extern "C" void __identifier( "?Read@DebugIONet@@UAEHPADH@Z" )() throw( ... );
extern "C" void __identifier( "?Write@DebugIONet@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )() throw( ... );
extern "C" void __identifier( "?EmergencyFlush@DebugIONet@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Execute@DebugIONet@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )() throw( ... );
extern "C" void __identifier( "?Delete@DebugIONet@@UAEXXZ" )() throw( ... );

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

class DebugIONet : public DebugIOInterface
{
public:
    DebugIONet(void) {}
    static DebugIOInterface *Create(void);

private:
    void *m_pipe;
public:
	BFME_TABLE_SLOT( debugIOInterfaceSlot01, DebugIOInterface, "?Read@DebugIONet@@UAEHPADH@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot03, DebugIOInterface, "?Write@DebugIONet@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot04, DebugIOInterface, "?EmergencyFlush@DebugIONet@@UAEXXZ" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot05, DebugIOInterface, "?Execute@DebugIONet@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot06, DebugIOInterface, "?Delete@DebugIONet@@UAEXXZ" )
};

// ?Create@DebugIONet@@SAPAVDebugIOInterface@@XZ
DebugIOInterface *DebugIONet::Create(void)
{
    return new (DebugAllocMemory(sizeof(DebugIONet))) DebugIONet();
}
