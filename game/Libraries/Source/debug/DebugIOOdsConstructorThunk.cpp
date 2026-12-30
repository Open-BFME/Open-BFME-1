// cl: /DNDEBUG /MD /EHa /Oy-
// Open-BFME: empty DebugIOOds ctor. Same two-vtable EH shape as DebugIONet.

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?value@Rva0088F920False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Read@DebugIOOds@@UAEHPADH@Z" )() throw( ... );
extern "C" void __identifier( "?Write@DebugIOOds@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )() throw( ... );
extern "C" void __identifier( "?EmergencyFlush@DebugIOOds@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Execute@DebugIOOds@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )() throw( ... );
extern "C" void __identifier( "?Delete@DebugIOOds@@UAEXXZ" )() throw( ... );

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
class DebugIOOds : public DebugIOInterface
{
public:
	explicit DebugIOOds(void);
public:
	BFME_TABLE_SLOT( debugIOInterfaceSlot01, DebugIOInterface, "?Read@DebugIOOds@@UAEHPADH@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot03, DebugIOInterface, "?Write@DebugIOOds@@UAEXW4StringType@DebugIOInterface@@PBD1@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot04, DebugIOInterface, "?EmergencyFlush@DebugIOOds@@UAEXXZ" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot05, DebugIOInterface, "?Execute@DebugIOOds@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot06, DebugIOInterface, "?Delete@DebugIOOds@@UAEXXZ" )
};

// ??0DebugIOOds@@QAE@XZ
DebugIOOds::DebugIOOds(void)
{
}
