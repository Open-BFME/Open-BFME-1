// 38 sixteen-byte __thiscall constructors that write exactly two dwords and
// return `this`, in the two possible source orders:
//
//     mov eax,ecx / mov [eax],<A>      / mov [eax+<OFF>],<B> / ret      (20)
//     mov eax,ecx / mov [eax+4],<B>    / mov [eax],<A>       / ret      (18)
//
// WHAT THE BYTES SHOW.  THE ORDER OF THE TWO STORES IS SOURCE ORDER, and it is
// the whole difference between the two groups -- no other byte differs in shape.
// In the first group the leading store comes first and its operand is, in
// seventeen of twenty members, an address in the image's read-only data; one of
// those seventeen (0x004B2C80) is called as a base constructor by the vptr-only
// constructors in MidVptrOnlyDerivedCtors.cpp, which requires a vptr at offset
// 0, so the first group is spelled as a polymorphic class whose constructor
// initialises one data member.  In the second group the leading store comes
// LAST, which a vptr store cannot do -- MSVC always writes the vptr before any
// member initialiser -- so there the leading dword is an ordinary pointer member
// and the class is not polymorphic.
//
// The three first-group members whose leading operand is 0 or -1 (0x00233C80,
// 0x002320A0, 0x000AF850) are plain integers, not addresses, and are spelled
// with two data members accordingly.
//
// AXES: the two stored values and the second member's offset (4, 8, 0xC or 0x2C).
// Stored values include 99999.0f, 1.0f, 1, 0 and -1; a float constant is stored
// as its raw dword by an immediate move, exactly as an int is.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.

// polymorphic: vptr at offset 0 written first, then one member
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GRva003BD6D0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva003BBC00Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003BBC10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva003BB8F0@@QAEXPAVGenXferInterface@@@Z")() throw(...);
extern "C" void __identifier("?bfmeRunCZ@BfmeHostCZ@@QAEDXZ")() throw(...);
extern "C" void __identifier("?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?parseNoLogOrCrash@@YAHQAPADH@Z")() throw(...);
extern "C" void __identifier("??_GDelayedWorldTextEventModule@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?dup_003bc150@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003BC160Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva003BB930@@QAEXPAVGenXferInterface@@@Z")() throw(...);
extern "C" void __identifier("?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?rva_114780_constant_two@@YAIXZ")() throw(...);
extern "C" void __identifier("?translate@Rva005B9C70Owner@@QAEHPBVGameMessage@@@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva0042EC80Deleting, "?m@Gen_0042e360@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva0042EC80Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva0042ECD0Deleting, "?m@Gen_0042ed00@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva0042ECD0Deleting@$0A@@@QAEPAXI@Z")() throw(...);

extern "C" void __identifier("??_GRva00087370Deleting@@UAEPAXI@Z")() throw(...);

// Retail table 0x010FD79C.
extern "C" void __identifier( "??_GRva004B2CE0Deleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?ShowEstablishConnectionsWindow@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva004C84C0Teardown@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva004B2CD0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?setPlayerName@EstablishConnectionsMenu@@QAEXHVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?setPlayerStatus@EstablishConnectionsMenu@@QAEXHW4NATConnectionState@@@Z" )() throw( ... );
#define Rva004B2C80_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( rva004B2C80Slot00, Rva004B2C80, "??_GRva004B2CE0Deleting@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( rva004B2C80Slot01, Rva004B2C80, "?ShowEstablishConnectionsWindow@@YAXXZ" ) \
	BFME_TABLE_SLOT( rva004B2C80Slot02, Rva004B2C80, "?rva004C84C0Teardown@@YAXXZ" ) \
	BFME_TABLE_SLOT( rva004B2C80Slot03, Rva004B2C80, "?Rva004B2CD0@@YAXXZ" ) \
	BFME_TABLE_SLOT( rva004B2C80Slot04, Rva004B2C80, "?setPlayerName@EstablishConnectionsMenu@@QAEXHVUnicodeString@@@Z" ) \
	BFME_TABLE_SLOT( rva004B2C80Slot05, Rva004B2C80, "?setPlayerStatus@EstablishConnectionsMenu@@QAEXHW4NATConnectionState@@@Z" )

