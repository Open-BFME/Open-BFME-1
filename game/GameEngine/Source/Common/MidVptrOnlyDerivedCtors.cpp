// was ??_7Rva00789650@?A0xf8b512bf@@6B@
// cl: /DNDEBUG -Igame/GameEngine/Source/Common -Igame/Libraries/Source/WWVegas/WWLib
// 26 identical 18-byte __thiscall constructors:
//
//     push esi / mov esi,ecx / call <REL32> / mov dword ptr [esi],<DIR32>
//     mov eax,esi / pop esi / ret
//
// WHAT THE BYTES SHOW.  ecx is saved once, a single subobject constructor runs
// on the SAME pointer (no `lea`, so the base sits at offset 0), the vptr slot at
// offset 0 is then overwritten with this class's own vftable, and `this` is
// returned in eax.  A base at offset 0 whose vptr slot is rewritten afterwards
// means the BASE is already polymorphic; the derived class adds no data members
// of its own -- any member initialiser would appear as a further store here, and
// none does.
//
// TWO AXES, both read directly: the REL32 base constructor and the DIR32
// vftable.  Thirteen distinct base constructors are shared across the 26
// members, so each base class below is declared once and the pin is reused.
// The vftable operand is compiler-generated per class and needs no pin.
//
// Eight of the twenty-six call their base through a low-RVA incremental-link
// thunk; the pins name the BODY, which is what build_call_thunks() expands.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.
//
// FOUR ARE STILL MISNAMED AND CANNOT BE FIXED HERE.  In the vftables the ctors of
// Rva00324490, Rva006709F0, Rva0081C500 and Rva009CC350 install (0x010E1F44,
// 0x0111A394, 0x0112CC60, 0x01143B40) slot 0 holds a SCALAR DELETING DESTRUCTOR
// of the class itself -- 0x00324570, 0x00670E90, 0x0081C530, 0x009CC440 -- so
// `handle` stands in for their own virtual destructor.  Spelling that slot means
// naming the class after its real destructor, which renames this file's
// constructors and breaks the ledger rows that key on ??0Rva00324490@@QAE@XZ and
// its three siblings.  That is a ledger change, not a source one, so `handle`
// stands in until then.

// THE FOUR THAT INHERIT THEIR VFTABLE SLOT 0.  A class whose vftable slot 0 is
// not its own has an inherited virtual there, and a stand-in member cannot spell
// it.  The four members below whose base is SimpleSceneClass (retail:
// SimpleSceneClass, ctor 0x00944940) are those: the vftables their ctors
// install -- 0x01120850, 0x01120B08, 0x01126C28, 0x011279A0 -- all hold the ILT
// thunk 0x00005D5D at slot 0, and that thunk jumps to 0x005F38C0, the body the
// ledger calls ?Delete_This@RefCountClass@@UAEXXZ.  RefCountClass is a real type
// with a real header (game/Libraries/Source/WWVegas/WWLib/refcount.h), so the
// slot is spelled with it: the base derives from it and adds no virtual, and the
// four members use the derived macro that declares none.  Retail's slot 1 is
// each class's own scalar deleting destructor (0x006FD6C0, 0x00712100,
// 0x007898C0, 0x0079D360), which is why the compiler emits that slot too.
// The base class itself keeps the stand-in name, because the ctor really is
// retail's 0x00944940 body and the pin spells it that way.
// GenBase009A1A30's body is retail's 0x009A1A30, which the ledger carries as
// ??0SubsystemInterface@@QAE@XZ (game/GameEngine/Source/Common/System/
// SubsystemInterface.cpp), so the eight classes that derive from it derive from
// the real header instead of a TU-local stand-in.  Its subobject is the same
// eight bytes -- vptr plus the four-byte AsciiString m_name -- and the derived
// classes add no members, so every constructor keeps its retail offsets and its
// 18-byte shape.  The base's own vftable slot 0 is its destructor, so the
// derived classes leave `handle` as the only virtual they add of their own.
// This comes before refcount.h so <vector>/<utility> reach <new> first, and
// __PLACEMENT_VEC_NEW_INLINE (the spelling other BFME TUs use) keeps <new> from
// defining a second placement operator new[] that always.h has already defined.
#define __PLACEMENT_VEC_NEW_INLINE
typedef bool Bool;
#include "System/subsystem_interface.h"

