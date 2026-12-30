// One hundred and forty-four 9-byte __thiscall bodies of the single shape
//
//     mov eax,ecx / mov dword ptr [eax],<DIR32> / ret
//
// WHAT THE BYTES SHOW.  `this` is copied to eax and returned, and a relocated
// absolute address is stored at offset 0 of the object: that is a CONSTRUCTOR
// of a polymorphic class installing its vfptr, with no base ctor call, no
// member initialisation and no argument.  MSVC 7.1 emits exactly these nine
// bytes for `C::C() {}` on a class whose only stored state is the vfptr.
//
// ONE AXIS: the vftable address.  It rides a DIR32 relocation, and the gate
// takes a DIR32 site's four bytes from retail, so the address each ctor stores
// is not evidence and is not reconstructed here -- what these rows prove is the
// SHAPE (copy this, store one relocated dword, return this), together with the
// fact that all 144 addresses are distinct.
//
// IDENTITY IS NOT RECOVERED.  Every class name is derived from the retail RVA
// of its constructor; the virtual member is declared and never defined, which
// is all the vftable emission needs.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?set007CE290@RoadShader2Stage@@EAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?set007CCF50@RoadShaderPixelShader@@EAEHH@Z" )() throw( ... );

extern "C" void __identifier("??_GRva0035FF30Deleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeDelTXB@BfmeThingTXB@@QAEPAXE@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva003BC2E0Deleting, "?m@Gen_003bc310@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva003BC2E0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?d_003bbe30@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003BBE40Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva003BB9A0@@QAEXPAVGenXferInterface@@@Z")() throw(...);
extern "C" void __identifier("?emit@Rva003BB970Input@@QAEEXZ")() throw(...);
extern "C" void __identifier("?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva_1141d0_constant_four@@YAIXZ")() throw(...);
extern "C" void __identifier("?translateGameMessage@HotKeyTranslator@@UAE?AW4GameMessageDisposition@@PBVGameMessage@@@Z")() throw(...);
BFME_DELETING_BODY( Rva0042E440Deleting, "?m@Gen_0042e470@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva0042E440Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?dispatch@MessageDispatch005B22B0@@QAEHPBUMessage005B22B0@@@Z")() throw(...);
BFME_DELETING_BODY( Rva0042E490Deleting, "?m@Gen_0042e4c0@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva0042E490Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeKindCheck@@YGHPAVBfmeThingGQ@@@Z")() throw(...);
BFME_DELETING_BODY( Rva0042E4E0Deleting, "?m@Gen_0042e510@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva0042E4E0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva0047CFA0Deleting@@UAEPAXI@Z")() throw(...);

#define Rva0035FF10_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva0035FF10, "??_GRva0035FF30Deleting@@UAEPAXI@Z" )

#define Rva009C85B0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva009C85B0, "?bfmeDelTXB@BfmeThingTXB@@QAEPAXE@Z" )

#define Rva003BD6F0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva003BD6F0, "?destroy@?$Rva003BC2E0Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( slot1, Rva003BD6F0, "?d_003bbe30@@YAXXZ" ) \
	BFME_TABLE_SLOT( slot2, Rva003BD6F0, "?name@Rva003BBE40Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( slot3, Rva003BD6F0, "?xfer@Rva003BB9A0@@QAEXPAVGenXferInterface@@@Z" ) \
	BFME_TABLE_SLOT( slot4, Rva003BD6F0, "?emit@Rva003BB970Input@@QAEEXZ" ) \
	BFME_TABLE_SLOT( slot5, Rva003BD6F0, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" ) \
	BFME_TABLE_SLOT( slot6, Rva003BD6F0, "?rva_1141d0_constant_four@@YAIXZ" )

#define Rva0042E430_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva0042E430, "?translateGameMessage@HotKeyTranslator@@UAE?AW4GameMessageDisposition@@PBVGameMessage@@@Z" ) \
	BFME_TABLE_SLOT( slot1, Rva0042E430, "?destroy@?$Rva0042E440Deleting@$0A@@@QAEPAXI@Z" )

#define Rva0042E480_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva0042E480, "?dispatch@MessageDispatch005B22B0@@QAEHPBUMessage005B22B0@@@Z" ) \
	BFME_TABLE_SLOT( slot1, Rva0042E480, "?destroy@?$Rva0042E490Deleting@$0A@@@QAEPAXI@Z" )

#define Rva0042E4D0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva0042E4D0, "?bfmeKindCheck@@YGHPAVBfmeThingGQ@@@Z" ) \
	BFME_TABLE_SLOT( slot1, Rva0042E4D0, "?destroy@?$Rva0042E4E0Deleting@$0A@@@QAEPAXI@Z" )

#define Rva0047CF90_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva0047CF90, "??_GRva0047CFA0Deleting@@UAEPAXI@Z" )

// Retail leaves these three slots pure.
#define Rva0063A8D0_SLOTS virtual void slot() = 0;
#define Rva00756C70_SLOTS virtual void slot() = 0;
#define Rva0075B850_SLOTS virtual void slot() = 0;

// The shader stages take an int here; the slot only jumps, so the stack is theirs.
#define Rva007CCC30_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva007CCC30, "?set007CE290@RoadShader2Stage@@EAEHH@Z" )

#define Rva007CCE60_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( slot, Rva007CCE60, "?set007CCF50@RoadShaderPixelShader@@EAEHH@Z" )

#define BFME_VFPTR_CTOR( NAME )                                           \
	class NAME                                                             \
	{                                                                      \
	public:                                                                \
		NAME();                                                             \
		virtual void slot();                                                \
	};                                                                     \
	NAME::NAME()                                                           \
	{                                                                      \
	}

// VFPTR_TABLE_CTOR: the same constructor, with the slots of retail's own table.
#define BFME_VFPTR_TABLE_CTOR( NAME )                                           \
	class NAME                                                             \
	{                                                                      \
	public:                                                                \
		NAME();                                                             \
		NAME##_SLOTS \
	};                                                                     \
	NAME::NAME()                                                           \
	{                                                                      \
	}

BFME_VFPTR_TABLE_CTOR( Rva0035FF10 )
BFME_VFPTR_CTOR( Rva007E4960 )
BFME_VFPTR_CTOR( Rva007F02F0 )
BFME_VFPTR_CTOR( Rva00848AB0 )
BFME_VFPTR_TABLE_CTOR( Rva009C85B0 )
BFME_VFPTR_CTOR( Rva009CDE10 )
BFME_VFPTR_CTOR( Rva0005BB20 )
BFME_VFPTR_CTOR( Rva0006E0C0 )
BFME_VFPTR_CTOR( Rva0008A3D0 )
BFME_VFPTR_CTOR( Rva00101BE0 )
BFME_VFPTR_CTOR( Rva00102460 )
BFME_VFPTR_CTOR( Rva001026E0 )
BFME_VFPTR_CTOR( Rva00102900 )
BFME_VFPTR_CTOR( Rva001139E0 )
BFME_VFPTR_CTOR( Rva00121EC0 )
BFME_VFPTR_CTOR( Rva00122CF0 )
BFME_VFPTR_CTOR( Rva00122D30 )
BFME_VFPTR_CTOR( Rva00122D50 )
BFME_VFPTR_CTOR( Rva00122E90 )
BFME_VFPTR_CTOR( Rva00122F80 )
BFME_VFPTR_CTOR( Rva00123E20 )
BFME_VFPTR_CTOR( Rva00124580 )
BFME_VFPTR_CTOR( Rva0015B740 )
BFME_VFPTR_CTOR( Rva001B2A90 )
BFME_VFPTR_CTOR( Rva001B2B00 )
BFME_VFPTR_CTOR( Rva001B3A10 )
BFME_VFPTR_CTOR( Rva001BDC00 )
BFME_VFPTR_CTOR( Rva001BDC20 )
BFME_VFPTR_CTOR( Rva001BDC40 )
BFME_VFPTR_CTOR( Rva001BDC60 )
BFME_VFPTR_CTOR( Rva001BDC80 )
BFME_VFPTR_CTOR( Rva001BDCA0 )
BFME_VFPTR_CTOR( Rva001BDE50 )
BFME_VFPTR_CTOR( Rva001BDE60 )
BFME_VFPTR_CTOR( Rva001C0CF0 )
BFME_VFPTR_CTOR( Rva001D5E00 )
BFME_VFPTR_CTOR( Rva001DDCA0 )
BFME_VFPTR_CTOR( Rva001EE620 )
BFME_VFPTR_CTOR( Rva001EF440 )
BFME_VFPTR_CTOR( Rva001EF4F0 )
BFME_VFPTR_CTOR( Rva001F1EE0 )
BFME_VFPTR_CTOR( Rva001F1F20 )
BFME_VFPTR_CTOR( Rva001F5850 )
BFME_VFPTR_CTOR( Rva001F5F60 )
BFME_VFPTR_CTOR( Rva001F6ED0 )
BFME_VFPTR_CTOR( Rva001F7780 )
BFME_VFPTR_CTOR( Rva001FE040 )
BFME_VFPTR_CTOR( Rva00204FF0 )
BFME_VFPTR_CTOR( Rva00205650 )
BFME_VFPTR_CTOR( Rva00205DE0 )
BFME_VFPTR_CTOR( Rva00207790 )
BFME_VFPTR_CTOR( Rva0020A790 )
BFME_VFPTR_CTOR( Rva0020D080 )
BFME_VFPTR_CTOR( Rva0020DB10 )
BFME_VFPTR_CTOR( Rva0020E130 )
BFME_VFPTR_CTOR( Rva0020E490 )
BFME_VFPTR_CTOR( Rva00219280 )
BFME_VFPTR_CTOR( Rva00220630 )
BFME_VFPTR_CTOR( Rva00220640 )
BFME_VFPTR_CTOR( Rva0022CC70 )
BFME_VFPTR_CTOR( Rva002321A0 )
BFME_VFPTR_CTOR( Rva0024F680 )
BFME_VFPTR_CTOR( Rva00253BF0 )
BFME_VFPTR_CTOR( Rva0026A700 )
BFME_VFPTR_CTOR( Rva0026E890 )
BFME_VFPTR_CTOR( Rva002818A0 )
BFME_VFPTR_CTOR( Rva00286DB0 )
BFME_VFPTR_CTOR( Rva0028C220 )
BFME_VFPTR_CTOR( Rva00295F50 )
BFME_VFPTR_CTOR( Rva002974C0 )
BFME_VFPTR_CTOR( Rva0029BD70 )
BFME_VFPTR_CTOR( Rva002A0890 )
BFME_VFPTR_CTOR( Rva002A41C0 )
BFME_VFPTR_CTOR( Rva002B20F0 )
BFME_VFPTR_CTOR( Rva002B2F50 )
BFME_VFPTR_CTOR( Rva002B6610 )
BFME_VFPTR_CTOR( Rva002B9D50 )
BFME_VFPTR_CTOR( Rva002C4180 )
BFME_VFPTR_CTOR( Rva002C5570 )
BFME_VFPTR_CTOR( Rva002C7A50 )
BFME_VFPTR_CTOR( Rva002CE2C0 )
BFME_VFPTR_CTOR( Rva002D9A90 )
BFME_VFPTR_CTOR( Rva003BC8B0 )
BFME_VFPTR_CTOR( Rva003BCEF0 )
BFME_VFPTR_CTOR( Rva003BD6C0 )
BFME_VFPTR_TABLE_CTOR( Rva003BD6F0 )
BFME_VFPTR_CTOR( Rva003D5530 )
BFME_VFPTR_CTOR( Rva00409000 )
BFME_VFPTR_CTOR( Rva0042E350 )
BFME_VFPTR_TABLE_CTOR( Rva0042E430 )
BFME_VFPTR_TABLE_CTOR( Rva0042E480 )
BFME_VFPTR_TABLE_CTOR( Rva0042E4D0 )
BFME_VFPTR_CTOR( Rva0043BCE0 )
BFME_VFPTR_CTOR( Rva00470820 )
BFME_VFPTR_TABLE_CTOR( Rva0047CF90 )
BFME_VFPTR_CTOR( Rva00495290 )
BFME_VFPTR_CTOR( Rva004C1200 )
BFME_VFPTR_CTOR( Rva005165D0 )
BFME_VFPTR_CTOR( Rva005BD040 )
BFME_VFPTR_CTOR( Rva005D45C0 )
BFME_VFPTR_CTOR( Rva005EE320 )
BFME_VFPTR_CTOR( Rva005EE4B0 )
BFME_VFPTR_CTOR( Rva005EF5B0 )
BFME_VFPTR_CTOR( Rva005FC3E0 )
BFME_VFPTR_CTOR( Rva005FD9A0 )
BFME_VFPTR_CTOR( Rva005FE680 )
BFME_VFPTR_CTOR( Rva005FF740 )
BFME_VFPTR_CTOR( Rva00604B30 )
BFME_VFPTR_CTOR( Rva006268E0 )
BFME_VFPTR_CTOR( Rva006282E0 )
BFME_VFPTR_CTOR( Rva00630620 )
BFME_VFPTR_CTOR( Rva0063A820 )
BFME_VFPTR_TABLE_CTOR( Rva0063A8D0 )
BFME_VFPTR_CTOR( Rva0063B080 )
BFME_VFPTR_CTOR( Rva00651770 )
BFME_VFPTR_CTOR( Rva0065E500 )
BFME_VFPTR_CTOR( Rva006C5DA0 )
BFME_VFPTR_CTOR( Rva006F6080 )
BFME_VFPTR_CTOR( Rva006F6270 )
BFME_VFPTR_CTOR( Rva00750540 )
BFME_VFPTR_TABLE_CTOR( Rva00756C70 )
BFME_VFPTR_CTOR( Rva00759E90 )
BFME_VFPTR_TABLE_CTOR( Rva0075B850 )
BFME_VFPTR_CTOR( Rva00782CB0 )
BFME_VFPTR_CTOR( Rva00782D50 )
BFME_VFPTR_CTOR( Rva00783780 )
BFME_VFPTR_CTOR( Rva0078CFA0 )
BFME_VFPTR_CTOR( Rva007AE880 )
BFME_VFPTR_CTOR( Rva007C3390 )
BFME_VFPTR_CTOR( Rva007C34D0 )
BFME_VFPTR_CTOR( Rva007C3F70 )
BFME_VFPTR_CTOR( Rva007C3FC0 )
BFME_VFPTR_CTOR( Rva007C5680 )
BFME_VFPTR_CTOR( Rva007C7FC0 )
BFME_VFPTR_CTOR( Rva007CC420 )
BFME_VFPTR_TABLE_CTOR( Rva007CCC30 )
BFME_VFPTR_TABLE_CTOR( Rva007CCE60 )
BFME_VFPTR_CTOR( Rva007D0AA0 )
BFME_VFPTR_CTOR( Rva007D3740 )
BFME_VFPTR_CTOR( Rva007D4780 )
BFME_VFPTR_CTOR( Rva007DCBD0 )
BFME_VFPTR_CTOR( Rva007DD170 )
BFME_VFPTR_CTOR( Rva007E2170 )
BFME_VFPTR_CTOR( Rva007E3A70 )
