// cl: /DNDEBUG /MD /EHsc

// W3DBuffDraw's constructor, retail 0x00750240.
//
// One vftable store and one byte: DrawModule's constructor is out of line and
// leaves +0x00 to the most derived class, and the flag the derived class adds
// lands at +0x0C - immediately after DrawModule's vftable pointer and its eight
// bytes of state. Nothing else about either class is claimed here.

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
extern "C" void __identifier("?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva007502E0Ret12@@QAEXIII@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva007502F0Ret4@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00750300Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001139d0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0074ffa0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva0074FF70Named@@QBEPBDXZ")() throw(...);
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

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/DrawModule.h
extern "C" void __identifier("??_GW3DBuffDraw@@MAEPAXI@Z")() throw(...);
class DrawModule
{
public:
	DrawModule( Thing *thing, const ModuleData *moduleData );

	virtual void drawModuleAnchor();

private:
	unsigned char m_data[8];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, DrawModule, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, DrawModule, "?name@Rva0074FF70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, DrawModule, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, DrawModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, DrawModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, DrawModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, DrawModule, "?b_00113b70@@YAXXZ" )
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	BFME_TABLE_SLOT( tableSlot13, DrawModule, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot14, DrawModule, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot15, DrawModule, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot16, DrawModule, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot17, DrawModule, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot18, DrawModule, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot19, DrawModule, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot20, DrawModule, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, DrawModule, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot22, DrawModule, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot23, DrawModule, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot24, DrawModule, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot25, DrawModule, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, DrawModule, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot27, DrawModule, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot28, DrawModule, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot29, DrawModule, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot30, DrawModule, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot31, DrawModule, "?rva007500A0@DrawModule@@UAEXXZ" )
	virtual void tableSlot32() = 0;
	BFME_TABLE_SLOT( tableSlot33, DrawModule, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot34, DrawModule, "?rva007500C0@DrawModule@@UBE_NXZ" )
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	BFME_TABLE_SLOT( tableSlot37, DrawModule, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot38, DrawModule, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot39, DrawModule, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot40, DrawModule, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot41, DrawModule, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot42, DrawModule, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot43, DrawModule, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot44, DrawModule, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot45, DrawModule, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot46, DrawModule, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot47, DrawModule, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( tableSlot48, DrawModule, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot49, DrawModule, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot50, DrawModule, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot51, DrawModule, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot52, DrawModule, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot53, DrawModule, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot54, DrawModule, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot55, DrawModule, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot56, DrawModule, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot57, DrawModule, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot58, DrawModule, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
};

class W3DBuffDraw : public DrawModule
{
public:
	BFME_TABLE_SLOT( drawModuleAnchor, DrawModule, "??_GW3DBuffDraw@@MAEPAXI@Z" )
	W3DBuffDraw( Thing *thing, const ModuleData *moduleData );

private:
	bool m_unmodelled_0C;			// +0x0C
public:
	BFME_TABLE_SLOT( tableSlot02, DrawModule, "?name@Rva00750270Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, DrawModule, "?invoke@Rva00750300Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, DrawModule, "?getModuleNameKey@W3DBuffDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( tableSlot09, DrawModule, "?invoke@Rva007502F0Ret4@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, DrawModule, "?ret4@Rva00750280Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, DrawModule, "?Rva00750290Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, DrawModule, "?Rva007502A0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot32, DrawModule, "?rva007502B0@W3DBuffDraw@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot35, DrawModule, "?invoke@Rva007502E0Ret12@@QAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot36, DrawModule, "?Rva007502C0NoOp@@YAXXZ" )
};

W3DBuffDraw::W3DBuffDraw( Thing *thing, const ModuleData *moduleData )
	: DrawModule( thing, moduleData ), m_unmodelled_0C( false )
{
}
