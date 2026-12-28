// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#include "dx8wrapper.h"
#include "ww3d.h"

// 58 six-byte functions with one shape:
//
//     mov eax,[<address>] / ret
//
// WHAT THE BYTES SHOW.  A dword is read from a FIXED address -- not from `this`
// and not from any argument -- and returned.  `this` is never touched and
// nothing is popped, so the body says nothing about an enclosing class and is
// spelled as a free function; the `A1` short encoding only exists for eax, so
// the load is a whole dword and the result is the return value.
//
// Every address lands in .data, so each one names a mutable global.  57
// distinct globals are read by the 58 bodies (two bodies read the same one).
// Known identities retain their owning names; other cells use their addresses.
// The address slot itself is filled by the patcher from the target binary and
// the build checks that every reference to a given symbol resolves to one
// address, so a global shared by two bodies is checked to be one global.
//
// Most globals and functions retain address-derived names; AptGetSwfVersion
// is pinned in symbols.csv. The global at 0x012F4C64
// is the slot LookAtTranslator's constructor publishes itself into
// (game/GameEngine/Source/GameClient/MessageStream/LookAtTranslator_ctor.cpp), and
// that ctor is matched at retail, so the global is `TheLookAtTranslator` and is
// spelled as the reference header GameClient/LookAtXlat.h spells it.  Only the
// forward declaration is repeated here: this TU has no include path, and the
// pointed-to class is never dereferenced, so no layout is needed or claimed.

class LookAtTranslator;
extern LookAtTranslator *TheLookAtTranslator;

// Rva001A1A30::s_value owns the next auto-assigned waypoint id at
// 0x012ACC30 and is defined in WaypointConstructor.cpp.
class Rva001A1A30
{
public:
	static int s_value;
};

class Rva006E1BD0
{
public:
	static int s_value;
};
extern int g_Va012C8394;
extern "C" int __identifier("?CurRenderDevice@DX8Wrapper@@1HA");
#define g_Va012D6DB0 __identifier("?CurRenderDevice@DX8Wrapper@@1HA")
extern "C" int __identifier("?ResolutionWidth@DX8Wrapper@@1HA");
#define g_Va012D6DB4 __identifier("?ResolutionWidth@DX8Wrapper@@1HA")
extern "C" int __identifier("?ResolutionHeight@DX8Wrapper@@1HA");
#define g_Va012D6DB8 __identifier("?ResolutionHeight@DX8Wrapper@@1HA")
extern int g_Va012D7198;
int g_Va012ED614 = 0;
class Waypoint;
extern Waypoint *g_waypointListHead;
class DisconnectMenu;
extern DisconnectMenu *TheDisconnectMenu;
class BfmeAptScreenMapTransfer;
extern BfmeAptScreenMapTransfer *g_rva012F496CBfmeAptScreenMapTransfer;
class Rva005127A0InGameChat;
extern Rva005127A0InGameChat *g_Rva005127A0InGameChat;
class BfmeAptScreenLanLobby;
extern BfmeAptScreenLanLobby *g_rva012F4998LanLobby;
extern int g_Va012F49B0;
class BfmeAptScreenMainMenu;
extern BfmeAptScreenMainMenu *g_rva012F49B4MainMenu;
extern void *g_rva012F49D0;
class SkirmishScreenState;
extern SkirmishScreenState *TheSkirmishScreenState;
// Retail 0x012F49E4: use the existing data owner; retain the local pointee view.
extern void *g_obj12F49E4;
class BfmeAptScreenOnlineCustomMatch;
extern BfmeAptScreenOnlineCustomMatch *TheBfmeOnlineCustomMatch;
extern "C" int __identifier("?TheBfmeOnlineLogin@@3PAVBfmeAptScreenOnlineLogin@@A");
#define g_Va012F4AAC __identifier("?TheBfmeOnlineLogin@@3PAVBfmeAptScreenOnlineLogin@@A")
class BfmeAptScreenOnlineQuickMatch;
extern BfmeAptScreenOnlineQuickMatch *g_s4Guard0055BC20;
class BfmeAptScreenOnlineShell;
extern BfmeAptScreenOnlineShell *g_obj12F4ACC;
class BfmeAptScreenOptions;
extern BfmeAptScreenOptions *g_obj12F4AD4;
class BfmeAptScreenQuitMenu;
extern BfmeAptScreenQuitMenu *g_obj12F4B40;
class BfmeAptScreenSaveLoad;
extern BfmeAptScreenSaveLoad *TheAptSaveLoad;
class BfmeAptScreenSkirmish;
extern BfmeAptScreenSkirmish *Rva012F4B54Skirmish;
class BfmeAptScreenSpellStore;
extern BfmeAptScreenSpellStore *g_purchaseScienceWindow;