#include "../../../Libraries/Source/WWVegas/WWLib/refcount.h"
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GRva006C0590TailDtor@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva001330C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?rva001354D0@Rva001354D0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?reset@ThingFactory@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva001330D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeGoENI@@YG_NPAX@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("??_GRva0078ABD0TailDtor@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva0078AC00TailPairForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00465B70Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?update@WindowManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoSGA@BfmeThingSGA@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0078ABE0TailPairForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00782e60@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00782e70@@QAEIXZ")() throw(...);
extern "C" void __identifier("?rva0078ac80@@YGXPAUCoord2D@@000@Z")() throw(...);
extern "C" void __identifier("?bfmeFwdWI@@YGHH@Z")() throw(...);
extern "C" void __identifier("?rva0078adb0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?loadAptWindow@WindowManager@@UAEHVAsciiString@@0_NHH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva008AC6B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GRva008BD7B0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?go@Rva008A2C60@@QAEXXZ")() throw(...);
extern "C" void __identifier("?init@Rva0006B140TailDtor@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@Rva0006B140TailDtor@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@Rva0006B140TailDtor@@UAEXXZ")() throw(...);
extern "C" void __identifier("?init@ActionManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@ActionManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@ActionManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?UPDATE@SubsystemInterface@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Shutdown@ShdRendererClass@@SAXXZ")() throw(...);
extern "C" void __identifier("?Rva003220F0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?evaluate@Rva0032D720@@QAE_NPAVCondition@@@Z")() throw(...);
extern "C" void __identifier("?evaluateSkirmishCommandButtonIsReady@ScriptConditions@@MAE_NPAVParameter@@00_N@Z")() throw(...);
extern "C" void __identifier("?evaluateTeamIsContained@ScriptConditions@@MAE_NPAVParameter@@_N@Z")() throw(...);
extern "C" void __identifier("?bfmeCheckERM@@YGDPAX@Z")() throw(...);

#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005166E0Deleting, "?bfmeDetach@Gen_00479A30@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva005166E0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GEstablishConnectionsMenu@@MAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva00670ED0Deleting, "?m@Gen_004b2ca0@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva00670ED0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?name@Rva009728A0Named@@QBEPBDXZ")() throw(...);

#define Rva005166B0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva005166B0, "?destroy@?$Rva005166E0Deleting@$0A@@@QAEPAXI@Z" )

#define Rva006709F0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva006709F0, "??_GEstablishConnectionsMenu@@MAEPAXI@Z" )

#define Rva00670A10_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva00670A10, "?destroy@?$Rva00670ED0Deleting@$0A@@@QAEPAXI@Z" )

#define Rva00972880_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva00972880, "?name@Rva009728A0Named@@QBEPBDXZ" )

#define Rva006C0570_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva006C0570, "??_GRva006C0590TailDtor@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva006C0570, "?Rva001330C0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( handle2, Rva006C0570, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" ) \
	BFME_TABLE_SLOT( handle3, Rva006C0570, "?rva001354D0@Rva001354D0Owner@@QAEXXZ" ) \
	BFME_TABLE_SLOT( handle4, Rva006C0570, "?reset@ThingFactory@@UAEXXZ" ) \
	BFME_TABLE_SLOT( handle5, Rva006C0570, "?Rva001330D0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( handle6, Rva006C0570, "?bfmeGoENI@@YG_NPAX@Z" ) \
	BFME_TABLE_SLOT( handle7, Rva006C0570, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" ) \
	BFME_TABLE_SLOT( handle8, Rva006C0570, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )

