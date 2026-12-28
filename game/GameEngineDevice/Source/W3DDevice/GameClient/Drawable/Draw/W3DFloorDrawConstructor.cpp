// cl: /DNDEBUG /MD /EHsc

// W3DFloorDraw's constructor, retail 0x007517A0.
//
// The base constructor it calls through ILT 0x00039770 is 0x007592C0, the
// matched W3DPropDraw constructor. ilt_oracle confirms
// ??0W3DPropDraw@@QAE@PAVThing@@PBVModuleData@@@Z at that slot exactly and
// contradicts the stand-in base name this file used before; BFME2-Rebuild's
// W3DFloorDraw.h derives W3DFloorDraw from W3DPropDraw as well.
//
// What the bytes do fix: the base runs to +0x10, the flag W3DFloorDraw adds
// sits there, and it is set from a byte at +0x0E of the module data - which the
// base left at this+0x04. Retail zeroes the flag first and only overwrites it
// on the true side, which is a member-init plus an `if', not an assignment of
// the module-data byte.
//
// Slot zero of the table this constructor installs (0x00D22220) is the
// protected scalar deleting destructor 0x00751A40, the only virtual this view
// declares.

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007500B0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00750170GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva007501B0Ret4@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva007501C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00751800Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007519C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00759310Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00759340Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00759360@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeCondition4Callback@DrawModule@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeTickZE@BfmeOwnZE@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?body@Rva00759300Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?body@Rva00759330Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?callTwo@Rva00750010@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?forwardOnce@BfmeDrawableEventForwarder@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@W3DFloorDraw@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@W3DPropDraw@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00751710Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva007517F0@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00751810@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00751820@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00751830@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00759370Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_001139d0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0074ffa0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva007517E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva007592F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?noop@Rva0074FFD0Object@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?noop@Rva00750080Owner@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?reactToTransformChange@W3DPropDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z")() throw(...);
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
extern "C" void __identifier("?rva00759320NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?setHidden@DrawModule@@UAEX_N@Z")() throw(...);

class Thing;
class ModuleData;

// Only the one field this constructor reads.
struct W3DFloorDrawModuleData
{
	unsigned char m_unmodelled_00[0x0E];
	bool m_unmodelled_0E;					// +0x0E
};

class W3DPropDraw
{
public:
	W3DPropDraw( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~W3DPropDraw();

	const ModuleData *m_moduleData;			// +0x04

private:
	unsigned char m_unmodelled_08[8];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DPropDraw, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DPropDraw, "?name@Rva007592F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DPropDraw, "?invoke@Rva00759370Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DPropDraw, "?getModuleNameKey@W3DPropDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DPropDraw, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DPropDraw, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DPropDraw, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DPropDraw, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot09, W3DPropDraw, "?Rva00759360@@YGXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot10, W3DPropDraw, "?body@Rva00759300Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, W3DPropDraw, "?Rva00759310Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DPropDraw, "?rva00759320NoOp@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DPropDraw, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DPropDraw, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot15, W3DPropDraw, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DPropDraw, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot17, W3DPropDraw, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot18, W3DPropDraw, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot19, W3DPropDraw, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot20, W3DPropDraw, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, W3DPropDraw, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot22, W3DPropDraw, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot23, W3DPropDraw, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot24, W3DPropDraw, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot25, W3DPropDraw, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, W3DPropDraw, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot27, W3DPropDraw, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot28, W3DPropDraw, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot29, W3DPropDraw, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot30, W3DPropDraw, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot31, W3DPropDraw, "?rva007500A0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot32, W3DPropDraw, "?body@Rva00759330Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot33, W3DPropDraw, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot34, W3DPropDraw, "?rva007500C0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot35, W3DPropDraw, "?reactToTransformChange@W3DPropDraw@@UAEXPBVMatrix3D@@PBUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( tableSlot36, W3DPropDraw, "?Rva00759340Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot37, W3DPropDraw, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot38, W3DPropDraw, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot39, W3DPropDraw, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot40, W3DPropDraw, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot41, W3DPropDraw, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot42, W3DPropDraw, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot43, W3DPropDraw, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot44, W3DPropDraw, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot45, W3DPropDraw, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot46, W3DPropDraw, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot47, W3DPropDraw, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( tableSlot48, W3DPropDraw, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot49, W3DPropDraw, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot50, W3DPropDraw, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot51, W3DPropDraw, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot52, W3DPropDraw, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot53, W3DPropDraw, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot54, W3DPropDraw, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot55, W3DPropDraw, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot56, W3DPropDraw, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot57, W3DPropDraw, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot58, W3DPropDraw, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
};

class W3DFloorDraw : public W3DPropDraw
{
public:
	W3DFloorDraw( Thing *thing, const ModuleData *moduleData );

protected:
	virtual ~W3DFloorDraw();

private:
	bool m_unmodelled_10;					// +0x10
public:
	BFME_TABLE_SLOT( tableSlot02, W3DPropDraw, "?name@Rva007517E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DPropDraw, "?invoke@Rva00751710Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DPropDraw, "?getModuleNameKey@W3DFloorDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( tableSlot09, W3DPropDraw, "?bfmeTickZE@BfmeOwnZE@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot10, W3DPropDraw, "?invoke@Rva007517F0@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, W3DPropDraw, "?Rva00751800Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DPropDraw, "?invoke@Rva00751810@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot32, W3DPropDraw, "?invoke@Rva00751820@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot35, W3DPropDraw, "?forwardOnce@BfmeDrawableEventForwarder@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot36, W3DPropDraw, "?invoke@Rva00751830@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot54, W3DPropDraw, "?Rva007519C0Noop@@YAXXZ" )
};

W3DFloorDraw::W3DFloorDraw( Thing *thing, const ModuleData *moduleData )
	: W3DPropDraw( thing, moduleData ), m_unmodelled_10( false )
{
	if( ((const W3DFloorDrawModuleData *)m_moduleData)->m_unmodelled_0E )
		m_unmodelled_10 = true;
}
