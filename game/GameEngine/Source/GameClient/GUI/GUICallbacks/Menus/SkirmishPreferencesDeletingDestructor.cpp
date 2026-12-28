// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Open-BFME5: SkirmishPreferences scalar-deleting destructor at retail
// 0x0009FA30 (30 bytes).  The BFME vtable at 0x010806B0 routes slot zero
// here; matched constructor 0x0009F850 and complete destructor 0x0009F7A0,
// plus the authored pinputs/reference/list layout, establish the identity.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NABVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);

class SkirmishPreferences
{
public:
	// The real default constructor is the retail body 0x0009F850
	// (SkirmishPreferencesCtorThunk.cpp); an implicit one here would be a
	// second, non-retail ??0SkirmishPreferences@@QAE@XZ.  This tagged
	// constructor only makes the TU emit the vtable and ??_G.
	SkirmishPreferences( int );
	virtual ~SkirmishPreferences();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, SkirmishPreferences, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, SkirmishPreferences, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, SkirmishPreferences, "?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, SkirmishPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, SkirmishPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, SkirmishPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, SkirmishPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

// ??0SkirmishPreferences@@QAE@H@Z absent-from-retail
inline SkirmishPreferences::SkirmishPreferences( int )
{
}

void Force_SkirmishPreferences_Deleting_Destructor()
{
	SkirmishPreferences value( 0 );
}
