// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHa /Oy- /Iinputs/reference/shims/debugvtable /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main

// The inline placement operator new/delete in <new> are emitted as COMDATs; they
// must be frameless like every other TU's copy (retail has no address for them),
// so /Oy- is lifted only while the header is compiled.
#pragma optimize("y", on)
#include <new>
#pragma optimize("y", off)

#include "_pch.h"

// Keep the registered callback's DIR32 signature while constructing the
// 0x110-byte DebugIOCon owned by DebugIOConConstructor.cpp.
class Rva00891540DebugIOCon;

class Rva00891540DebugIOConFactory
{
public:
    static Rva00891540DebugIOCon *Create(void);
};

// ?Create@Rva00891540DebugIOConFactory@@SAPAVRva00891540DebugIOCon@@XZ
Rva00891540DebugIOCon *Rva00891540DebugIOConFactory::Create(void)
{
    DebugIOCon *console = new (DebugAllocMemory(sizeof(DebugIOCon))) DebugIOCon();
    return reinterpret_cast<Rva00891540DebugIOCon *>(console);
}