#define Rva00087320_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva00087320, "??_GRva00087370Deleting@@UAEPAXI@Z" )

#define Rva003BD6D0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva003BD6D0, "??_GRva003BD6D0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva003BD6D0, "?Rva003BBC00Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( handle2, Rva003BD6D0, "?name@Rva003BBC10Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( handle3, Rva003BD6D0, "?xfer@Rva003BB8F0@@QAEXPAVGenXferInterface@@@Z" ) \
	BFME_TABLE_SLOT( handle4, Rva003BD6D0, "?bfmeRunCZ@BfmeHostCZ@@QAEDXZ" ) \
	BFME_TABLE_SLOT( handle5, Rva003BD6D0, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" ) \
	BFME_TABLE_SLOT( handle6, Rva003BD6D0, "?parseNoLogOrCrash@@YAHQAPADH@Z" )

#define Rva003BEA00_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva003BEA00, "??_GDelayedWorldTextEventModule@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva003BEA00, "?dup_003bc150@@YAXXZ" ) \
	BFME_TABLE_SLOT( handle2, Rva003BEA00, "?name@Rva003BC160Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( handle3, Rva003BEA00, "?xfer@Rva003BB930@@QAEXPAVGenXferInterface@@@Z" ) \
	BFME_TABLE_SLOT( handle4, Rva003BEA00, "?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ" ) \
	BFME_TABLE_SLOT( handle5, Rva003BEA00, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" ) \
	BFME_TABLE_SLOT( handle6, Rva003BEA00, "?rva_114780_constant_two@@YAIXZ" )

#define Rva0042EC60_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva0042EC60, "?translate@Rva005B9C70Owner@@QAEHPBVGameMessage@@@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva0042EC60, "?destroy@?$Rva0042EC80Deleting@$0A@@@QAEPAXI@Z" )

#define Rva0042ECB0_SLOTS \
	BFME_TABLE_BASE \
	BFME_TABLE_SLOT( handle, Rva0042ECB0, "?translate@Rva005B9C70Owner@@QAEHPBVGameMessage@@@Z" ) \
	BFME_TABLE_SLOT( handle1, Rva0042ECB0, "?destroy@?$Rva0042ECD0Deleting@$0A@@@QAEPAXI@Z" )

#define BFME_VPTR_MEMBER_CTOR( NAME, TYPE, VALUE )                        \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
		TYPE m_value;                                                     \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_value = VALUE;                                                  \
	}

// VPTR_MEMBER_TABLE_CTOR: the same constructor, with the slots of retail's own table.
#define BFME_VPTR_MEMBER_TABLE_CTOR( NAME, TYPE, VALUE )                        \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		NAME##_SLOTS \
		TYPE m_value;                                                     \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_value = VALUE;                                                  \
	}

#define BFME_VPTR_GAP_MEMBER_CTOR( NAME, TYPE, PAD, VALUE )               \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
		char m_gap[ PAD ];                                                \
		TYPE m_value;                                                     \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_value = VALUE;                                                  \
	}

// VPTR_GAP_MEMBER_TABLE_CTOR: the same constructor, with the slots of retail's own table.
#define BFME_VPTR_GAP_MEMBER_TABLE_CTOR( NAME, TYPE, PAD, VALUE )               \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		NAME##_SLOTS \
		char m_gap[ PAD ];                                                \
		TYPE m_value;                                                     \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_value = VALUE;                                                  \
	}

// two plain data members, leading one written first
#define BFME_LEADING_FIRST_CTOR( NAME, TYPE0, VALUE0, TYPE1, VALUE1 )     \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		TYPE0 m_first;                                                    \
		TYPE1 m_second;                                                   \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_first = VALUE0;                                                 \
		m_second = VALUE1;                                                \
	}

#define BFME_LEADING_FIRST_GAP_CTOR( NAME, TYPE0, VALUE0, TYPE1, PAD, VALUE1 ) \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		TYPE0 m_first;                                                    \
		char m_gap[ PAD ];                                                \
		TYPE1 m_second;                                                   \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_first = VALUE0;                                                 \
		m_second = VALUE1;                                                \
	}

