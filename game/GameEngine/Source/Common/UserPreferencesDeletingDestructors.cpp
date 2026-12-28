// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: scalar-deleting destructors for two UserPreferences subclasses.
// Their matched constructors install distinct vtables whose slot-zero ILTs
// route to these wrappers, and both complete destructors are already pinned.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NABVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?write@UserPreferences@@UAE_NXZ")() throw(...);

class GameSpyMiscPreferences
{
public:
	virtual ~GameSpyMiscPreferences();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GameSpyMiscPreferences, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, GameSpyMiscPreferences, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, GameSpyMiscPreferences, "?write@UserPreferences@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, GameSpyMiscPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, GameSpyMiscPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, GameSpyMiscPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, GameSpyMiscPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

class IgnorePreferences
{
public:
	virtual ~IgnorePreferences();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, IgnorePreferences, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( table2Slot02, IgnorePreferences, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( table2Slot03, IgnorePreferences, "?write@UserPreferences@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot04, IgnorePreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( table2Slot05, IgnorePreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( table2Slot06, IgnorePreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( table2Slot07, IgnorePreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

// The implicit copy constructors (no retail twins) emit the vftables and with
// them ??_G without second, non-retail copies of the default constructors.
void forceUserPreferencesDeletingDestructors(const GameSpyMiscPreferences &miscThat,
	const IgnorePreferences &ignoreThat)
{
	GameSpyMiscPreferences misc(miscThat);
	IgnorePreferences ignore(ignoreThat);
}