class W3DShaderManager
{
public:
	enum ShaderTypes { ST_INVALID = 0 };
protected:
	static ShaderTypes m_currentShader;
	friend int Rva007C5560Get(void);
};
extern int g_Va012F9D08;
extern int g_Va01304B5C;
extern int TheW3DHordeModelDrawCount;
// Retail's hubsingle.cpp assertion names this cell; createServiceHubImpl.cpp
// owns its definition. Only the static pointer declaration is needed here.
class ServiceHubImpl
{
public:
	static ServiceHubImpl *gInstance;
};
// Retail 0x0130A5A0: use the existing data owner; retain the local pointee view.
extern struct Rva007EB810Diag *g_Va0130A5A0;
extern "C" int g_bfmeHeadEQB;
#define g_Va0130B198 g_bfmeHeadEQB
extern int g_Va01336E80;
class Rva00892360
{
public:
	static int s_value;
};
int g_Va0133F460 = 0;					// retail 0x0133F460
int g_Va013400CC = 0;					// retail 0x013400CC
int g_Va013400F8 = 0;					// retail 0x013400F8
extern "C" unsigned long __identifier("?FogColor@DX8Wrapper@@1KA");
#define g_Va0134052C __identifier("?FogColor@DX8Wrapper@@1KA")					// retail 0x0134052C
extern "C" class DX8Caps *__identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A");
#define g_Va01340578 (*(int *)&__identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A"))
int g_Va01341140 = 0;					// retail 0x01341140
namespace Debug_Statistics { extern int last_frame_sorting_polygons; }
namespace Debug_Statistics { extern int last_frame_dx8_skin_vertices; }
namespace Debug_Statistics { extern int last_frame_dx8_polygons; }
int g_Va01346E08 = 0;					// retail 0x01346E08
namespace Debug_Statistics { extern int last_frame_dx8_vertices; }
namespace Debug_Statistics { extern int last_frame_dx8_renders; }
extern int g_Va01346E48;
namespace Debug_Statistics { extern int last_frame_sorting_vertices; }
namespace Debug_Statistics { extern int last_frame_dx8_skin_renders; }
extern "C" int __identifier("?DisplayMask@BoxRenderObjClass@@1HA");
#define g_Va0134B20C __identifier("?DisplayMask@BoxRenderObjClass@@1HA")					// retail 0x0134B20C
int g_Va0134FBB0 = 0;					// retail 0x0134FBB0
extern unsigned int FreeCount;
extern unsigned int AllocateCount;

int Rva00096A50Get( void )
{
	return g_Va012ED614;
}

int Rva001A19D0Get( void )
{
	return reinterpret_cast<int>(g_waypointListHead);
}

int Rva001A1A20Get( void )
{
	return Rva001A1A30::s_value;
}

int Rva001ADD20Get( void )
{
	return reinterpret_cast<int>(g_waypointListHead);
}

int Rva003828F0Get( void )
{
	return reinterpret_cast<int &>(g_rva012F4998LanLobby);
}

int Rva00382910Get( void )
{
	return reinterpret_cast<int &>(g_obj12F4ACC);
}

int Rva003968E0Get( void )
{
	return reinterpret_cast<int &>(g_obj12F4B40);
}

int Rva003968F0Get( void )
{
	return reinterpret_cast<int &>(g_obj12F4AD4);
}

int Rva00396900Get( void )
{
	return reinterpret_cast<int &>(Rva012F4B54Skirmish);
}

int Rva0043A5F0Get( void )
{
	return reinterpret_cast<int &>(g_purchaseScienceWindow);
}

int Rva0046ECB0Get( void )
{
	return reinterpret_cast<int>(TheLookAtTranslator);
}

int Rva0049CA60Get( void )
{
	return reinterpret_cast<int &>(g_Rva005127A0InGameChat);
}

int Rva004C1090Get( void )
{
	return (int)TheDisconnectMenu;
}

