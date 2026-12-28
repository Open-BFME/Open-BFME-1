// cl: /DNDEBUG /MD /EHa /Oy-
// readable body of ??0DebugIONet@@QAE@XZ: game/Libraries/Source/WWVegas/WWDebug/debug_io_net.cpp
// Open-BFME: empty DebugIONet ctor. Inlines the DebugIOInterface vtable
// store, then stores the derived vtable, with the EH state around the
// derived store because the base has a virtual destructor.

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?value@Rva0088F920False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Read@DebugIONet@@UAEHPADH@Z" )() throw( ... );
extern "C" void __identifier( "?Write@DebugIONet@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )() throw( ... );
extern "C" void __identifier( "?EmergencyFlush@DebugIONet@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Execute@DebugIONet@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )() throw( ... );
extern "C" void __identifier( "?Delete@DebugIONet@@UAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/debug_io.h
class DebugIOInterface
{
protected:
	virtual ~DebugIOInterface() {}

public:
	DebugIOInterface() {}
public:
	BFME_TABLE_BASE
	virtual void debugIOInterfaceSlot01() = 0;
	BFME_TABLE_SLOT( debugIOInterfaceSlot02, DebugIOInterface, "?value@Rva0088F920False@@QBE_NXZ" )
	virtual void debugIOInterfaceSlot03() = 0;
	virtual void debugIOInterfaceSlot04() = 0;
	virtual void debugIOInterfaceSlot05() = 0;
	virtual void debugIOInterfaceSlot06() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/internal_io.h
class DebugIONet : public DebugIOInterface
{
public:
	explicit DebugIONet(void);
public:
	BFME_TABLE_SLOT( debugIOInterfaceSlot01, DebugIOInterface, "?Read@DebugIONet@@UAEHPADH@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot03, DebugIOInterface, "?Write@DebugIONet@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot04, DebugIOInterface, "?EmergencyFlush@DebugIONet@@UAEXXZ" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot05, DebugIOInterface, "?Execute@DebugIONet@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot06, DebugIOInterface, "?Delete@DebugIONet@@UAEXXZ" )
};

// ??0DebugIONet@@QAE@XZ
DebugIONet::DebugIONet(void)
{
}
