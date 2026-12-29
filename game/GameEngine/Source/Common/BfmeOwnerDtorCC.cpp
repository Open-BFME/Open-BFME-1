// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: a destructor at retail 0x0073A4E0, 109 bytes.  Both vftable
// stores are compiler-generated, which is what puts the first one ahead of the
// unwind state rather than after it.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GRva00739C40Deleting@@UAEPAXI@Z" )() throw( ... );
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva0073A570Deleting, "??1BfmeOwnerCC@@UAE@XZ" )
extern "C" void __identifier( "?destroy@?$Rva0073A570Deleting@$0A@@@QAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?allocate@W3DVideoBuffer@@UAE_NII_N@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCloseFM@BfmeRadarFM@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?call@Rva00739F70@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?cleanup@Owner00739C90@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00739F80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?nestedMask@Rva0073A340@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva0073A310@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0073A320@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0073A330@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?invokeAndSet@VirtualSlot3FlagThunk@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?flush@Rva00739DB0@@QAEXXZ" )() throw( ... );

class BfmeElemCC
{
public:
	~BfmeElemCC(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000145bf@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1BfmeElemCC@@QAE@XZ=?j_000145bf@@YAXXZ")

	char m_bfmePadECC[0x14];
};

class BfmeRegistryCC
{
public:
	void bfmeForgetCC(void *owner);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002cab1@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeForgetCC@BfmeRegistryCC@@QAEXPAX@Z=?j_0002cab1@@YAXXZ")
};

// Retail 0x012F1270 is EA's `Display *TheDisplay` (defined in
// game/GameEngine/Source/GameClient/Display.cpp).  The registry call is reached
// through the local view, so the cast happens at the use.
class Display;
extern Display *TheDisplay;

class BfmeBaseCC
{
public:
	virtual ~BfmeBaseCC(void)
	{
	}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeBaseCCSlot01, BfmeBaseCC, "??_GRva00739C40Deleting@@UAEPAXI@Z" )
	virtual void bfmeBaseCCSlot02() = 0;
	virtual void bfmeBaseCCSlot03() = 0;
	virtual void bfmeBaseCCSlot04() = 0;
	virtual void bfmeBaseCCSlot05() = 0;
	virtual void bfmeBaseCCSlot06() = 0;
	virtual void bfmeBaseCCSlot07() = 0;
	virtual void bfmeBaseCCSlot08() = 0;
	virtual void bfmeBaseCCSlot09() = 0;
};

class BfmeOwnerCC : public BfmeBaseCC
{
public:
	virtual ~BfmeOwnerCC(void);

	void bfmeCleanupCC(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00047fb4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCleanupCC@BfmeOwnerCC@@QAEXXZ=?j_00047fb4@@YAXXZ")

	char m_bfmePadCC[0x28];
	BfmeElemCC m_bfmeElemsCC[1];
public:
	BFME_TABLE_SLOT( bfmeBaseCCSlot01, BfmeBaseCC, "?destroy@?$Rva0073A570Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot02, BfmeBaseCC, "?allocate@W3DVideoBuffer@@UAE_NII_N@Z" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot03, BfmeBaseCC, "?bfmeCloseFM@BfmeRadarFM@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot04, BfmeBaseCC, "?call@Rva00739F70@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot05, BfmeBaseCC, "?cleanup@Owner00739C90@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot06, BfmeBaseCC, "?body@Rva00739F80@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot07, BfmeBaseCC, "?nestedMask@Rva0073A340@@QBEHXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot08, BfmeBaseCC, "?body@Rva0073A310@@QBEEXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot09, BfmeBaseCC, "?get@Rva0073A320@@QAEPADXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot10, BfmeBaseCC, "?get@Rva0073A330@@QAEPADXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot11, BfmeBaseCC, "?invokeAndSet@VirtualSlot3FlagThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseCCSlot12, BfmeBaseCC, "?flush@Rva00739DB0@@QAEXXZ" )
};

BfmeOwnerCC::~BfmeOwnerCC(void)
{
	bfmeCleanupCC();

	if (TheDisplay != 0)
		((BfmeRegistryCC *)TheDisplay)->bfmeForgetCC(this);
}
