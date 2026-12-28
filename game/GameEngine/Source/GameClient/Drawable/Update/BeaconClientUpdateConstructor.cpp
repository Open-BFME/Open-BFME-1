// cl: /DNDEBUG /MD /EHsc

// BeaconClientUpdate's constructor, retail 0x006030C0. DrawModule's base -
// twelve bytes, one vftable pointer and eight bytes of state - then two fields
// of its own: a zero at +0x0C and the current frame at +0x10, read straight out
// of TheGameLogic at +0x3C with the accessor inlined.
//
// The name was aliased onto 0x0024FC20, a forty-six byte constructor several
// unrelated modules share; a fifty-one byte body with a global read is not that.

#include "../../../../Include/Common/ScalarTypes.h"

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?method@Rva00603210Wrapper@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00603240@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva00603110False@@QBEEXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00603100@@QAEIXZ")() throw(...);
extern "C" void __identifier("?rva006032B0@@YAXXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	unsigned char m_unmodelled_00[ 0x3C ];
	UnsignedInt m_frame;					// +0x3C
};

extern GameLogic *TheGameLogic;				// 0x012F0898

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/DrawModule.h
class DrawModule
{
public:
	DrawModule( Thing *thing, const ModuleData *moduleData );

	virtual void moduleSlot00() = 0;

private:
	unsigned char m_data[8];
public:
	BFME_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Module/BeaconClientUpdate.h
class BeaconClientUpdate : public DrawModule
{
public:
	BeaconClientUpdate( Thing *thing, const ModuleData *moduleData );

private:
	int m_unmodelled_0C;					// +0x0C
	UnsignedInt m_createdFrame;				// +0x10
public:
	BFME_TABLE_SLOT( moduleSlot00, DrawModule, "?method@Rva00603210Wrapper@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, DrawModule, "?rva006032B0@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, DrawModule, "?m@Gen_00603100@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DrawModule, "?bfmeSeed@Gen_00603240@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DrawModule, "?getModuleNameKey@BeaconClientUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, DrawModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, DrawModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, DrawModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, DrawModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, DrawModule, "?get@Rva00603110False@@QBEEXZ" )
};

// ??0BeaconClientUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
BeaconClientUpdate::BeaconClientUpdate( Thing *thing, const ModuleData *moduleData )
	: DrawModule( thing, moduleData ),
	  m_unmodelled_0C( 0 ),
	  m_createdFrame( TheGameLogic->m_frame )
{
}
