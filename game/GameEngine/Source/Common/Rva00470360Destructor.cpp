// Open-BFME5: near-twin of ??1LivingWorldCampaignManager (0x003B7D30,
// LivingWorldCampaignManagerDestructor.cpp) and of the two-callee chained
// destructor at 0x007E4A00 (Rva007E4A00Destructor.cpp): same single-vtable
// shape. This body reports a nested value through the unidentified manager
// global at VA 0x012F19E8 (bfmeOneMD thiscall, still a dump reached through
// ILT thunk 0x00033857), calls a still-unidentified thiscall member (reached
// through ILT thunk 0x0003A4AE) with no other arguments, clears a pointer
// member at +0x24, then chains to the already-landed base destructor
// Gen_uwm_0001ff0a (through ILT thunk 0x0001FF0A). Real class, field and
// callee names not recovered; started from targets/game/reverse/attempts/0x00470360.cpp
// (partial score 0.55), which called the thiscall callee as a bare free
// function (missing its ecx=this argument) -- fixed here by modelling it as
// a member call so the compiler reloads ecx=esi itself, matching retail.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?fitWindow004703F0@Rva00470360@@UAEXH@Z")() throw(...);
extern "C" void __identifier("??_GRva00470360@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?addWindow@WindowLayout@@QAEXPAVGameWindow@@@Z")() throw(...);
extern "C" void __identifier("?bfmeCloseAllXP@BfmeHostXP@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?bfmeCloseZE@BfmeOwnerZE@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?bringForward@WindowLayout@@QAEXXZ")() throw(...);
extern "C" void __identifier("?destroyWindows@WindowLayout@@UAEXXZ")() throw(...);
extern "C" void __identifier("?hide@WindowLayout@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?removeWindow@WindowLayout@@UAEXPAVGameWindow@@@Z")() throw(...);

class BfmeMgr19E
{
public:
	void bfmeOneMD( int h );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033857@@YAXXZ. The
	// stub jumps to a matched body under another name, so bind that body.
	#pragma comment(linker, "/alternatename:?bfmeOneMD@BfmeMgr19E@@QAEXH@Z=?bfmeClose1183@BfmeW1183@@QAE_NI@Z")
};

// Retail 0x012F19E8 is the game-wide manager pointer EA defines as
// `WindowManager *g_rva012F19E8WindowManager` in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp. This TU only needs
// the bfmeOneMD() through it, so the pointee stays the local BfmeMgr19E view
// and the access is cast at the use.
class WindowManager;

extern WindowManager *g_rva012F19E8WindowManager;

class Rva0001FF0ABase
{
public:
	virtual void tableSlot00() = 0;
	virtual ~Rva0001FF0ABase();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001ff0a@@YAXXZ. The
	// stub jumps to a matched body under another name, so bind that body.
	#pragma comment(linker, "/alternatename:??1Rva0001FF0ABase@@UAE@XZ=??1WindowLayout@@UAE@XZ")
	BFME_TABLE_BASE
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
};

struct Rva00470360Inner
{
	unsigned char m_pad[ 0x250 ];
	int m_value;
};

// Reinterpret-cast helper for the vtable-slot-+0x20 callee at 0x0003A4AE
// (tools/vtable_lookup.py): retail's destructor calls it directly (ecx=this,
// no other args), matching the two-callee chained destructor's own idiom at
// 0x007E4A00 (Rva007E4A00Destructor.cpp, Gen009A4D60_0081C330).
class Gen0003A4AE
{
public:
	void cleanupRva0003A4AE();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a4ae@@YAXXZ. The
	// stub jumps to a matched body under another name, so bind that body.
	#pragma comment(linker, "/alternatename:?cleanupRva0003A4AE@Gen0003A4AE@@QAEXXZ=?destroyWindows@WindowLayout@@UAEXXZ")
};

class Rva00470360 : public Rva0001FF0ABase
{
public:
	virtual ~Rva00470360();

private:
	unsigned char m_pad[ 0x24 - 4 ];
	Rva00470360Inner *m_ptr;
public:
	// Retail 0x010F74E8: slot 0 -> 0x004703F0 (?fitWindow004703F0@Rva00470360@@UAEXH@Z), slot 1 -> 0x004705F0 (??_GRva00470360@@UAEPAXI@Z)
	BFME_TABLE_SLOT( tableSlot00, Rva0001FF0ABase, "?fitWindow004703F0@Rva00470360@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva0001FF0ABase, "?bfmeCloseZE@BfmeOwnerZE@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva0001FF0ABase, "?bfmeCloseAllXP@BfmeHostXP@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Rva0001FF0ABase, "?hide@WindowLayout@@QAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva0001FF0ABase, "?bringForward@WindowLayout@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva0001FF0ABase, "?addWindow@WindowLayout@@QAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot07, Rva0001FF0ABase, "?removeWindow@WindowLayout@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot08, Rva0001FF0ABase, "?destroyWindows@WindowLayout@@UAEXXZ" )
};

// ??1Rva00470360@@UAE@XZ
Rva00470360::~Rva00470360()
{
	Rva00470360Inner *p = m_ptr;
	((BfmeMgr19E *)g_rva012F19E8WindowManager)->bfmeOneMD( p->m_value );
	( (Gen0003A4AE *)this )->cleanupRva0003A4AE();
	m_ptr = 0;
}