int Rva004E9B20Get( void )
{
	return g_Va012F4AAC;
}

int Rva004F0750Get( void )
{
	return reinterpret_cast<int &>(TheBfmeOnlineCustomMatch);
}

int Rva00510B40Get( void )
{
	return reinterpret_cast<int>(g_rva012F49D0);
}

int Rva00558420Get( void )
{
	return reinterpret_cast<int &>(g_s4Guard0055BC20);
}

int Rva00569130Get( void )
{
	return reinterpret_cast<int &>(TheAptSaveLoad);
}

int Rva00569140Get( void )
{
	return g_Va012F49B0;
}

int Rva00570170Get( void )
{
	return reinterpret_cast<int &>(g_rva012F49B4MainMenu);
}

int Rva00588800Get( void )
{
	return reinterpret_cast<int>(g_obj12F49E4);
}

int Rva005F08E0Get( void )
{
	return reinterpret_cast<int>(DX8Wrapper::_Get_D3D_Device8());
}

int Rva00623790Get( void )
{
	return reinterpret_cast<int>(TheSkirmishScreenState);
}

int Rva0066CE50Get( void )
{
	return reinterpret_cast<int>( g_rva012F496CBfmeAptScreenMapTransfer );
}

int Rva006C07C0Get( void )
{
	return g_Va01340578;
}

int Rva006E1920Get( void )
{
	return Rva006E1BD0::s_value;
}

int Rva006E1A20Get( void )
{
	return WW3D::Get_Sync_Time();
}

int Rva007175A0Get( void )
{
	return g_Va012F9D08;
}

int Rva00751F30Get( void )
{
	return TheW3DHordeModelDrawCount;
}

int Rva00751F40Get( void )
{
	return g_Va01304B5C;
}

int Rva00782E20Get( void )
{
	return g_Va012D7198;
}

int Rva0078AE20Get( void )
{
	return g_Va012D6DB4;
}

int Rva0078AE30Get( void )
{
	return g_Va012D6DB8;
}

int Rva007C5560Get( void )
{
	return W3DShaderManager::m_currentShader;
}

int Rva007EB260Get( void )
{
	return reinterpret_cast<int>(ServiceHubImpl::gInstance);
}

struct Rva007EB810Diag;
Rva007EB810Diag *Rva007EB810Get( void )
{
	return reinterpret_cast<Rva007EB810Diag *>( g_Va0130A5A0 );
}

int Rva0081C390Get( void )
{
	return g_Va0130B198;
}

int Rva0088CDE0Get( void )
{
	return g_Va01336E80;
}

unsigned int AptGetSwfVersion( void )
{
	return Rva00892360::s_value;
}

int Rva008FD440Get( void )
{
	return g_Va0133F460;
}

int Rva00902130Get( void )
{
	return g_Va013400F8;
}

int Rva00902160Get( void )
{
	return g_Va012D6DB0;
}

int Rva00903060Get( void )
{
	return g_Va013400CC;
}

int Rva00903E70Get( void )
{
	return g_Va01341140;
}

int Rva00910F00Get( void )
{
	return g_Va0134052C;
}

int Rva00937160Get( void )
{
	return g_Va01346E08;
}

int Rva00937220Get( void )
{
	return g_Va01346E48;
}

int Rva00937230Get( void )
{
	return Debug_Statistics::last_frame_dx8_skin_renders;
}

int Rva00937250Get( void )
{
	return Debug_Statistics::last_frame_dx8_skin_vertices;
}

int Rva00937260Get( void )
{
	return Debug_Statistics::last_frame_dx8_polygons;
}

int Rva00937270Get( void )
{
	return Debug_Statistics::last_frame_dx8_vertices;
}

int Rva009372B0Get( void )
{
	return Debug_Statistics::last_frame_sorting_polygons;
}

int Rva009372C0Get( void )
{
	return Debug_Statistics::last_frame_sorting_vertices;
}

int Rva009372D0Get( void )
{
	return Debug_Statistics::last_frame_dx8_renders;
}

int Rva00956A80Get( void )
{
	return g_Va0134B20C;
}


int Rva00AFE950Get( void )
{
	return AllocateCount;
}

int Rva00AFE960Get( void )
{
	return FreeCount;
}

int Rva0084DBF0Get( void )
{
	return g_Va012C8394;
}
