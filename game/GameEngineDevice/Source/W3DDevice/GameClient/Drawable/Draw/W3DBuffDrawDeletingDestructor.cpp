// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DBuffDraw scalar-deleting destructor at retail RVA 0x007504C0
// (30 bytes). The exact constructor at 0x00750240 installs vtable 0x01121CD8,
// whose slot zero routes through ILT 0x0002CC14 to this wrapper. The named
// module factory and methods corroborate identity; dtor ILT 0x0001FCB7.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007500B0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00750170GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva007501B0Ret4@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva007501C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00750290Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007502A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007502C0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeCondition4Callback@DrawModule@@QAEXXZ")() throw(...);
extern "C" void __identifier("?callTwo@Rva00750010@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@W3DBuffDraw@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva007502E0Ret12@@QAEXIII@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva007502F0Ret4@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00750300Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001139d0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0074ffa0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva00750270Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?noop@Rva0074FFD0Object@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?noop@Rva00750080Owner@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?ret4@Rva00750280Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva0074FF80@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva0074FFB0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva0074FFC0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva0074FFE0@DrawModule@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?rva0074FFF0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750000@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750020@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750030@DrawModule@@UAEXII@Z")() throw(...);
extern "C" void __identifier("?rva00750040@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00750050@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750060@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750070@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750090@DrawModule@@UAEXIII@Z")() throw(...);
extern "C" void __identifier("?rva007500A0@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva007500C0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva007500D0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva00750160@DrawModule@@UAEPAXXZ")() throw(...);
extern "C" void __identifier("?rva00750180@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750190@DrawModule@@UAEXII@Z")() throw(...);
extern "C" void __identifier("?rva007501A0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva007501D0@DrawModule@@QAEXII@Z")() throw(...);
extern "C" void __identifier("?rva007501E0@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva007501F0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750200@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750210@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva007502B0@W3DBuffDraw@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?setHidden@DrawModule@@UAEX_N@Z")() throw(...);

class W3DBuffDraw
{
protected:
	virtual ~W3DBuffDraw();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001fcb7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1W3DBuffDraw@@MAE@XZ=?j_0001fcb7@@YAXXZ")
private:
	// Retail's destructor is protected: ILT 0x0001FCB7 CONFIRMS the @@MAE
	// spelling and contradicts @@UAE. Only a friend can instantiate the class to
	// make MSVC emit the scalar-deleting destructor; a friend changes no code.
	friend void forceW3DBuffDrawDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DBuffDraw, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DBuffDraw, "?name@Rva00750270Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DBuffDraw, "?invoke@Rva00750300Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DBuffDraw, "?getModuleNameKey@W3DBuffDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DBuffDraw, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DBuffDraw, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DBuffDraw, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DBuffDraw, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot09, W3DBuffDraw, "?invoke@Rva007502F0Ret4@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, W3DBuffDraw, "?ret4@Rva00750280Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, W3DBuffDraw, "?Rva00750290Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DBuffDraw, "?Rva007502A0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DBuffDraw, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DBuffDraw, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot15, W3DBuffDraw, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DBuffDraw, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot17, W3DBuffDraw, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot18, W3DBuffDraw, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot19, W3DBuffDraw, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot20, W3DBuffDraw, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, W3DBuffDraw, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot22, W3DBuffDraw, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot23, W3DBuffDraw, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot24, W3DBuffDraw, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot25, W3DBuffDraw, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, W3DBuffDraw, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot27, W3DBuffDraw, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot28, W3DBuffDraw, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot29, W3DBuffDraw, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot30, W3DBuffDraw, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot31, W3DBuffDraw, "?rva007500A0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot32, W3DBuffDraw, "?rva007502B0@W3DBuffDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot33, W3DBuffDraw, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot34, W3DBuffDraw, "?rva007500C0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot35, W3DBuffDraw, "?invoke@Rva007502E0Ret12@@QAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot36, W3DBuffDraw, "?Rva007502C0NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot37, W3DBuffDraw, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot38, W3DBuffDraw, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot39, W3DBuffDraw, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot40, W3DBuffDraw, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot41, W3DBuffDraw, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot42, W3DBuffDraw, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot43, W3DBuffDraw, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot44, W3DBuffDraw, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot45, W3DBuffDraw, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot46, W3DBuffDraw, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot47, W3DBuffDraw, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( tableSlot48, W3DBuffDraw, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot49, W3DBuffDraw, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot50, W3DBuffDraw, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot51, W3DBuffDraw, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot52, W3DBuffDraw, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot53, W3DBuffDraw, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot54, W3DBuffDraw, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot55, W3DBuffDraw, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot56, W3DBuffDraw, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot57, W3DBuffDraw, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot58, W3DBuffDraw, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
};

void forceW3DBuffDrawDeletingDestructor()
{
	W3DBuffDraw value;
}
