// cl: /DNDEBUG /MD /EHa /Oy-
// Open-BFME5: DebugIOCon's destructor and DebugCmdInterfaceDebug::Delete. /EHa /Oy-
// give ~DebugIOCon retail's EBP frame and EH state around FreeConsole(); retail
// 0x00890F10 stores DebugIOCon's table 0x01135C9C, then DebugIOInterface's.

extern "C" __declspec(dllimport) void __stdcall FreeConsole(void);
void DebugFreeMemory(void *ptr);

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?value@Rva0088F920False@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Read@DebugIOCon@@UAEHPADH@Z" )() throw( ... );
extern "C" void __identifier( "?has@Rva00890F70@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeWriteQN@@YGXHPAXPAD@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00891310Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Execute@DebugIOCon@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )() throw( ... );
extern "C" void __identifier( "?Delete@DebugIOCon@@UAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/debug_io.h
class DebugIOInterface
{
public:
    virtual ~DebugIOInterface() {}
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
class DebugIOCon : public DebugIOInterface
{
public:
    virtual ~DebugIOCon();

private:
    bool m_allocatedConsole;
public:
	BFME_TABLE_SLOT( debugIOInterfaceSlot01, DebugIOInterface, "?Read@DebugIOCon@@UAEHPADH@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot02, DebugIOInterface, "?has@Rva00890F70@@QBE_NXZ" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot03, DebugIOInterface, "?bfmeWriteQN@@YGXHPAXPAD@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot04, DebugIOInterface, "?Rva00891310Noop@@YAXXZ" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot05, DebugIOInterface, "?Execute@DebugIOCon@@UAEXAAVDebug@@PBD_NIPBQBD@Z" )
	BFME_TABLE_SLOT( debugIOInterfaceSlot06, DebugIOInterface, "?Delete@DebugIOCon@@UAEXXZ" )
};

// ??1DebugIOCon@@UAE@XZ
DebugIOCon::~DebugIOCon()
{
    if (m_allocatedConsole) {
        FreeConsole();
    }
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/debug_cmd.h
class DebugCmdInterface
{
protected:
    virtual ~DebugCmdInterface() {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug/internal.h
class DebugCmdInterfaceDebug : public DebugCmdInterface
{
public:
    virtual void Delete();
};

// ?Delete@DebugCmdInterfaceDebug@@UAEXXZ
// Destroys through vtable slot 0 with the "do not free" flag, then frees
// separately -- the shape retail uses for this Delete idiom.
void DebugCmdInterfaceDebug::Delete()
{
	this->~DebugCmdInterfaceDebug();
	DebugFreeMemory(this);
}
