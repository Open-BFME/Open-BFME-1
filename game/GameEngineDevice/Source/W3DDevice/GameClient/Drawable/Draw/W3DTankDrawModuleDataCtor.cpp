// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??0W3DTankDrawModuleData@@: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DTankDraw.cpp
// Open-BFME5: W3DTankDrawModuleData::W3DTankDrawModuleData at retail 0x0077EA70.
//
// Identity is settled by the "TrackDebrisDirtLeft"/"TrackDebrisDirtRight"
// literals at 0x011259C4/0x01125950 and by the member constants, which are
// Zero Hour's verbatim: 0.0f, 0.6f, 0.3f at +0x164/+0x168/+0x16C.
//
// TU-scoped ABI slice only: the base is an address-derived stand-in sized so
// the two AsciiStrings land at retail's +0x15C/+0x160, and its constructor is
// declared without a body so it stays the out-of-line call retail makes
// through the incremental-link thunk at 0x0000289C.
//
// THE RESIDUE THAT CLOSED THIS ROW EARLIER WAS A TWO-INSTRUCTION SWAP, AND IT
// IS A SUB-OBJECT-ADDRESS TELL, NOT SCHEDULING. Retail sets up the FIRST
// string with `lea ecx,[esi+0x15C]` BEFORE pushing the literal, but the SECOND
// with the push first. A plain `AsciiString m_left` member emits push-then-lea
// for both, because for a direct member-init entry MSVC evaluates the argument
// before materialising `this`. Wrapping the first string in an aggregate whose
// own inline constructor carries the member-init entry reverses exactly that
// one pair: the sub-object address is materialised before the inlined body
// runs, so `lea` precedes `push` for the first string and nothing else moves.
// An intermediate BASE class does the same reordering but is wrong here -- it
// is polymorphic, so it emits a second vftable store and widens the EH-state
// transition from a byte to a dword.

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"

#include "ascii_string.h"

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z")() throw(...);
extern "C" void __identifier("?get@Rva006BFE80Self@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFE90@@QBEEXZ")() throw(...);
extern "C" void __identifier("?get@Rva006BFEA0Dword@@QBEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class W3DScriptedModelDrawModuleDataBodyView {};
extern "C" void __identifier( "??1S4Base0077C1F0@@UAE@XZ" )() throw( ... );

class __declspec( novtable ) W3DScriptedModelDrawModuleData
{
public:
	virtual __declspec( noinline ) ~W3DScriptedModelDrawModuleData()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( W3DScriptedModelDrawModuleDataBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1S4Base0077C1F0@@UAE@XZ" );
		( ( ( W3DScriptedModelDrawModuleDataBodyView * )( void * )this )->*call.member )();
	}
	char m_baseFields[0x158];
	W3DScriptedModelDrawModuleData();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
};

struct W3DTankDrawTreadDebrisLeft
{
	AsciiString m_name;
	W3DTankDrawTreadDebrisLeft() : m_name( "TrackDebrisDirtLeft" ) {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DTankDraw.h
class W3DTankDrawModuleData : public W3DScriptedModelDrawModuleData
{
public:
	W3DTankDrawTreadDebrisLeft m_treadDebrisNameLeft;
	AsciiString m_treadDebrisNameRight;
	Real m_treadAnimationRate;
	Real m_treadPivotSpeedFraction;
	Real m_treadDriveSpeedFraction;

	W3DTankDrawModuleData();
	virtual ~W3DTankDrawModuleData();
	BFME_TABLE_SLOT( tableSlot01, W3DScriptedModelDrawModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DScriptedModelDrawModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DScriptedModelDrawModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, W3DScriptedModelDrawModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DScriptedModelDrawModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DScriptedModelDrawModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, W3DScriptedModelDrawModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DScriptedModelDrawModuleData, "?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z" )
	BFME_TABLE_SLOT( tableSlot09, W3DScriptedModelDrawModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, W3DScriptedModelDrawModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, W3DScriptedModelDrawModuleData, "?get@Rva006BFE80Self@@QBEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot12, W3DScriptedModelDrawModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, W3DScriptedModelDrawModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, W3DScriptedModelDrawModuleData, "?get@Rva006BFEA0Dword@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, W3DScriptedModelDrawModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, W3DScriptedModelDrawModuleData, "?get@Rva006BFE90@@QBEEXZ" )
};

W3DTankDrawModuleData::W3DTankDrawModuleData() :
	m_treadDebrisNameRight( "TrackDebrisDirtRight" ),
	m_treadAnimationRate( 0.0f ),
	m_treadPivotSpeedFraction( 0.6f ),
	m_treadDriveSpeedFraction( 0.3f )
{
}

W3DTankDrawModuleData::~W3DTankDrawModuleData()
{
}
