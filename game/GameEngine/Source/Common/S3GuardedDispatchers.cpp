// Five guarded global dispatchers.
//
// Each tests a global -- four of them a pointer variable, one the fourth
// argument -- and calls through it only when it is not null. The guard's
// pointer is what lands in ecx, so the call is a member of whatever the global
// names, not a free function.
//
// Two dispatch virtually and append a literal zero; three call a member
// directly with the two arguments they were handed. The ret immediate
// separates the conventions: ret 4 on the virtual pair makes those __stdcall
// with one argument, while the bare ret on the rest makes them __cdecl.


class Gen_002EDA90Target
{
public:
	virtual void bfmeSlot0(void);
	virtual void bfmeSlot1(void);
	virtual void bfmeSlot2(void);
	virtual void bfmeSlot3(void);
	virtual void bfmeSlot4(void);
	virtual void bfmeSlot5(void);
	virtual void bfmeSlot6(void);
	virtual void bfmeSlot7(void);
	virtual void bfmeSlot8(void);
	virtual void bfmeSlot9(void);
	virtual void bfmeSlot10(void);
	virtual void bfmeSlot11(void);
	virtual void bfmeSlot12(void);
	virtual void bfmeSlot13(void);
	virtual void bfmeSlot14(void);
	virtual void bfmeSlot15(void);
	virtual void bfmeSlot16(void);
	virtual void bfmeSlot17(void);
	virtual void bfmeSlot18(void);
	virtual void bfmeSlot19(void);
	virtual void bfmeSlot20(void);
	virtual void bfmeSlot21(void);
	virtual void bfmeSlot22(void);
	virtual void bfmeSlot23(void);
	virtual void bfmeSlot24(void);
	virtual void bfmeSlot25(void);
	virtual void bfmeSlot26(void);
	virtual void bfmeSlot27(void);
	virtual void bfmeSlot28(void);
	virtual void bfmeSlot29(void);
	virtual void bfmeSlot30(void);
	virtual void bfmeSlot31(void);
	virtual void bfmeSlot32(void);
	virtual void bfmeSlot33(void);
	virtual void bfmeSlot34(void);
	virtual void bfmeSlot35(void);
	virtual void bfmeSlot36(void);
	virtual void bfmeSlot37(void);
	virtual void bfmeSlot38(void);
	virtual void bfmeSlot39(void);
	virtual void bfmeSlot40(void);
	virtual void bfmeSlot41(void);
	virtual void bfmeSlot42(void);
	virtual void bfmeSlot43(void);
	virtual void bfmeSlot44(void);
	virtual void bfmeSlot45(void);
	virtual void bfmeSlot46(void);
	virtual void bfmeSlot47(void);
	virtual void bfmeSlot48(void);
	virtual void bfmeSlot49(void);
	virtual void bfmeSlot50(void);
	virtual void bfmeSlot51(void);
	virtual void bfmeSlot52(void);
	virtual void bfmeSlot53(void);
	virtual void bfmeSlot54(void);
	virtual void bfmeSlot55(void);
	virtual void bfmeInvoke(void *item, int flag);	// slot 56, vtable+0xE0
};

// Both globals below are retail's single pointer at 0x012ED668, which is
// `AudioManager *TheAudio`, defined once in Common/Audio/GameAudio.cpp. Only
// the name has to be canonical for the link; each dispatcher keeps its own
// TU-local view of the pointee and casts at the use.
class AudioManager;

extern AudioManager *TheAudio;					// 0x012ED668

void __stdcall bfmeDispatch_002EDA90(void *item);