// two plain data members, trailing one written first
#define BFME_TRAILING_FIRST_CTOR( NAME, TABLE )                           \
	extern int TABLE;                                                     \
	class NAME                                                            \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		const void *m_pointer;                                            \
		int m_value;                                                      \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
		m_value = 0;                                                      \
		m_pointer = &TABLE;                                               \
	}

BFME_VPTR_GAP_MEMBER_CTOR( Rva001FABC0, float, 4, 99999.0f )
BFME_LEADING_FIRST_GAP_CTOR( Rva00233C80, int, 0, int, 8, 0 )
BFME_VPTR_MEMBER_TABLE_CTOR( Rva004B2C80, int, 0 )
BFME_VPTR_MEMBER_TABLE_CTOR( Rva00087320, int, 0 )
BFME_VPTR_MEMBER_CTOR( Rva000AF7C0, int, 0 )
BFME_LEADING_FIRST_CTOR( Rva000AF850, int, -1, float, 1.0f )
BFME_VPTR_MEMBER_CTOR( Rva000C3B70, int, 0 )
BFME_VPTR_GAP_MEMBER_CTOR( Rva001246D0, int, 4, 1 )
BFME_LEADING_FIRST_CTOR( Rva002320A0, int, 0, int, -1 )
BFME_VPTR_MEMBER_CTOR( Rva00336720, int, 0 )
BFME_VPTR_MEMBER_CTOR( Rva003B7B60, int, 0 )
BFME_VPTR_GAP_MEMBER_TABLE_CTOR( Rva003BD6D0, int, 8, 0 )
BFME_VPTR_GAP_MEMBER_TABLE_CTOR( Rva003BEA00, int, 8, 0 )
BFME_VPTR_MEMBER_TABLE_CTOR( Rva0042EC60, int, 1 )
BFME_VPTR_MEMBER_TABLE_CTOR( Rva0042ECB0, int, 0 )
BFME_VPTR_MEMBER_CTOR( Rva005FDB40, int, 0 )
BFME_VPTR_MEMBER_CTOR( Rva005FE8C0, int, 0 )
BFME_VPTR_GAP_MEMBER_CTOR( Rva0073A790, int, 40, 0 )
BFME_VPTR_MEMBER_CTOR( Rva007D0CB0, int, 0 )

BFME_TRAILING_FIRST_CTOR( Rva000C3E60, g_target_000C3E60 )
BFME_TRAILING_FIRST_CTOR( Rva000FBDC0, g_target_000FBDC0 )
BFME_TRAILING_FIRST_CTOR( Rva0015B910, g_target_0015B910 )
BFME_TRAILING_FIRST_CTOR( Rva00160C70, g_target_00160C70 )
BFME_TRAILING_FIRST_CTOR( Rva00218000, g_target_00218000 )
BFME_TRAILING_FIRST_CTOR( Rva00291860, g_target_00291860 )
BFME_TRAILING_FIRST_CTOR( Rva00292520, g_target_00292520 )
BFME_TRAILING_FIRST_CTOR( Rva002C74F0, g_target_002C74F0 )
BFME_TRAILING_FIRST_CTOR( Rva003850D0, g_target_003850D0 )
BFME_TRAILING_FIRST_CTOR( Rva0046EF80, g_target_0046EF80 )
BFME_TRAILING_FIRST_CTOR( Rva00472DD0, g_target_00472DD0 )
BFME_TRAILING_FIRST_CTOR( Rva00499FA0, g_target_00499FA0 )
BFME_TRAILING_FIRST_CTOR( Rva004C5560, g_target_004C5560 )
BFME_TRAILING_FIRST_CTOR( Rva004C55B0, g_target_004C55B0 )
BFME_TRAILING_FIRST_CTOR( Rva0051D450, g_target_0051D450 )
BFME_TRAILING_FIRST_CTOR( Rva005891C0, g_target_005891C0 )
BFME_TRAILING_FIRST_CTOR( Rva0058B300, g_target_0058B300 )
BFME_TRAILING_FIRST_CTOR( Rva007D1E60, g_target_007D1E60 )