#define Rva0078ABB0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva0078ABB0, "??_GRva0078ABD0TailDtor@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva0078ABB0, "?invoke@Rva0078AC00TailPairForwarder@@QAEXXZ" ) \
	BFME_TABLE_SLOT( handle2, Rva0078ABB0, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" ) \
	BFME_TABLE_SLOT( handle3, Rva0078ABB0, "?postProcessLoad@SubsystemInterface@@UAEXXZ" ) \
	BFME_TABLE_SLOT( handle4, Rva0078ABB0, "?Rva00465B70Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( handle5, Rva0078ABB0, "?update@WindowManager@@UAEXXZ" ) \
	BFME_TABLE_SLOT( handle6, Rva0078ABB0, "?rva00067940@SubsystemInterface@@UAE_NH@Z" ) \
	BFME_TABLE_SLOT( handle7, Rva0078ABB0, "?bfmeGoSGA@BfmeThingSGA@@QAEXXZ" ) \
	BFME_TABLE_SLOT( handle8, Rva0078ABB0, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" ) \
	BFME_TABLE_SLOT( handle9, Rva0078ABB0, "?invoke@Rva0078ABE0TailPairForwarder@@QAEXXZ" ) \
	BFME_TABLE_SLOT( handle10, Rva0078ABB0, "?m@Gen_00782e60@@QAEIXZ" ) \
	BFME_TABLE_SLOT( handle11, Rva0078ABB0, "?m@Gen_00782e70@@QAEIXZ" ) \
	BFME_TABLE_SLOT( handle12, Rva0078ABB0, "?rva0078ac80@@YGXPAUCoord2D@@000@Z" ) \
	BFME_TABLE_SLOT( handle13, Rva0078ABB0, "?bfmeFwdWI@@YGHH@Z" ) \
	BFME_TABLE_SLOT( handle14, Rva0078ABB0, "?rva0078adb0@@YGXH@Z" ) \
	BFME_TABLE_SLOT( handle15, Rva0078ABB0, "?loadAptWindow@WindowManager@@UAEHVAsciiString@@0_NHH@Z" )

#define Rva008BD2B0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva008BD2B0, "?invoke@Rva008AC6B0@@QAEXXZ" ) \
	BFME_TABLE_SLOT( handle1, Rva008BD2B0, "??_GRva008BD7B0SizedDeleting@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( handle2, Rva008BD2B0, "?go@Rva008A2C60@@QAEXXZ" )

#define Rva0006B0D0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( init, Rva0006B0D0, "?init@Rva0006B140TailDtor@@UAEXXZ" ) \
	BFME_TABLE_SLOT( reset, Rva0006B0D0, "?reset@Rva0006B140TailDtor@@UAEXXZ" ) \
	BFME_TABLE_SLOT( update, Rva0006B0D0, "?update@Rva0006B140TailDtor@@UAEXXZ" )

#define Rva000C3FF0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( init, Rva000C3FF0, "?init@ActionManager@@UAEXXZ" ) \
	BFME_TABLE_SLOT( reset, Rva000C3FF0, "?reset@ActionManager@@UAEXXZ" ) \
	BFME_TABLE_SLOT( update, Rva000C3FF0, "?update@ActionManager@@UAEXXZ" )

#define Rva00324490_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( init, Rva00324490, "?UPDATE@SubsystemInterface@@QAEXXZ" ) \
	BFME_TABLE_SLOT( reset, Rva00324490, "?Shutdown@ShdRendererClass@@SAXXZ" ) \
	BFME_TABLE_SLOT( update, Rva00324490, "?Rva003220F0NoOp@@YAXXZ" ) \
	BFME_TABLE_SLOT( handle, Rva00324490, "?evaluate@Rva0032D720@@QAE_NPAVCondition@@@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva00324490, "?evaluateSkirmishCommandButtonIsReady@ScriptConditions@@MAE_NPAVParameter@@00_N@Z" ) \
	BFME_TABLE_SLOT( handle2, Rva00324490, "?evaluateTeamIsContained@ScriptConditions@@MAE_NPAVParameter@@_N@Z" ) \
	BFME_TABLE_SLOT( handle3, Rva00324490, "?bfmeCheckERM@@YGDPAX@Z" )


#define BFME_VPTR_BASE( NAME )                                            \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
	};

#define BFME_VPTR_DERIVED( NAME, BASE )                                   \
	class NAME : public BASE                                              \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

// VPTR_DERIVED_TABLE: the same constructor, with the slots of retail's own table.
#define BFME_VPTR_DERIVED_TABLE( NAME, BASE )                                   \
	class NAME : public BASE                                              \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		NAME##_SLOTS \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

// A derived class that adds no virtual of its own: every slot in its vftable is
// named by a base, so declaring one here would misname all of them.
#define BFME_VPTR_DERIVED_INHERITED( NAME, BASE )                          \
	class NAME : public BASE                                              \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

// ??0GenBase009EB7D0@@QAE@XZ
// This base is the one non-empty member of the otherwise vptr-only family.
// Keep the halfword clear and the bitfield updates in their retail order;
// the late vptr write is the base constructor's own vftable store.
extern "C" char __identifier("??_7ShdDefFactoryClass@@6B@");
#define GenBase009EB7D0_vtbl __identifier("??_7ShdDefFactoryClass@@6B@")

class __declspec(novtable) GenBase009EB7D0
{
public:
	__declspec(noinline) GenBase009EB7D0();
	virtual void handle();

private:
	unsigned int m_flags;
	unsigned int m_zero08;
	unsigned int m_zero0c;
	unsigned int m_zero10;
};

GenBase009EB7D0::GenBase009EB7D0()
{
	unsigned char *base = reinterpret_cast<unsigned char *>(this);
	unsigned int value;

	*reinterpret_cast<unsigned short volatile *>(base + 4) = 0;
	value = *reinterpret_cast<unsigned int volatile *>(base + 4);
	value &= 0xff07ffffu;
	value |= 0x00070000u;
	*reinterpret_cast<unsigned int volatile *>(base + 4) = value;
	value &= 0xf8ffffffu;
	*reinterpret_cast<char *volatile *>(base) = &GenBase009EB7D0_vtbl;
	*reinterpret_cast<unsigned int volatile *>(base + 4) = value;
	*reinterpret_cast<unsigned int volatile *>(base + 8) = 0;
	*reinterpret_cast<unsigned int volatile *>(base + 0xc) = 0;
	*reinterpret_cast<unsigned int volatile *>(base + 0x10) = 0;
}

BFME_VPTR_BASE( ThingFactory )
BFME_VPTR_BASE( GenBase002DF2B0 )
BFME_VPTR_BASE( GenBase003BB1E0 )
BFME_VPTR_BASE( WindowManager )
BFME_VPTR_BASE( GenBase00479230 )
BFME_VPTR_BASE( GenBase004B2C80 )
BFME_VPTR_BASE( GenBase008AD3F0 )
BFME_VPTR_BASE( GenBase009CA9E0 )

// The eight that ran retail's 0x009A1A30 now derive from the real
// SubsystemInterface. init/reset/update stay pure, as retail's bodies for them are
// not in this TU; the classes are only ever constructed, never instantiated, so
// the abstractness costs nothing and the constructor keeps its 18 bytes.
#define BFME_VPTR_DERIVED_SUBSYSTEM( NAME )                                 \
	class NAME : public SubsystemInterface                                 \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

#define BFME_VPTR_DERIVED_SUBSYSTEM_TABLE( NAME )                                 \
	class NAME : public SubsystemInterface                                 \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		NAME##_SLOTS \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

// ??0GenBase00944940@@QAE@XZ -- the base of the four Rva* below.  Its own vftable
// (0x011135AC) starts with the same RefCountClass::Delete_This thunk, so it adds
// no virtual of its own either; the ctor name stays the pinned stand-in because
// the ctor really is retail's 0x00944940 body.
class SimpleSceneClass : public RefCountClass
{
public:
	SimpleSceneClass();
};

BFME_VPTR_DERIVED_SUBSYSTEM_TABLE( Rva0006B0D0 )
BFME_VPTR_DERIVED_SUBSYSTEM_TABLE( Rva000C3FF0 )
BFME_VPTR_DERIVED( Rva002DCE70, GenBase002DF2B0 )
BFME_VPTR_DERIVED_SUBSYSTEM( Rva002ED840 )
BFME_VPTR_DERIVED_SUBSYSTEM( Rva00322090 )
BFME_VPTR_DERIVED_SUBSYSTEM_TABLE( Rva00324490 )
BFME_VPTR_DERIVED( Rva003BB2E0, GenBase003BB1E0 )
BFME_VPTR_DERIVED( Rva003BB310, GenBase003BB1E0 )
BFME_VPTR_DERIVED_SUBSYSTEM( Rva0048CD10 )
BFME_VPTR_DERIVED_TABLE( Rva005166B0, GenBase00479230 )
BFME_VPTR_DERIVED_SUBSYSTEM( Rva0063FCF0 )
BFME_VPTR_DERIVED_TABLE( Rva006709F0, GenBase004B2C80 )
BFME_VPTR_DERIVED_TABLE( Rva00670A10, GenBase004B2C80 )
BFME_VPTR_DERIVED_TABLE( Rva006C0570, ThingFactory )
BFME_VPTR_DERIVED_INHERITED( Rva006FCAD0, SimpleSceneClass )
BFME_VPTR_DERIVED_INHERITED( Rva00711B00, SimpleSceneClass )
BFME_VPTR_DERIVED_INHERITED( Rva00789650, SimpleSceneClass )
BFME_VPTR_DERIVED_TABLE( Rva0078ABB0, WindowManager )
BFME_VPTR_DERIVED_INHERITED( Rva0079D030, SimpleSceneClass )
BFME_VPTR_DERIVED_SUBSYSTEM( Rva0081C500 )
BFME_VPTR_DERIVED_TABLE( Rva008BD2B0, GenBase008AD3F0 )
BFME_VPTR_DERIVED( Rva008FEB20, GenBase009EB7D0 )
BFME_VPTR_DERIVED_TABLE( Rva00972880, GenBase009EB7D0 )
BFME_VPTR_DERIVED( Rva009CC350, GenBase009CA9E0 )

// The complete EstablishConnectionsMenu destructor at 0x004B2CA0 is matched
// under another name; its deleting destructor calls it by this one.
class EstablishConnectionsMenuBodyView {};
extern "C" void __identifier( "?m@Gen_004b2ca0@@QAEXXZ" )() throw( ... );

class __declspec( novtable ) EstablishConnectionsMenu
{
protected:
	virtual ~EstablishConnectionsMenu();
};

// ??1EstablishConnectionsMenu@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
EstablishConnectionsMenu::~EstablishConnectionsMenu()
{
	union { void ( *symbol )(); void ( EstablishConnectionsMenuBodyView::*member )(); } call;
	call.symbol = &__identifier( "?m@Gen_004b2ca0@@QAEXXZ" );
	( ( ( EstablishConnectionsMenuBodyView * )( void * )this )->*call.member )();
}