class Gen_002EDAC0Target
{
public:
	virtual void bfmeSlot0(void);
	virtual void bfmeSlot1(void);
	virtual void bfmeSlot2(void);
	virtual void bfmeSlot3(void);
	virtual void bfmeSlot4(void);
	virtual void bfmeSlot5(void);
	virtual void bfmeSlot6(void);
	virtual void bfmeSlot7(void);
	virtual void bfmeSlot8(void);
	virtual void bfmeSlot9(void);
	virtual void bfmeSlot10(void);
	virtual void bfmeSlot11(void);
	virtual void bfmeSlot12(void);
	virtual void bfmeSlot13(void);
	virtual void bfmeSlot14(void);
	virtual void bfmeSlot15(void);
	virtual void bfmeSlot16(void);
	virtual void bfmeSlot17(void);
	virtual void bfmeSlot18(void);
	virtual void bfmeSlot19(void);
	virtual void bfmeSlot20(void);
	virtual void bfmeSlot21(void);
	virtual void bfmeSlot22(void);
	virtual void bfmeSlot23(void);
	virtual void bfmeSlot24(void);
	virtual void bfmeSlot25(void);
	virtual void bfmeSlot26(void);
	virtual void bfmeSlot27(void);
	virtual void bfmeSlot28(void);
	virtual void bfmeSlot29(void);
	virtual void bfmeSlot30(void);
	virtual void bfmeSlot31(void);
	virtual void bfmeSlot32(void);
	virtual void bfmeSlot33(void);
	virtual void bfmeSlot34(void);
	virtual void bfmeSlot35(void);
	virtual void bfmeSlot36(void);
	virtual void bfmeSlot37(void);
	virtual void bfmeSlot38(void);
	virtual void bfmeSlot39(void);
	virtual void bfmeSlot40(void);
	virtual void bfmeSlot41(void);
	virtual void bfmeSlot42(void);
	virtual void bfmeSlot43(void);
	virtual void bfmeSlot44(void);
	virtual void bfmeSlot45(void);
	virtual void bfmeSlot46(void);
	virtual void bfmeSlot47(void);
	virtual void bfmeSlot48(void);
	virtual void bfmeSlot49(void);
	virtual void bfmeSlot50(void);
	virtual void bfmeSlot51(void);
	virtual void bfmeSlot52(void);
	virtual void bfmeSlot53(void);
	virtual void bfmeSlot54(void);
	virtual void bfmeSlot55(void);
	virtual void bfmeSlot56(void);
	virtual void bfmeInvoke(void *item, int flag);	// slot 57, vtable+0xE4
};

// The second dispatcher's target view, Gen_002EDAC0Target, reads the SAME global
// the first one does; retail addresses both bodies to 0x012ED668.

void __stdcall bfmeDispatch_002EDAC0(void *item);

class Gen_006CDF70Target
{
public:
	void bfmeInvoke(void *first, void *second);
};

// Retail 0x012F7FE0: BaseHeightMapRenderObjClass *TheTerrainRenderObject
// (W3DDevice/GameClient/BaseHeightMap.h). 0x006CDF70 reaches Gen006C6EC0Terrain's
// query through ILT 0x0002f6fd on that global; the class stays opaque here and
// the cast happens at the one use.
class BaseHeightMapRenderObjClass;
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

void bfmeDispatch_006CDF70(void *first, void *second);

class Gen_009EBA60Target
{
public:
	void bfmeInvoke(void *first, void *second);
};


class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")

void bfmeDispatch_009EBA60(void *first, void *second);

// 0x0064C6A0 calls its target through ILT 0x0001F785, the ledger's 5-byte row
// ?j_0001f785@@YAXXZ (game/gen_small/gthunks_034.cpp), jmp to 0x00649790, as
// tools/callees.py 0x64c6a0 24 prints.  Nothing defines the pinned
// ?bfmeInvoke@Gen_0064C6A0Target@@QAEXPAX0@Z, so the call names the thunk
// through a raw pointer bridge that keeps the thiscall shape.
void j_0001f785();
class Gen_0064C6A0Target
{
};

void bfmeDispatch_0064C6A0(void *first, void *second, void *third, Gen_0064C6A0Target *target);

// ?bfmeDispatch_002EDA90@@YGXPAX@Z
void __stdcall bfmeDispatch_002EDA90(void *item)
{
	if (TheAudio)
		((Gen_002EDA90Target *)TheAudio)->bfmeInvoke(item, 0);
}

// ?bfmeDispatch_002EDAC0@@YGXPAX@Z
void __stdcall bfmeDispatch_002EDAC0(void *item)
{
	if (TheAudio)
		((Gen_002EDAC0Target *)TheAudio)->bfmeInvoke(item, 0);
}

// ?bfmeDispatch_006CDF70@@YAXPAX0@Z
void bfmeDispatch_006CDF70(void *first, void *second)
{
	if (TheTerrainRenderObject)
		((Gen_006CDF70Target *)TheTerrainRenderObject)->bfmeInvoke(first, second);
}

// ?bfmeDispatch_009EBA60@@YAXPAX0@Z
void bfmeDispatch_009EBA60(void *first, void *second)
{
	if (g_theAssetRegistry)
		((Gen_009EBA60Target *)g_theAssetRegistry)->bfmeInvoke(first, second);
}

// ?bfmeDispatch_0064C6A0@@YAXPAX00PAVGen_0064C6A0Target@@@Z
void bfmeDispatch_0064C6A0(void *first, void *second, void *third, Gen_0064C6A0Target *target)
{
	if (target)
	{
		union
		{
			void (*raw)(void);
			void (Gen_0064C6A0Target::*typed)(void *, void *);
		} invoke;
		invoke.raw = &j_0001f785;
		(target->*invoke.typed)(first, second);
	}
}
