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

class BfmeMgr19E
{
public:
	void bfmeOneMD( int h );
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033857@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeOneMD@BfmeMgr19E@@QAEXH@Z=?j_00033857@@YAXXZ")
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
	virtual ~Rva0001FF0ABase();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001ff0a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1Rva0001FF0ABase@@UAE@XZ=??1WindowLayout@@UAE@XZ")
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
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a4ae@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?cleanupRva0003A4AE@Gen0003A4AE@@QAEXXZ=?j_0003a4ae@@YAXXZ")
};

class Rva00470360 : public Rva0001FF0ABase
{
public:
	virtual ~Rva00470360();

private:
	unsigned char m_pad[ 0x24 - 4 ];
	Rva00470360Inner *m_ptr;
};

// ??1Rva00470360@@UAE@XZ
Rva00470360::~Rva00470360()
{
	Rva00470360Inner *p = m_ptr;
	((BfmeMgr19E *)g_rva012F19E8WindowManager)->bfmeOneMD( p->m_value );
	( (Gen0003A4AE *)this )->cleanupRva0003A4AE();
	m_ptr = 0;
}
