// cl: /DNDEBUG /MD /EHa /Oy-
// Open-BFME: empty DebugCmdInterfaceDebug ctor. Same two-vtable EH shape
// as DebugIOOds / DebugIONet: inlines the DebugCmdInterface vtable store,
// then stores the derived vtable, with the EH state around the derived
// store because the base has a virtual destructor.

// y: DebugCmdInterface's scalar deleting destructor (0x00889250) has no frame.
#pragma optimize("y", on)
#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Execute@DebugCmdInterfaceDebug@@UAE_NAAVDebug@@PBDW4CommandMode@DebugCmdInterface@@IPBQBD@Z" )() throw( ... );
extern "C" void __identifier( "?Delete@DebugCmdInterfaceDebug@@UAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/debug_cmd.h
class DebugCmdInterface
{
protected:
	virtual ~DebugCmdInterface() {}

public:
	DebugCmdInterface() {}
public:
	BFME_TABLE_BASE
	virtual void debugCmdInterfaceSlot01() = 0;
	virtual void debugCmdInterfaceSlot02() = 0;
};
#pragma optimize("", on)

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/internal.h
class DebugCmdInterfaceDebug : public DebugCmdInterface
{
public:
	explicit DebugCmdInterfaceDebug(void);
public:
	BFME_TABLE_SLOT( debugCmdInterfaceSlot01, DebugCmdInterface, "?Execute@DebugCmdInterfaceDebug@@UAE_NAAVDebug@@PBDW4CommandMode@DebugCmdInterface@@IPBQBD@Z" )
	BFME_TABLE_SLOT( debugCmdInterfaceSlot02, DebugCmdInterface, "?Delete@DebugCmdInterfaceDebug@@UAEXXZ" )
};

// ??0DebugCmdInterfaceDebug@@QAE@XZ
DebugCmdInterfaceDebug::DebugCmdInterfaceDebug(void)
{
}
